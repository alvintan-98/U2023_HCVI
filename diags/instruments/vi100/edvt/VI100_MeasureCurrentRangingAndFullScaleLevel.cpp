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
// Module: VI100_MeasureCurrentRangingAndFullScaleLevel.cpp
//
// Purpose:
// Measure Current Ranging And Full Scale check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_MeasureCurrentRangingAndFullScaleLevel.h"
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
#include "testerbus/resource/RsrcItemIter.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_MeasureCurrentRangingAndFullScaleLevel::Execute(const utl_IPinML& iPins)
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
    
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/MeasureCurrentRangingAndFullScaleLevel.csv";
    std::ofstream myFile;
    // Map to csv file column: I_FS+ (hex) | I_FS- (hex)
    std::vector<int> miSourceDataHexVec, miSinkDataHexVec;
    // Map to csv file column: I_FS(+) (floating point) | I_FS(-) (floating point)
    std::vector<double> miSourceDmmVec, miSinkDmmVec;

    myFile.open(filePath.str());
    myFile << "I_FS(+) (floating point), I_FS(-) (floating point), I_FS+ (hex), I_FS- (hex)" << std::endl;
    myFile.close();

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);
    g_dcv_meter->SetInputResistance(10.0E+9);
        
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
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

            for(unsigned int iRng = 0; iRng < PHX_VI100::MAX_MI_RANGES; ++iRng) {
                if((selectRange != 0) && (VI100_DcvUtil::MIRanges[iRng] != selectRange))
                    continue;
                double meterMeasure = 0.0;
                double iForce = 0.0;
                FloatM1D measureIM1D(msrPin.GetNumPins());
                FloatM simM = (float) iForce;

                VI100_DcvUtil::ConnectVI100CalResistor(msriPin, VI100_DcvUtil::CALResistor[iRng], VI100_DcvUtil::CONNECT);
                int numTestPoints(2);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(msrPin, selectBWRange);
                VI.SetMeasureSamples(msrPin, samples);
                double miTol = 0.0;
                double dummyVar(0.0);
                std::stringstream measureDlogMsg;
                DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
                
                for (int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                    VI.Force(msrPin, VI_FORCE_I, 0, VI100_DcvUtil::FIRanges[iRng], 0.7, -0.7);
                    if(testPoint == 0)
                        iForce = VI100_DcvUtil::FIRanges[iRng];
                    else
                        iForce = -VI100_DcvUtil::FIRanges[iRng];
                    VI.ForceI(msrPin, iForce, VI100_DcvUtil::FIRanges[iRng]);
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(meterMeasure);
                    VI.MeasureIAverage(msrPin, measureIM1D, simM);
                    
                    int miRefRead(0);
                    reg.setResource(msriPin.GetFilteredTesterBusResource());
                    miRefRead = reg.read(DIG_MI_DATA);
                    if(miRefRead & 0x40000000) {
                        measureIM1D[SITE_1][0] = (((~miRefRead & 0x7fffffff)+1) * DIG_MI_DATA_DATA_LSB_arr[iRng]) / (samples) * (-1);
                        miRefRead = (0x7fffffff - ((~miRefRead & 0x7fffffff)+1) / samples);
                    }
                    else {
                        measureIM1D[SITE_1][0] = ((miRefRead & 0x7fffffff) * DIG_MI_DATA_DATA_LSB_arr[iRng]) / (samples);
                        miRefRead = miRefRead / samples;
                    }
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " DMM (DMM/Rload)";
                    if(VI100_DcvUtil::isSim()) {
                        meterMeasure = iForce * VI100_DcvUtil::CALResistor[iRng];
                        measureIM1D[SITE_1][0] = iForce;
                    }
                    double meterICalc = meterMeasure / VI100_DcvUtil::CALResistor[iRng];
                    if(testPoint == 0) {
                        miSourceDmmVec.push_back(meterICalc);
                        miSourceDataHexVec.push_back(miRefRead);
                    }
                    else {
                        miSinkDmmVec.push_back(meterICalc);
                        miSinkDataHexVec.push_back(miRefRead);
                    }
                    double loLim = iForce - (VI100_DcvUtil::MIRanges[iRng] * miTol);
                    double hiLim = iForce + (VI100_DcvUtil::MIRanges[iRng] * miTol);
                    int measureDlogId = iRng * 10000 + 10000 + testPoint * 100; 
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterICalc,
                        /* expected */ iForce,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    measureDlogMsg.str("");
                    measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " ADC Measure " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << std::hex << std::hex << " 0x" << (miRefRead & 0xFFFF);
                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureIM1D[SITE_1][0],
                        /* expected */ iForce,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceI(msrPin, 0.0);
                }
                VI100_DcvUtil::SafeMode(msriPin);
                VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPin, VI100_DcvUtil::CALResistor[iRng], VI100_DcvUtil::DISCONNECT);
            }// verify
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);//C1-32
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        }
    }
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    // Dump measure data to csv file
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < miSourceDataHexVec.size(); ++index) {
        myFile << std::dec << miSourceDmmVec[index] << "," << miSinkDmmVec[index]
        << "," << std::hex << "0x" << (miSourceDataHexVec[index] & 0xFFFF) << "," << "0x" << (miSinkDataHexVec[index] & 0xFFFF)
        << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_MeasureCurrentRangingAndFullScaleLevel::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
