///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021-2025 by Cohu Inc.                                   //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_CalfileTask.cpp
// Description:
//             Common Cal routines
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_CalfileTask.h"  //class definition.
#include <iostream>
#include <string>
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "dev/PinSupport.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "genericDlog.h"
#include "UnisonDiag.h"
#include "UDSDiagSupport.h" 
#include "../common/VI100_DiagUtil.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace std;
using namespace Core;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus VI100_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        VI100CalData &calData(VI100CalData::reference(*(slotItr.currInstrInfo())));
        calData.writeDefaultsToHw(hwc);  //defaults written to HW, calstruct not modified.
        DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  // for SMC+ status
    }

    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Load Calibration. This is called at the beginning of the Calibration and
// the verify flow as a mandatory task
LTXC::DCVAPI::DiagStatus VI100_LoadCal::Execute(const utl_IPinML& iPins)
{
    std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource const rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int calMode(0);
    if(taskName.compare("Load Calfile") == 0)
        calMode = Core::InstrCal::FIELD_CAL;
    else if (taskName.compare("Load Calfile V") == 0)
        calMode = Core::InstrCal::READONLY_CAL;
        
    double meterType = 0;
    double calFileMeterType = 0;
    int dcvMode = 0;
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    
    if(dcvMode == DCV::verify) {
        UTL::PinML viAPins;
        utl_IPinML viAiPins;
        VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
        bool type(false);
        std::stringstream calFileMeterTypeMsg;
        std::stringstream MeterTypeMsg;
        
        if(meterType == 3458)
            MeterTypeMsg << "HP3458A";
        else
            MeterTypeMsg << "HP34401A/HP34461A";
            
        type = VI100_DcvUtil::MeterCheck(viAiPins, meterType, calFileMeterType);
        
        if(calFileMeterType == 3458)
            calFileMeterTypeMsg << "HP3458A";
        else if(calFileMeterType == 34401)
            calFileMeterTypeMsg << "HP34401A/HP34461A";
            
        if(type != true) {
            if(calFileMeterType == 0)
                std::cout << "Warning, there is no calfile." << std::endl;
            else {
                std::cout << "Warning, the meter type is different between calfile and the currently connected meter." << std::endl;
                std::cout << "The calfile was calibrated with the " << calFileMeterTypeMsg.str() << " meter. " << "The currently installed meter is " << MeterTypeMsg.str() << "." << std::endl;
            }
        }
    }
    
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        VI100CalData &calData(VI100CalData::reference(*(slotItr.currInstrInfo()), calMode));
        calData.writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
        DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  // for SMC+ status
#if 0
        double readTemperature = 0.0;
        if(calData.temperature.isValid()) {
            for(int idx = 0; idx < 5; ++idx) {
                readTemperature = calData.temperature.cpin.getElement()[0][idx].getD(0);
                std::cout << "CPin " << idx << ": " << readTemperature << std::endl;
            }
            for(int idx = 0; idx < 8; ++idx) {
                readTemperature = calData.temperature.fdac.getElement()[0][idx].getD(0);
                std::cout << "FDAC " << idx << ": " << readTemperature << std::endl;
            }
            for(int idx = 0; idx < 2; ++idx) {
                readTemperature = calData.temperature.vic.getElement()[0][idx].getD(0);
                std::cout << "VIC " << idx << ": " << readTemperature << std::endl;
            }
            for(int idx = 0; idx < 32; ++idx) {
                readTemperature = calData.temperature.pa164.getElement()[0][idx].getD(0);
                std::cout << "PA164 " << idx << ": " << readTemperature << std::endl;
            }
        }
        else
            std::cout << "Temp is invalid. " << std::endl;
#endif
    }//
    return  DCVAPI::DIAGSTATUS_PASS ;
}

// ---------------------------------------------------------------------------

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
// NOTE: This method has nothing to do with the Timing Cal Applicator.
LTXC::DCVAPI::DiagStatus VI100_SaveCal::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    double meterType = 0;
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 0 /*default*/);
    std::vector<double> temps1D;

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
        bool ret = true;

        // std::cout<<"VI100_SaveCal::Execute - creating cal instance for slot = " <<  slotItr.getSlotId() << std::endl;
        VI100CalData *calData = &VI100CalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);
        calData->meter.accessElement()[0].setD(meterType, 0);
        Core::SensorMgr const &sensorMgr((*slotItr).getInstrument().getBus().getSensorMgr());
        Cosmos::ArrayOfDouble temps;
        Cosmos::ArrayOfInt calIdxs;
        sensorMgr.swIds(calIdxs);
        sensorMgr.blockRead(hwc, temps);
        // temps and calIdxs are of the same size and order
        Core::CalData::Element &tempCal(calData->temperature.cpin.accessElement()[0]);
        double temp(0.0);
        for (int idx(0), len(temps.size()); idx < len; ++idx) {
           temp = temps[idx];
           tempCal[calIdxs[idx]].setDArray(Cosmos::ConstArrayOfDouble(&temp, 1, false));
        }
        int segIdx(0);
        int chCnt(0);
        int chanInfo(0);
        double lsbValue(0.0);
        double offsetValue(0.0);
        int PA164_BEGIN_CHANNEL(0);
        int PA164_END_CHANNEL(15);
        int FORCE_DAC_BEGIN_CHANNEL(28);
        int FORCE_DAC_END_CHANNEL(31);
        int VIC_CHANNEL(32);
        // Temperature sensor. Read by XADC_CSR.
        const double PA164_LSB_VALUE     = XADC_READ_VAL_LSB_arr[0];
        const double FORCE_DAC_LSB_VALUE = XADC_READ_VAL_LSB_arr[3];
        const double VIC_LSB_VALUE       = XADC_READ_VAL_LSB_arr[4];
    
        const double PA164_OFFSET_VALUE     = -111.054; 
        const double FORCE_DAC_OFFSET_VALUE =  403.378;
        const double VIC_OFFSET_VALUE       = -273.15;
        const int ADDRESS_PTR[] = { 0,  1,  2,  3,  4,  5,  6,  7, 8, 9, 10, 11, 12, 13, 14, 15, // PA164 Ch1-16
                                28, 29, 30, 31, // Force DAC Bank1-4
                                32 };           // VIC
        for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) {
            // get the segment index
            const Resource &rsrc(*segItr);
            int chan = (rsrc.getFirstResourceItem().getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
            segIdx   = chan / MAX_CHANNELS_PER_SEGMENT;

            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);
            // TODO: Revert after integration FS 0.36 and corresponding FW
            reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));
    
            for (const auto &addressPtr : ADDRESS_PTR) {
                if (addressPtr == PA164_BEGIN_CHANNEL) {
                    reg.write(XADC_READ_P, PA164_BEGIN_CHANNEL);
                    chCnt  = 0;
                    lsbValue    = PA164_LSB_VALUE;
                    offsetValue = PA164_OFFSET_VALUE;
                }
                else if (addressPtr == FORCE_DAC_BEGIN_CHANNEL) {
                    reg.write(XADC_READ_P, FORCE_DAC_BEGIN_CHANNEL);
                    chCnt  = 0;
                    lsbValue    = FORCE_DAC_LSB_VALUE;
                    offsetValue = FORCE_DAC_OFFSET_VALUE;
                }
                else if (addressPtr == VIC_CHANNEL) {
                    reg.write(XADC_READ_P, VIC_CHANNEL);
                    chCnt  = 0;
                    lsbValue    = VIC_LSB_VALUE;
                    offsetValue = VIC_OFFSET_VALUE;
                }
    
                // Read back temperatures of each channel PA164, each Bank Force Dac temperature,
                // and the VIC Fpga temperature and datalog each value
                //   a. Need to multiply by the appropriate LSB and offset
                Cosmos::MicroSecDelay::wait(5000); // 5ms delay                
                double valXdacRead(-1);
                valXdacRead = (reg.read(XADC_READ) & 0x0FFF); //TODO
                //if (verbose)
                //  std::cout << "XADC_READ: " << valXdacRead << std::endl;
                valXdacRead = valXdacRead * lsbValue + offsetValue;
                //std::cout << "valXdacRead: " << valXdacRead << std::endl;
                temps1D.clear();
                temps1D.push_back(valXdacRead);
                if (addressPtr >= FORCE_DAC_BEGIN_CHANNEL && addressPtr <= FORCE_DAC_END_CHANNEL) {// for ForceADC bank
                    chanInfo = chCnt + segIdx * 4;
                    Cosmos::ConstArrayOfDouble fdacTemps(&temps1D[0], temps1D.size(), false);
                    calData->temperature.fdac.accessElement()[0][chanInfo].setDArray(fdacTemps);
                }
                else if (addressPtr >= PA164_BEGIN_CHANNEL && addressPtr <= PA164_END_CHANNEL) {// for PA164
                    chanInfo = chCnt + segIdx * MAX_CHANNELS_PER_SEGMENT;
                    Cosmos::ConstArrayOfDouble pa164Temps(&temps1D[0], temps1D.size(), false);
                    calData->temperature.pa164.accessElement()[0][chanInfo].setDArray(pa164Temps);
                }
                else if (addressPtr == VIC_CHANNEL) {// VIC
                    chanInfo = chCnt + segIdx;
                    Cosmos::ConstArrayOfDouble vicTemps(&temps1D[0], temps1D.size(), false);
                    calData->temperature.vic.accessElement()[0][chanInfo].setDArray(vicTemps);
                }
                //std::cout << "addressPtr: " << addressPtr << " chanInfo: " << chanInfo << std::endl;
                ++chCnt;
            } // ADDRESS_PTR
        } // SegmentRsrcIter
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
