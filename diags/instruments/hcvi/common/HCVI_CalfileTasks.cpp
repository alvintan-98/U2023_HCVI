/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : HCVI_CalfileTasks.cpp
// Description: Class definition for Calfile Utilities. These will be run as
//              mandatory tasks.
//
///////////////////////////////////////////////////////////////////////////

#include "HCVI_CalfileTasks.h"  //class definition.
#include <iostream>
#include <string>
#include "dev/DcvApiDiagSupport.h"
#include "vi/support/hcvi/config/hcviCalData.h"
#include "dev/PinSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "HCVI_CalVrfTestIdRegistry.h"
#include "genericDlog.h"
#include "UnisonDiag.h"
#include "UDSDiagSupport.h" 
#include "HCVI_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"  // HCVI register defs

// For CPI temp readback
#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "instrument_generic/i2c/I2cTempLM75.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace std;
using namespace Core;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

// ---------------------------------------------------------------------------
namespace{
    // TODO: Move this class to DiagUtil
    class SystemSrvRoot
    {
    public:
        static SystemSrvRoot &get()
        {
            static SystemSrvRoot *self(new SystemSrvRoot); // Compiler assures one time thread-safe instantiation.
            return *self;
        }

        Cosmos::CapArea::Pointer svrCap;
        SystemSrvRoot(const SystemSrvRoot &) = delete;            // no copies
        SystemSrvRoot &operator=(const SystemSrvRoot &) = delete; // no assignment

    private:
        SystemSrvRoot(Cosmos::Token const &token = "ITA.hw.Phoenix.Power")
        {
            std::ostringstream stm;
            svrCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
            if (!svrCap.valid())
            {
                svrCap = Cosmos::CapArea::rootArea("LocalOnly");
                stm << "SystemSrvRoot-Local";
            }
            else
                stm << "SystemSrvRoot-cmiServer";
            if (!svrCap.valid())
            {
                // throw error
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Encountered an unknown exception in SystemSrvRoot");
            }
            svrCap->setAreaName(token);
            Cosmos::ThreadTagger() << svrCap.get() << ' ' << stm.str() << std::endl;
            return;
        }
        ~SystemSrvRoot() {}
    };
}
// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus HCVI_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        HCVICalData &calData(HCVICalData::reference(*(slotItr.currInstrInfo())));
        calData.writeDefaultsToHw(hwc);  //defaults written to HW, calstruct not modified.
        calData.useDefaults = (1 << HCVICalData::HCVI_FV) | (1 << HCVICalData::HCVI_FI); // Alert idriver to default sw only cals
        DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  // for SMC+ status
    }

    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Load Calibration. This is called at the beginning of the Calibration and
// the verify flow as a mandatory task
LTXC::DCVAPI::DiagStatus HCVI_LoadCal::Execute(const utl_IPinML& iPins)
{
    std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource const rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(HCVI_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int calMode(0);
    if(taskName.compare("Load Calfile") == 0)
        calMode = Core::InstrCal::FIELD_CAL;
    else if (taskName.compare("Load Calfile V") == 0)
        calMode = Core::InstrCal::READONLY_CAL;
        
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        HCVICalData &calData(HCVICalData::reference(*(slotItr.currInstrInfo()), calMode));
        calData.writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
        calData.useDefaults = (0 << HCVICalData::HCVI_FV) | (0 << HCVICalData::HCVI_FI); // Alert idriver to apply sw only cals
        DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  // for SMC+ status
    }
    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
LTXC::DCVAPI::DiagStatus HCVI_SaveCal::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(HCVI_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    Cosmos::CapArea::Pointer &pwrIta(SystemSrvRoot::get().svrCap);

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents

        HCVICalData *calData = &HCVICalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
        // Read temperatures from HW and store in calData structure for SW driver to access
        Cosmos::ArrayOfInt swIds;
        Cosmos::ArrayOfString names;
        Cosmos::ArrayOfDouble temps;
        // read the temperature available only from CapArea of the system server
        pwrIta->setS("HWContext.Resource", slotItr.getRsrcId().getName().c_str());
        pwrIta->getIarray("Sensor", swIds, 0, 0);
        pwrIta->getSarray("Sensor", names, 0, 0);
        pwrIta->getDarray("Sensor", temps, 0, 0);
        Core::CalData::Element &tempCal(calData->temperature.cpin.accessElement());

        // temps and swIds, names should be the same size
        for (int idx(0), len(temps.size()); idx < len; ++idx)
        {

            tempCal[swIds[idx]].setD(temps[idx]);
            //std::cout << "Slot " << slotItr.getSlotId() << " Sensor: " << names[idx] << " Temp Sensor ID " << swIds[idx] << " Temperature " << temps[idx] << std::endl;
        }

        try {
            calData->save();
        }
        catch (...) {
            // Print a message here, but let the DCVBase class handle the exception.
            cout << "Exception condition:  cal data not saved for one or more slots!" << endl;
            throw;
        }
        status &= DCV::GenericDlog::DLog(
                                         1000,                    //const int testID
                                         slotItr.getSlotId(),     //const int slot
                                         0,                       //const int channel
                                         true,                     //const double value
                                         true,                    //const double expected
                                         true,                    //const double loLimit
                                         true,                    //const double hiLimit
                                         DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
                                         DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
                                         "Cal File Save Status",  //const char *comment
                                         0                        //const int numDigits=6,
                                         );
    }

    return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

// ---------------------------------------------------------------------------

