/*************************************************************************\
* (c) Copyright 2022-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceVoltageGangingAccuracy.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceVoltageGangingAccuracy.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
//#include "../../check/VI100_Check_TestID_Registry.h"
#include "../../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include "dev/PinGroupFilter.h"
#include <string.h>
#include <ctime>

using namespace LTXC;
using namespace Core;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_ForceVoltageGangingAccuracy::Execute(const utl_IPinML& iPins)
{
    struct accuracyStruct
    {
        int idx;
        double vRange;
        double iRange;
        double vForce;
        double rLoad;
        LOAD_TYPE rLoadType;
        double vClamp;
        int gang;
        DcvMeter::Measure_Range dmmRange;

        // Constructor
        accuracyStruct(
                int idx,
                double vRange,
                double iRange,
                double vForce,
                double rLoad,
                LOAD_TYPE rLoadType,
                double vClamp,
                int gang,
                DcvMeter::Measure_Range dmmRange) :
            idx(idx),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            rLoad(rLoad),
            rLoadType(rLoadType),
            vClamp(vClamp),
            gang(gang),
            dmmRange(dmmRange)
        {}
    };
    
    std::vector<accuracyStruct> accuracyStructs = {
        //  idx   vRange  iRange   vForce   rLoad    rLoadType  vClamp  gang        dmmRange
        //  ---   ------  -------  ------ ---------  ---------  ------  ----  ----------------------
        //gang x 2 (ch1 & ch2)
        {    1,     2.5,  500e-3,    0.5,         1,        R1,   0.25,    2,   DcvMeter::DCVM_1_V },
        {    2,     2.5,   50e-3,    0.5,        10,       R10,    0.5,    2,   DcvMeter::DCVM_1_V },
        {    3,     2.5,    5e-3,    0.5,       100,      R100,    0.5,    2,   DcvMeter::DCVM_1_V },
        {    4,     2.5,  500e-6,    0.5,      1000,       R1K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {    5,     2.5,   50e-6,    0.5,     10000,      R10K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {    6,     2.5,    5e-6,    0.5,    100000,     R100K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {    7,     5.0,  500e-9,    4.5,  10000000,      R10M,    0.5,    2,  DcvMeter::DCVM_10_V },
        //gang x 2 (ch3 & ch4)           
        {    8,     2.5,  500e-3,    0.5,         1,        R1,   0.25,    2,   DcvMeter::DCVM_1_V },
        {    9,     2.5,   50e-3,    0.5,        10,       R10,    0.5,    2,   DcvMeter::DCVM_1_V },
        {   10,     2.5,    5e-3,    0.5,       100,      R100,    0.5,    2,   DcvMeter::DCVM_1_V },
        {   11,     2.5,  500e-6,    0.5,      1000,       R1K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {   12,     2.5,   50e-6,    0.5,     10000,      R10K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {   13,     2.5,    5e-6,    0.5,    100000,     R100K,    0.5,    2,   DcvMeter::DCVM_1_V },
        {   14,     5.0,  500e-9,    4.5,  10000000,      R10M,    0.5,    2,  DcvMeter::DCVM_10_V },
                
        {   15,     2.5,  500e-3,    0.5,        1,        R1,   0.25,    3,   DcvMeter::DCVM_10_V },
        {   16,     2.5,   50e-3,    0.5,       10,       R10,   0.25,    3,   DcvMeter::DCVM_10_V },
        {   17,     2.5,    5e-3,    0.5,      100,      R100,    0.5,    3,   DcvMeter::DCVM_10_V },
        {   18,     2.5,  500e-6,    0.5,     1000,       R1K,    0.5,    3,   DcvMeter::DCVM_10_V },
        {   19,     2.5,   50e-6,    0.5,    10000,      R10K,    0.5,    3,   DcvMeter::DCVM_10_V },
        {   20,     2.5,    5e-6,    0.5,   100000,     R100K,    0.5,    3,   DcvMeter::DCVM_10_V },
        {   21,     5.0,  500e-9,    3.0, 10000000,      R10M,    0.5,    3,   DcvMeter::DCVM_10_V },
                
        {   22,     2.5,  500e-3,    0.5,        1,       R1,    0.25,    4,   DcvMeter::DCVM_10_V },
        {   23,     2.5,   50e-3,    0.5,       10,      R10,    0.25,    4,   DcvMeter::DCVM_10_V },
        {   24,     2.5,    5e-3,    0.5,      100,     R100,     0.5,    4,   DcvMeter::DCVM_10_V },
        {   25,     2.5,  500e-6,    0.5,     1000,      R1K,     0.5,    4,   DcvMeter::DCVM_10_V },
        {   26,     2.5,   50e-6,    0.5,    10000,     R10K,     0.5,    4,   DcvMeter::DCVM_10_V },
        {   27,     2.5,    5e-6,    0.5,   100000,    R100K,     0.5,    4,   DcvMeter::DCVM_10_V },
        {   28,     5.0,  500e-9,    2.5, 10000000,     R10M,     0.5,    4,   DcvMeter::DCVM_10_V },

    };
    
    bool testPassed(true);
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int verbose(0);
    // Default(0) to run all testpoint.
    int selectedTpIdx(0);
    int gangIdx(0);
    int samples(2048);
    int testPointNum(0);
    bool useStartMeasure(false);

    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("GangIdx", gangIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("TestPointNum", testPointNum);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);

    int meterType(1);
    int calInterval(0);
    std::string limName;
    
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
    std::string dmmType("");
    std::string calInt("");
    if (meterType == 3458)
        dmmType = "_3458";
    else if (meterType == 34401)
        dmmType = "_34401";
    if (calInterval == 0)
        calInt = "_6months";
    else if (calInterval == 1)
        calInt = "_30days";
    else if (calInterval == 2)
        calInt = "_24hr";
    limName = calInt + dmmType;
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first; //use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        PinML      msrPins; // Only reserve the qualified channels.
        utl_IPinML msrIPins;
        VI100_DcvUtil::GetAPinsOfAllBanks(thisCageiPinML, msrPins, msrIPins);

        // Initialize the VI100 ===
        VI.Initialize(msrPins);
        VI.SetMeasureSamples(msrPins, samples);
        VI.SetTimeout(samples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom

        // Sharkfin setup ===
        int sharkfinDutPwrDly = 1e+6;
        int sharkfinRlyDly    = 3e+3;
        if (VI100_DcvUtil::isSim()) {
            sharkfinDutPwrDly = 0;
            sharkfinRlyDly    = 0;
        }

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace(false);
        if (verbose >= 1)
            enableSharkfinTrace = true;

        if (thisCage == 0) {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
            sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
            sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
        
        for(auto tp : accuracyStructs) {
            if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                continue;
            if(gangIdx != 0 && gangIdx != tp.gang)
                continue;
            
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, tp.iRange);
            VI.SetClampsI(msrPins, tp.iRange, -tp.iRange);
            
            double dummyVar(0.0);
            double fvOffsetSpec(0.0);
            double fvGainSpec(0.0);
            double miOffsetSpec(0.0);
            double miGainSpec(0.0);
            stringstream limitName;
            limitName << "FvGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "FvOffsetSpec_" << tp.vRange << "V" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
            
            limitName.str("");
            limitName << "MIGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
            
            for (int bankCnt = 0; bankCnt < VI100_DcvUtil::BankPerSegment * 2; ++bankCnt) {
                // Group master channel
                std::vector<int> masterChVec;
                int masterChIdx = (bankCnt * VI100_DcvUtil::channelPerBank) * NUM_RESOURCES_PER_CHANNEL;
                if (tp.idx > 7 && tp.idx < 15)
                    masterChIdx += (2*NUM_RESOURCES_PER_CHANNEL);
                masterChVec.push_back(masterChIdx);
                PinGroupFilter filtGrpMaster(msrIPins, masterChVec);
                utl_IPinML masterIPins = filtGrpMaster.PinMLGroup();
                PinML masterPins = UTL_GetPinMLFromPgid(masterIPins.GetPgid());
                // Group Ganging channel
                std::vector<int> gangChVec;
                int gangPins(tp.gang);
                for (int gangCnt = 0; gangCnt < gangPins; ++gangCnt) {
                    int gangChIdx = (bankCnt * VI100_DcvUtil::channelPerBank + gangCnt) * NUM_RESOURCES_PER_CHANNEL;
                    if (tp.idx > 7 && tp.idx < 15)
                      gangChIdx +=  (2*NUM_RESOURCES_PER_CHANNEL);
                    // Gang x1 uses Channels 1 (index 0)
                    // Gang x2 uses Channels 1,2 (index 0, 2)
                    // Gang x2 uses Channels 3,4 (index 4, 6)
                    // Gang x3 uses Channels 1,2,4 (index 0, 2, 6)
                    // Gang x4 uses Channels 1,2,3,4 (index 0, 2, 4, 6)
                    if (gangCnt == 2)
                      gangChIdx += NUM_RESOURCES_PER_CHANNEL; // Ch4 (index 6)
                    else if (gangCnt == 3)
                      gangChIdx -= NUM_RESOURCES_PER_CHANNEL; // Ch3 (index 4)
                    gangChVec.push_back(gangChIdx);
                }
                PinGroupFilter filtGrpGang(msrIPins, gangChVec);
                utl_IPinML gangChIPins = filtGrpGang.PinMLGroup();
                PinML gangChPins = UTL_GetPinMLFromPgid(gangChIPins.GetPgid());
                PinML slavePins = gangChPins;
                if (tp.gang > 1)
                    slavePins = gangChPins - masterPins;
                if (verbose > 0) {
                    std::cout << "gangChPin: " << gangChPins << std::endl;
                    std::cout << "slavePins: " << slavePins << std::endl;
                }
                if (gangChIPins.GetNumPins() == 0) // If without qualified ganging channels, skip test.
                    continue;
                
                StringS sharkfinChRly("ChRly");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                // Add to the active group
                sharkfinObj.SharkfinChannelSet(masterPins, RLY_CLOSE);
                int bankIdx = bankCnt / 2;
                //sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
                sharkfinObj.SharkfinLoad(tp.rLoadType, bankIdx, RLY_CLOSE);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose > 0) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }
                
                VI100_DcvUtil::SafeMode(gangChIPins);
                VI100_DcvUtil::ConnectKelvinSwitches(gangChIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                
                int multiply(0);
                multiply = tp.gang;
                
                int gangFactor(tp.gang);
                double vForce(0.0);
                if (tp.idx % 7 == 0)
                    VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, 0.08 * gangFactor, 30, UTL_VOID, UTL_VOID, 0.08, UTL_VOID); //30V //80mA//160mA//240mA//320mA
                else
                    VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, VI100_DcvUtil::r500mA * gangFactor, tp.vForce * multiply); //3V //500mA//1A//1.5A//2A
                VI.SetClampsI(masterPins, VI100_DcvUtil::r500nA * multiply, -VI100_DcvUtil::r500nA * multiply);
                VI.SetMeasureIRange(masterPins, tp.iRange * multiply);
                VI.SetClampsI(masterPins, tp.iRange * multiply, -tp.iRange * multiply);
                VI.SetClampsV(masterPins, tp.vForce * multiply, -tp.vForce * multiply);
                double resistor(0.0);
                for (int testPoint = 0; testPoint < testPointNum; ++testPoint) {
                    vForce = -tp.vForce * multiply + (testPoint * (tp.vForce * 2 * multiply) / (testPointNum - 1));
                    VI.ForceV(masterPins, vForce, tp.vRange * multiply);
                    VI.Gate(masterPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
                    if (tp.idx % 7 == 0)
                        Cosmos::MicroSecDelay::wait(100e3); // only 10M test case, 100ms delay
                    double expectVal = vForce / tp.rLoad;
                    double adcMeasureV(0.0);
                    FloatM1D measureI(masterPins.GetNumPins(), 0.0);
                    FloatM1D measureV(masterPins.GetNumPins(), 0.0);
                    FloatM1D actualValue(masterPins.GetNumPins(), 0.0);
                    FloatM1D fvError(masterPins.GetNumPins(), 0.0);
                    FloatM1D miError(masterPins.GetNumPins(), 0.0);
                    
                    if (useStartMeasure) {
                        VI.ClearMeasurements(masterPins);
                        VI.StartMeasure(masterPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, tp.iRange * multiply, samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureIAverage(masterPins, measureI, expectVal);
                    if (useStartMeasure)            
                        VI.ReadMeasureAverage(masterPins, measureI, expectVal);
                    VI.MeasureVAverage(masterPins, measureV, expectVal);
                    if (verbose == 0) {
                        resistor = fabs(measureV[SITE_1][0] / measureI[SITE_1][0]);
                        if (verbose > 1) {
                            std::cout << "ADC MV: " << measureV[SITE_1][0] << std::endl;
                            std::cout << "ADC MI: " << measureI[SITE_1][0] << std::endl;
                            std::cout << "Resistor = ADC MV / ADC MI: " << resistor << std::endl;
                        }
                    }
                    adcMeasureV = measureV[SITE_1][0];
                    actualValue = adcMeasureV;
                    fvError = vForce - adcMeasureV;
                    miError = vForce / tp.rLoad - measureI;
                    double expectedValue = vForce / resistor;
                    
                    double tpFVRangeExpect(vForce);
                    double tpFVRangeLoLim = vForce - ((fabs(vForce) * fvGainSpec + fvOffsetSpec * gangFactor));
                    double tpFVRangeHiLim = vForce + ((fabs(vForce) * fvGainSpec + fvOffsetSpec * gangFactor));
                    
                    double tpMIRangeExpect(expectedValue);
                    double tpMIRangeLoLim = expectedValue - (fabs(expectedValue) * miGainSpec + miOffsetSpec * gangFactor) - ((fabs(vForce) * fvGainSpec + fvOffsetSpec) / resistor);
                    double tpMIRangeHiLim = expectedValue + (fabs(expectedValue) * miGainSpec + miOffsetSpec * gangFactor) + ((fabs(vForce) * fvGainSpec + fvOffsetSpec) / resistor);
                    
                    double tpMIRangeAdjExpect(0);
                    double tpMIRangeAdjLoLim = tpMIRangeAdjExpect - ((fabs(tpMIRangeAdjExpect) * miGainSpec + miOffsetSpec * gangFactor));
                    double tpMIRangeAdjHiLim = tpMIRangeAdjExpect + ((fabs(tpMIRangeAdjExpect) * miGainSpec + miOffsetSpec * gangFactor));

                    stringstream dLogMsg;
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceV:" 
                    << vForce << " / Gang x" << gangFactor << " / DMM MV" << std::endl;

                    int measureDlogId = tp.idx * 10000 + testPoint * 100;
                    
                    if (VI100_DcvUtil::isSim()) {
                        actualValue = tpFVRangeExpect;
                        measureI = tpMIRangeExpect;
                    }
                        
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceV:" 
                    << vForce << " / Gang x" << gangFactor << " / ADC MV" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ actualValue[SITE_1],
                        /* expected  */ tpFVRangeExpect,
                        /* loLim     */ tpFVRangeLoLim,
                        /* hiLim     */ tpFVRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceV:" 
                    << vForce << " / Gang x" << gangFactor << " / Resistor: " << resistor << " / ADC MI" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ measureI[SITE_1],
                        /* expected  */ tpMIRangeExpect,
                        /* loLim     */ tpMIRangeLoLim,
                        /* hiLim     */ tpMIRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    FloatM1D tpMIRangeAdj(masterPins.GetNumPins(), 0.0);
                    tpMIRangeAdj = vForce / resistor - measureI;;
                    if (VI100_DcvUtil::isSim())
                        tpMIRangeAdj = tpMIRangeAdjExpect;
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceV:" 
                    << vForce << " / Gang x" << gangFactor << " / Resistor: " << resistor << " / ADC MI Error ((Ideal FV / real rLoad) - ADC MI)" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ tpMIRangeAdj[SITE_1],
                        /* expected  */ tpMIRangeAdjExpect,
                        /* loLim     */ tpMIRangeAdjLoLim,
                        /* hiLim     */ tpMIRangeAdjHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                }

                VI.ForceV(masterPins, 0.0);
                VI.SetClampsV(masterPins, 0.5, -0.5);
                VI.Gate(masterPins, VI_GATE_OFF_HIZ);
                VI.SetConfigIndependent(masterPins);
                VI100_DcvUtil::IsZeroVolts(gangChIPins);
                VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                
                // Reset rLoad relay (Set as open)
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                sharkfinObj.SharkfinReset();
            }
        }

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageGangingAccuracy::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}