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
// Module: VI100_DifferentialMeasureVoltageRanging.cpp
//
// Purpose:
// Differential Measure Voltage Ranging check for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageRanging.h"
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

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageRanging::Execute(const utl_IPinML& iPins)
{    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    double selectDiffMVRange = 0.0;
    int diffSamples = 256;
    double selectBWRange = 5000;
    int useStartMeasure = 0;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/DifferentialMeasureVoltageRanging.csv";
    std::ofstream myFile;
    // Map to csv file column: ADC (+) (hex) | ADC (-) (hex) | Samples
    std::vector<int>    mvHexDataFSPosVec, mvHexDataFSNegVec, samplesVec;
    // Map to csv file column: dmmVFS (+) | dmmVFS (-) | Ideal MV LSB (floating point) | ADC (+) (volts) | ADC (-) (volts) | Calc. MV LSB (floating point)
    std::vector<double> dmmVFSPosVec, dmmVFSNegVec, idealMvLsbVec, mvDataFSPosVec, mvDataFSNegVec, calcMvLsbVec;

    myFile.open(filePath.str());
    myFile << "DMM V_FS(+), DMM V_FS (-), ADC (+) (hex), ADC (-) (hex), Samples, Ideal MV LSB (floating point), ADC (+) (volts), ADC (-) (volts), Calc. MV LSB (floating point)" << std::endl;
    myFile.close();

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-4);

    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    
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
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  true);
        
        VI100_DcvUtil::GetOnePinPerSlot(thisCageiPinML, viOnePerSlotPins, viOnePerSlotiPins, -1);
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);

        for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
            int slot = (*slotItr).GetBoardSlot();
            PinML msrPins;
            for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                int pinSlot = (*pinItr).GetBoardSlot();
                if (slot == pinSlot) {
                    msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                }
            }
            utl_IPinML msriPins(UTL_GetInternalPinML(msrPins)); //used later for calculation/dlog iteration
            // Connect DMM in MV mode
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);

            int numOfPins = msrPins.GetNumPins();
            PinML diffPins;
            PinML refPins;
            utl_IPinML diffiPins;
            utl_IPinML refiPins;
            
            PinML pairPins;
            utl_IPinML pairiPins;

            VI100_DcvUtil::ConnectCalBusToBackplane(msriPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
            for(int vRng = (PHX_VI100::MAX_DIFFMV_RANGES - 1); vRng >= 0; --vRng) {
                //if((selectDiffMVRange != 0) && (VI100_DcvUtil::MVDRanges[vRng] != selectDiffMVRange))
                if((selectDiffMVRange != 0) && (vRng+1 != selectDiffMVRange))
                    continue;
                double meterMeasure1 = 0.0;
                double meterMeasure2 = 0.0;
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r50uA);
                VI.SetClampsI(msrPins, 10_uA, -10_uA);
                
                for(int forceCh = 0; forceCh < numOfPins - 1; ++forceCh) {
                    pairPins = msrPins[forceCh] + msrPins[forceCh + 1];
                    utl_IPinML pairiPins(UTL_GetInternalPinML(pairPins));
                    int diffChan(0);
                    int refChan(0);

                    diffPins = msrPins[forceCh + 1];
                    refPins = msrPins[forceCh];
                    diffiPins = UTL_GetInternalPinML(diffPins);
                    refiPins = UTL_GetInternalPinML(refPins);
                    for(utl_IPinMLIter pinItr = diffiPins.Begin(); !pinItr.End(); ++pinItr)
                        diffChan = (*pinItr).GetBoardChannel() + 1;
                    for(utl_IPinMLIter pinItr = refiPins.Begin(); !pinItr.End(); ++pinItr)
                        refChan = (*pinItr).GetBoardChannel() + 1;
                    if(refChan == 16)
                        continue;
                    if(fabs(diffChan - refChan) != 1)
                        continue;
                    if(diffPins.GetNumPins() == 0 || refPins.GetNumPins() == 0)
                        continue;
                    double loLim(0.0);
                    double hiLim(0.0);
                    double tolerance(0.08);
                    
                    FloatM1D dvmMeasureV1M1D(diffPins.GetNumPins());
                    FloatM1D dvmMeasureV2M1D(diffPins.GetNumPins());
                    FloatM simM = (float) 0.0;
                    
                    VI100_DcvUtil::ConnectSegmentCalSwitches(pairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(pairiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    double diffFV(0.0);
                    double refFV(0.0);
                    //FV_CH2 setting
                    if(vRng == 0)
                        diffFV = 2.7;//Unipolar 3V
                    else
                        diffFV = VI100_DcvUtil::MVDRanges[vRng];//3V, 6V
                    VI.ForceV(diffPins, diffFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(diffPins, VI_GATE_ON);
                    VI.Wait(diffPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(meterMeasure1);
                    double expectdValue(0.0);
                    int measureDlogId(vRng * 10000 + 10000);
                    std::stringstream measureDlogMsg;
                    measureDlogMsg << "CH" << diffChan << " Force " << diffFV << "V DMM Measure";
                    expectdValue = diffFV;
                    loLim = expectdValue - (fabs(expectdValue) * tolerance);
                    hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    if(VI100_DcvUtil::isSim())
                        meterMeasure1 = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ diffChan,
                        /* value    */ meterMeasure1,
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceV(pairPins, 0, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    
                    //FV_CH1 setting
                    refFV = 0;//Unipolar 3V, 3V, 6V
                    VI.ForceV(refPins, refFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(refPins, VI_GATE_ON);
                    VI.Wait(refPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(meterMeasure2);
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "CH" << refChan << " Force " << refFV << "V DMM Measure";
                    expectdValue = refFV;
                    //loLim = expectdValue - (fabs(expectdValue) * tolerance);
                    //hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    loLim = expectdValue - (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                    hiLim = expectdValue + (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                    if(VI100_DcvUtil::isSim())
                        meterMeasure2 = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ refChan,
                        /* value    */ meterMeasure2,
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceV(pairPins, 0, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    //VI100_DcvUtil::ConnectSegmentCalSwitches(pairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                    //g_dcv_meter->DisconnectDVM(slot);
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  true);
                    double meterVFSPos = meterMeasure1 - meterMeasure2;
                    dmmVFSPosVec.push_back(meterVFSPos);
                    //DVM measurement
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r10V);
                    VI.SetMeasureSamples(msrPins, diffSamples);
                    //VI.SetMeasureVRange(diffPins, VI100_DcvUtil::MVDRanges[vRng], VI_MEASURE_VDIFF); 
                    VI.ClearMeasurements(diffPins+refPins);
                    VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                    VI.SetAccuracy(refPins, accuracyMode[vRng]);
                    samplesVec.push_back(diffSamples);
                    
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    // The API is only available for VI100 boards in the DiffMV tests.
                    VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);
                    
                    if(vRng == 0)
                        diffFV = 2.7;//Unipolar 3V
                    else
                        diffFV = VI100_DcvUtil::MVDRanges[vRng];//3V, 6V
                    refFV = 0;
                    VI.ForceV(diffPins, diffFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.ForceV(refPins, refFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_ON);
                    VI.Wait(pairPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    //VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    
                    if(useStartMeasure) {
                        VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                        VI.ReadMeasureAverage(diffPins, dvmMeasureV1M1D, simM);
                    }
                    else {
                        if (verbose == 2) {
                            std::cout << "testPins: " << diffPins << std::endl;
                            std::cout << "refPins: " << refPins << std::endl;
                        }
                        VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV1M1D, simM);
                    }
                    if(verbose)
                        std::cout << "dvmMeasureV1M1D:" << dvmMeasureV1M1D[SITE_1][0] << std::endl;
                    int digMvDataRead1(0);
                    int singleDigMvDataRead1(0);
                    reg.setResource(refiPins.GetFilteredTesterBusResource());
                    digMvDataRead1 = reg.read(DIG_MV_DATA);
                    //std::cout << "digMvDataRead1:" << digMvDataRead1 << std::endl;
                    if(digMvDataRead1 & 0x40000000) {
                        dvmMeasureV1M1D[SITE_1][0] = (((~digMvDataRead1 & 0x7fffffff)+1) * DIG_MV_DATA_DATA_LSB_arr[7+vRng]) / (diffSamples) * (-1);
                        singleDigMvDataRead1 = (0x7fffffff - ((~digMvDataRead1 & 0x7fffffff)+1) / diffSamples);
                    }
                    else {
                        dvmMeasureV1M1D[SITE_1][0] = ((digMvDataRead1 & 0x7fffffff) * DIG_MV_DATA_DATA_LSB_arr[7+vRng]) / (diffSamples);
                        singleDigMvDataRead1 = digMvDataRead1 / diffSamples;
                    }
                    mvDataFSPosVec.push_back(dvmMeasureV1M1D[SITE_1][0]);
                    if(verbose) {
                        std::cout << "dvmMeasureV1M1D:" << dvmMeasureV1M1D[SITE_1][0] << std::endl;
                        std::cout << "cumulative digMvDataRead1:" << std::hex << singleDigMvDataRead1 << std::endl;
                        std::cout << "single digMvDataRead1:" << std::hex << singleDigMvDataRead1 << std::endl;
                    }
                    mvHexDataFSPosVec.push_back(singleDigMvDataRead1);
                    
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "CH" << refChan << " Force " << refFV << "V CH" << diffChan << " Force " << diffFV 
                    << "V Diff ADC Measure " << rangeName[vRng] << " Range 0x" << std::hex << (singleDigMvDataRead1 & 0x3FFFF);
                    expectdValue = diffFV - refFV;
                    loLim = expectdValue - (fabs(expectdValue) * tolerance);
                    hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    if(VI100_DcvUtil::isSim())
                        dvmMeasureV1M1D[SITE_1] = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ diffChan,
                        /* value    */ dvmMeasureV1M1D[SITE_1][0],
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceV(pairPins, 0, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(diffiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(pairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                    //g_dcv_meter->ConnectDVMVoltage(slot);
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);    
                    //Force voltage change
                    //FV_CH2 setting
                    if(vRng == 0)
                        diffFV = 0.3;//Unipolar 3V
                    else
                        diffFV = 0;//3V, 6V
                    VI.ForceV(diffPins, diffFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(diffPins, VI_GATE_ON);
                    VI.Wait(diffPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(meterMeasure1);
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "CH" << diffChan << " Force " << diffFV << "V DMM Measure";
                    expectdValue = diffFV;
                    if(diffFV == 0) {
                        loLim = expectdValue - (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                        hiLim = expectdValue + (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                    }
                    else {
                        loLim = expectdValue - (fabs(expectdValue) * tolerance);
                        hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    }
                    if(VI100_DcvUtil::isSim())
                        meterMeasure1 = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ diffChan,
                        /* value    */ meterMeasure1,
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceV(pairPins, 0, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(refiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    
                    //FV_CH1 setting
                    if(vRng == 0)
                        refFV = 0;//Unipolar 3V
                    else
                        refFV = VI100_DcvUtil::MVDRanges[vRng];//3V, 6V
                    VI.ForceV(refPins, refFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(refPins, VI_GATE_ON);
                    VI.Wait(refPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(meterMeasure2);
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "CH" << refChan << " Force " << refFV << "V DMM Measure";
                    expectdValue = refFV;
                    if(refFV == 0) {
                        loLim = expectdValue - (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                        hiLim = expectdValue + (VI100_DcvUtil::MVDRanges[vRng] * tolerance);
                    }
                    else {
                        loLim = expectdValue - (fabs(expectdValue) * tolerance);
                        hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    }
                    if(VI100_DcvUtil::isSim())
                        meterMeasure2 = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ refChan,
                        /* value    */ meterMeasure2,
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    VI.ForceV(pairPins, 0, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    VI100_DcvUtil::SafeMode(msrPins);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    //VI100_DcvUtil::ConnectSegmentCalSwitches(pairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                    //g_dcv_meter->DisconnectDVM(slot);
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  true);
                    double meterVFSNeg = meterMeasure1 - meterMeasure2;
                    dmmVFSNegVec.push_back(meterVFSNeg);
                    //DVM measurement
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::r10V);
                    VI.SetMeasureSamples(msrPins, diffSamples);
                    //VI.SetMeasureVRange(refPins, VI100_DcvUtil::MVDRanges[vRng], VI_MEASURE_VDIFF); 
                    VI.ClearMeasurements(diffPins+refPins);
                    VI.SetAccuracy(diffPins, accuracyMode[vRng]);
                    VI.SetAccuracy(refPins, accuracyMode[vRng]);
                    
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    // The API is only available for VI100 boards in the DiffMV tests.
                    VI.SetMeasureVRange(diffPins, refPins, VI100_DcvUtil::MVDRanges[vRng]);
                    
                    if(vRng == 0)
                        diffFV = 0.3;//Unipolar 3V
                    else
                        diffFV = 0;//3V, 6V
                    VI.ForceV(diffPins, diffFV, VI100_DcvUtil::MVDRanges[vRng]);
                    if(vRng == 0)
                        refFV = 0;//Unipolar 3V
                    else
                        refFV = VI100_DcvUtil::MVDRanges[vRng];//3V, 6V
                    VI.ForceV(refPins, refFV, VI100_DcvUtil::MVDRanges[vRng]);
                    VI.Gate(pairPins, VI_GATE_ON);
                    VI.Wait(pairPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    
                    if(useStartMeasure) {
                        VI.StartMeasureDiff(diffPins, refPins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DcvUtil::MVDRanges[vRng], diffSamples, UTL_VOID);
                        VI.ReadMeasureAverage(diffPins, dvmMeasureV2M1D, simM);
                    }
                    else {
                        if (verbose == 2) {
                            std::cout << "testPins: " << diffPins << std::endl;
                            std::cout << "refPins: " << refPins << std::endl;
                        }
                        VI.MeasureVdiffAverage(diffPins, refPins, dvmMeasureV2M1D, simM);
                    }
                    if(verbose)
                        std::cout << "dvmMeasureV2M1D:" << dvmMeasureV2M1D[SITE_1][0] << std::endl;
                    int digMvDataRead2(0);
                    int singleDigMvDataRead2(0);
                    reg.setResource(refiPins.GetFilteredTesterBusResource());
                    digMvDataRead2 = reg.read(DIG_MV_DATA);
                    //std::cout << "digMvDataRead2:" << digMvDataRead2 << std::endl;
                    if(digMvDataRead2 & 0x40000000) {
                        dvmMeasureV2M1D[SITE_1][0] = (((~digMvDataRead2 & 0x7fffffff)+1) * DIG_MV_DATA_DATA_LSB_arr[7+vRng]) / (diffSamples) * (-1);
                        singleDigMvDataRead2 = (0x7fffffff - ((~digMvDataRead2 & 0x7fffffff)+1) / diffSamples);
                    }
                    else {
                        dvmMeasureV2M1D[SITE_1][0] = ((digMvDataRead2 & 0x7fffffff) * DIG_MV_DATA_DATA_LSB_arr[7+vRng]) / (diffSamples);
                        singleDigMvDataRead2 = digMvDataRead2 / diffSamples;
                    }
                    mvDataFSNegVec.push_back(dvmMeasureV2M1D[SITE_1][0]);
                    
                    if(verbose) {
                        std::cout << "dvmMeasureV2M1D:" << dvmMeasureV2M1D[SITE_1][0] << std::endl;
                        std::cout << "cumulative digMvDataRead2:" << std::hex << digMvDataRead2 << std::endl;
                        std::cout << "single digMvDataRead2:" << std::hex << singleDigMvDataRead2 << std::endl;
                    }
                    mvHexDataFSNegVec.push_back(singleDigMvDataRead2);
                    
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "CH" << refChan << " Force " << refFV << "V CH" << diffChan << " Force " << diffFV 
                    << "V Diff ADC Measure " << rangeName[vRng] << " Range 0x" << std::hex << (singleDigMvDataRead2 & 0x3FFFF);
                    expectdValue = diffFV - refFV;
                    loLim = expectdValue - (fabs(expectdValue) * tolerance);
                    hiLim = expectdValue + (fabs(expectdValue) * tolerance);
                    if(VI100_DcvUtil::isSim())
                        dvmMeasureV2M1D[SITE_1] = expectdValue;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ diffChan,
                        /* value    */ dvmMeasureV2M1D[SITE_1][0],
                        /* expected */ expectdValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    double dvmLsb(0.0);
                    if(singleDigMvDataRead2 & 0x40000000) {
                        singleDigMvDataRead2 = (~singleDigMvDataRead2 & 0x7fffffff)+1;
                        dvmLsb = (meterVFSPos - meterVFSNeg) / (singleDigMvDataRead1 + singleDigMvDataRead2);
                        if(verbose == 3)
                            std::cout << "dvmLsb = (meterVFSPos - meterVFSNeg) / (singleDigMvDataRead1 + singleDigMvDataRead2)" << std::endl;
                    }
                    else {
                        dvmLsb = (meterVFSPos - meterVFSNeg) / (singleDigMvDataRead1 - singleDigMvDataRead2);
                        if(verbose == 3)
                            std::cout << "dvmLsb = (meterVFSPos - meterVFSNeg) / (singleDigMvDataRead1 - singleDigMvDataRead2)" << std::endl;
                    }
                    if(verbose == 3) {
                        std::cout << "meterVFSPos:" << meterVFSPos << std::endl;
                        std::cout << "meterVFSNeg:" << meterVFSNeg << std::endl;
                        std::cout << "single digMvDataRead1:" << singleDigMvDataRead1 << std::endl;
                        std::cout << "single digMvDataRead2:" << singleDigMvDataRead2 << std::endl;
                        std::cout << "dvmLsb:" << dvmLsb << std::endl;
                    }
                    double idealDvmLsb = DIG_MV_DATA_DATA_LSB_arr[7+vRng];
                    //Cal MV LSB
                    loLim = idealDvmLsb - (idealDvmLsb * 0.05);
                    hiLim = idealDvmLsb + (idealDvmLsb * 0.05);
                    
                    measureDlogMsg.str("");
                    measureDlogMsg << "Cal DVM LSB";
                    if(VI100_DcvUtil::isSim()) {
                        dvmLsb = idealDvmLsb;
                    }
                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ diffChan,
                        /* value    */ dvmLsb,
                        /* expected */ idealDvmLsb,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    idealMvLsbVec.push_back(idealDvmLsb);
                    calcMvLsbVec.push_back(dvmLsb);
                    VI.ForceV(pairPins, 0.0);
                    VI.Gate(pairPins, VI_GATE_OFF_LOZ);
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
                    VI100_DcvUtil::SafeMode(pairiPins);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(pairiPins, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(pairiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(pairiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                }
            }
            // Disconnect DMM
            g_dcv_meter->DisconnectDVM(slot);
        }
        
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false);
    }
    // Initialize the DMM
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    // Dump measure data to csv file
    myFile.open(filePath.str(), fstream::app);
    for (unsigned int index = 0; index < dmmVFSPosVec.size(); ++index) {
        myFile << std::dec << dmmVFSPosVec[index] << "," << dmmVFSNegVec[index]
        << "," << std::hex << "0x" << (mvHexDataFSPosVec[index] & 0x3FFFF) << "," << "0x" << (mvHexDataFSNegVec[index] & 0x3FFFF)
        << "," << std::dec << samplesVec[index] << "," << idealMvLsbVec[index]
        << "," << std::dec << mvDataFSPosVec[index] << "," << mvDataFSNegVec[index]
        << "," << std::dec << calcMvLsbVec[index] << std::endl;
    }
    myFile.close();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageRanging::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
