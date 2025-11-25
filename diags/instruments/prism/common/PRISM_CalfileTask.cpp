
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018-2018 by Cohu Inc.                                   //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : PRISM_CalfileTask.cpp
// Description:
//             Common Cal routines
//
///////////////////////////////////////////////////////////////////////////

#include "PRISM_CalfileTask.h"  //class definition.
#include <iostream>
#include <string>
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "dev/PinSupport.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "../check/PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_Cal_Vrf_TestID_Registry.h"
#include "genericDlog.h"
#include "UnisonDiag.h"
#include "PRISM_DiagUtil.h"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace std;

// ---------------------------------------------------------------------------

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus PRISM_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);

    StringS wvfmName = "dummyWaveform"; //waveform to force a change in hardware state

    DSP.DefineWaveform(wvfmName, digPins);
    DSP.SetRange(wvfmName, 2); // 2V Range
    DSP.SetSampleRate(wvfmName, 399e6); //Set sample rate
    DSP.SetPoints(wvfmName, 2);
    DSP.Select(wvfmName, digPins); // associate waveform with pins

    DSP.Prepare();

    DSP.SetSampleRate(wvfmName, 400e6); //Set sample rate to a different value from before
    DSP.Select(wvfmName, digPins); // associate waveform with pins

    DSP.Prepare();

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        PRISMBoardCalData &calData(PRISMBoardCalData::reference(*(slotItr.currInstrInfo())));
        calData.writeDefaultsToHw(hwc);  //defaults written to HW, calstruct not modified.
        DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  // for SMC+ status
    }

    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Load Calibration. This is called at the beginning of the Calibration and
// the verify flow as a mandatory task
LTXC::DCVAPI::DiagStatus PRISM_LoadCal::Execute(const utl_IPinML& iPins)
{
    std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource const rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);

    StringS wvfmName = "dummyWaveform"; //waveform to force a change in hardware state

    DSP.DefineWaveform(wvfmName, digPins);
    DSP.SetRange(wvfmName, 2); // 2V Range
    DSP.SetSampleRate(wvfmName, 399e6); //Set sample rate
    DSP.SetPoints(wvfmName, 2);
    DSP.Select(wvfmName, digPins); // associate waveform with pins

    DSP.Prepare();

    DSP.SetSampleRate(wvfmName, 400e6); //Set sample rate to a different value from before
    DSP.Select(wvfmName, digPins); // associate waveform with pins

    DSP.Prepare();

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {

        if (taskName.compare("Load Calfile") == 0 || taskName.compare("LoadCalfileV") == 0) {
            Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
            PRISMBoardCalData &calData(PRISMBoardCalData::reference(*(slotItr.currInstrInfo())));
            calData.writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
            DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  // for SMC+ status
        }
    }
    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
// NOTE: This method has nothing to do with the Timing Cal Applicator.
LTXC::DCVAPI::DiagStatus PRISM_SaveCal::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
        PRISMBoardCalData *calData = 0;
        bool ret = true;

        // std::cout<<"PRISM_SaveCal::Execute - creating cal instance for slot = " <<  (*slotItr).getSlotId() << std::endl;
        calData = &PRISMBoardCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
        try {
            // Here is where you should mark any "inactive" elements in the cal data
            // structure.  This is done so the cal expiration checker (which runs at
            // start of lot, it is not a DCV checker) does not report these elements
            // as uncalibrated.
            // Unused elements that are not marked as Inactive should be detected
            // when running unit tests (other than HUTs, which do not run the cal
            // expiration checker).  This following list of inactive items should be
            // reviewed periodically to make sure there are no active items included
            // here.  That could lead to the cal expiration checker not reporting
            // expired calibration when it really should.
            int vrng = 2;  // 0.2V DIG range, AKA gain = 5x
            calData->digitizer.dc.adc.hizsep.  accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.adc.termsep. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.adc.hizsen.  accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.adc.termsen. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.adc.hizdiff. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.adc.termdiff.accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);

            calData->digitizer.dc.vcm.hizsep.  accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.vcm.termsep. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.vcm.hizsen.  accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.vcm.termsen. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.vcm.hizdiff. accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);
            calData->digitizer.dc.vcm.termdiff.accessElement()[vrng].markForUpdate(Core::CalData::Element::Inactive);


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

    return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}

// ---------------------------------------------------------------------------
