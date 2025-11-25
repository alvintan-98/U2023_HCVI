/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageRangingAndFullScaleLevel.cpp
//
// Purpose:
// Force Voltage Ranging And Full Scale check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceVoltageRangingAndFullScaleLevel.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/UTLPropertyManager.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;


// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceVoltageRangingAndFullScaleLevel::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int samples = 0;
    double selectRange = 0.0;
    double selectBWRange = 5000;

    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/ForceVoltageRangingAndFullScaleLevel.csv";
    std::ofstream myFile;
    // Map to csv file column: dacPosSettingVec (Hex) | dacNegSettingVec (Hex)
    std::vector<int>    dacPosSettingVec, dacNegSettingVec;
    // Map to csv file column: vRngVec (float) | PosFvVec (float) | NegFvVec (float) 
    std::vector<double> vRngVec, PosFvVec, NegFvVec;

    myFile.open(filePath.str());
    myFile << "FV Range (float), DAC Setting+ (code), Vfs+ (float), DAC Setting- (code), Vfs- (float)" << std::endl;
    myFile.close();

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
        
    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);//all channel
    
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);

        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            PinML msrPin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());

            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

            for(int vRng = PHX_VI100::MAX_FV_RANGES-1; vRng >= 0; --vRng) {//PHX_VI100::MAX_FV_RANGES
                if((selectRange != 0) && (VI100_DcvUtil::FVRanges[vRng] != selectRange))
                    continue;
                double meterMeasure = 0.0;
                double vForce = 0.0;

                // Configure DMM MV mode
                if(VI100_DcvUtil::FVRanges[vRng] <= 10)
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                else
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_NULL_RATE, 1E-4);
                int numTestPoints(2);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(msrPin, selectBWRange);
                VI.SetMeasureSamples(msrPin, samples);
                double fvTol = 0.0;
                double dummyVar(0.0);
                std::stringstream measureDlogMsg;
                DiagSupportLib::GetTaskLimits("FvTolerance", dummyVar, dummyVar, fvTol, 0.0, 0.0, 0.0);
                vRngVec.push_back(VI100_DcvUtil::FVRanges[vRng]);
                for (int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                    int fvData(0);
                    if(testPoint == 0) {
                        fvData = 0x7FFF;//positive full scale
                        vForce = fvData * FV_REF_SET_VAL_LSB_arr[vRng];
                    }
                    else {
                        fvData = 0x8000;//negative full scale
                        vForce = -(fvData - 2) * FV_REF_SET_VAL_LSB_arr[vRng];
                    }
                    if(vForce < 0)
                        VI.SetRailsV(msrPin, 1.5, -45);
                    else if(vForce > 0)
                        VI.SetRailsV(msrPin, 100, -1.5);
                    
                    VI.Force(msrPin, VI_FORCE_V, 0, VI100_DcvUtil::FVRanges[vRng], VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                    UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();//skipping driver validation
                    drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(false);
                    
                    reg.setResource(msriPin.GetFilteredTesterBusResource());
                    reg.write(FV_REF, fvData);
                    if(chan == 1 && testPoint == 0)
                        dacPosSettingVec.push_back(fvData);
                    else if(chan == 1 && testPoint == 1)
                        dacNegSettingVec.push_back(fvData);
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
                    g_dcv_meter->make_meter_measurement(meterMeasure);
                    
                    int fvRefRead(0);
                    reg.setResource(msriPin.GetFilteredTesterBusResource());
                    fvRefRead = reg.read(FV_REF);
                    if(vForce < -50)
                        vForce = -48;//max rail is 48V, so the force value around -48V
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << vForce << "V FV_REF 0x" << std::hex << fvRefRead << " DMM Measure ";
                    if(VI100_DcvUtil::isSim()) {
                        meterMeasure = vForce;
                    }
                    double loLim = vForce - (VI100_DcvUtil::FVRanges[vRng] * fvTol);
                    double hiLim = vForce + (VI100_DcvUtil::FVRanges[vRng] * fvTol);
                    int measureDlogId = vRng * 10000 + 10000 + testPoint * 100; 
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterMeasure,
                        /* expected */ vForce,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    if(testPoint == 0)
                        PosFvVec.push_back(meterMeasure);
                    else if(testPoint == 1)
                        NegFvVec.push_back(meterMeasure);
                    VI.Force(msrPin, VI_FORCE_V, 0, VI100_DcvUtil::FVRanges[vRng], VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                    drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);
                }
                VI.SetRailsV(viAPins, 1.5, -1.5);
            }// verify
            VI100_DcvUtil::SafeMode(msriPin);
            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1-32
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        }
    }
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
//    if(vRngVec.size() == 0)
//        std::cout << "The channel 1 is not selected." << std::endl;
//    if(ch5PosFvVec.size() == 0)
//        std::cout << "The channel 5 is not selected." << std::endl;
//    
    // Dump measure data to csv file
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < vRngVec.size(); ++index) {
        myFile << std::dec << vRngVec[index]
        << "," << std::hex << "0x" << (dacPosSettingVec[index] & 0xFFFF)
        << "," << std::dec << PosFvVec[index]
        << "," << std::hex << "0x" << (dacNegSettingVec[index] & 0xFFFF)
        << "," << std::dec << NegFvVec[index] << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageRangingAndFullScaleLevel::TaskCleanup(const utl_IPinML& iPins)
{
    UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------