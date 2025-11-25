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
// Module: VI100_ForceCurrentGangingAccuracy.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceCurrentGangingAccuracy.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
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
LTXC::DCVAPI::DiagStatus VI100_ForceCurrentGangingAccuracy::Execute(const utl_IPinML& iPins)
{
    struct accuracyStruct
    {
        int idx;
        double iRange;
        double iForce;
        double vClamp;
        int gang;
        DcvMeter::Measure_Range dmmIRange;

        // Constructor
        accuracyStruct(
                int idx,
                double iRange,
                double iForce,
                double vClamp,
                int gang,
                DcvMeter::Measure_Range dmmIRange) :
            idx(idx),
            iRange(iRange),
            iForce(iForce),
            vClamp(vClamp),
            gang(gang),
            dmmIRange(dmmIRange)
        {}
    };
    
    std::vector<accuracyStruct> accuracyStructs = {
        //  idx  iRange   iForce   vClamp  gang          dmmIRange
        //  ---  -------  -------  ------  ----  ---------------------------
        //gang x 2 (ch1 & ch2)
        {    1,  500e-3,  500e-3,    0.7,    2,         DcvMeter::DCVM_1_I },
        {    2,   50e-3,   50e-3,    0.5,    2, DcvMeter::DCVM_100_MILLI_I },
        {    3,    5e-3,    5e-3,    0.5,    2,  DcvMeter::DCVM_10_MILLI_I },
        {    4,  500e-6,  500e-6,    0.5,    2,   DcvMeter::DCVM_1_MILLI_I },
        {    5,   50e-6,   50e-6,    0.5,    2, DcvMeter::DCVM_100_MICRO_I },
        {    6,    5e-6,    5e-6,    0.5,    2,  DcvMeter::DCVM_10_MICRO_I },
        {    7,  500e-9,  500e-9,    0.5,    2,   DcvMeter::DCVM_1_MICRO_I },
        //gang x 2 (ch3 & ch4)
        {    8,  500e-3,  500e-3,    0.7,    2,         DcvMeter::DCVM_1_I },
        {    9,   50e-3,   50e-3,    0.5,    2, DcvMeter::DCVM_100_MILLI_I },
        {   10,    5e-3,    5e-3,    0.5,    2,  DcvMeter::DCVM_10_MILLI_I },
        {   11,  500e-6,  500e-6,    0.5,    2,   DcvMeter::DCVM_1_MILLI_I },
        {   12,   50e-6,   50e-6,    0.5,    2, DcvMeter::DCVM_100_MICRO_I },
        {   13,    5e-6,    5e-6,    0.5,    2,  DcvMeter::DCVM_10_MICRO_I },
        {   14,  500e-9,  500e-9,    0.5,    2,   DcvMeter::DCVM_1_MICRO_I },
        
        {   15,  500e-3,  500e-3,    0.7,    3,         DcvMeter::DCVM_1_I },
        {   16,   50e-3,   50e-3,    0.7,    3,         DcvMeter::DCVM_1_I },
        {   17,    5e-3,    5e-3,    0.5,    3, DcvMeter::DCVM_100_MILLI_I },
        {   18,  500e-6,  500e-6,    0.5,    3,  DcvMeter::DCVM_10_MILLI_I },
        {   19,   50e-6,   50e-6,    0.5,    3,   DcvMeter::DCVM_1_MILLI_I },
        {   20,    5e-6,    5e-6,    0.5,    3, DcvMeter::DCVM_100_MICRO_I },
        {   21,  500e-9,  500e-9,    0.5,    3,  DcvMeter::DCVM_10_MICRO_I },
        
        {   22,  500e-3,  500e-3,    0.7,    4,         DcvMeter::DCVM_1_I },
        {   23,   50e-3,   50e-3,    0.7,    4,         DcvMeter::DCVM_1_I },
        {   24,    5e-3,    5e-3,    0.5,    4, DcvMeter::DCVM_100_MILLI_I },
        {   25,  500e-6,  500e-6,    0.5,    4,  DcvMeter::DCVM_10_MILLI_I },
        {   26,   50e-6,   50e-6,    0.5,    4,   DcvMeter::DCVM_1_MILLI_I },
        {   27,    5e-6,    5e-6,    0.5,    4, DcvMeter::DCVM_100_MICRO_I },
        {   28,  500e-9,  500e-9,    0.5,    4,  DcvMeter::DCVM_10_MICRO_I },

    };

    StringS dmmMiRelayName[8] = {
    "K21,K12,U8,K9_1,K1_1,K10_1",
    "K23,K12,U8,K9_1,K1_1,K10_1",
    "K25,K18,U12,K9_2,K1_2,K10_2",
    "K7,K18,U12,K9_2,K1_2,K10_2",
    "K11,K8,U16,K9_3,K1_3,K10_3",
    "K17,K8,U16,K9_3,K1_3,K10_3",
    "K37,K15,U20,K9_4,K1_4,K10_4",
    "K39,K15,U20,K9_4,K1_4,K10_4"};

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

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 500e+3;
    if (VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly    = 0;
    }

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->SetInputResistance(10.0E+09);

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first; // use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second); // this contains all the pins for this cage

        PinML      msrPins; // Only reserve the qualified channels.
        utl_IPinML msrIPins;
        VI100_DcvUtil::GetAPinsOfAllBanks(thisCageiPinML, msrPins, msrIPins);

        VI100_DcvUtil::SafeMode(msrIPins);
        VI100_DcvUtil::ConnectKelvinSwitches(msrIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
        VI.SetMeasureSamples(msrPins, samples);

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

        for (auto tp : accuracyStructs) {
            if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                continue;
            if (gangIdx != 0 && gangIdx != tp.gang)
                continue;
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, tp.iRange);
            VI.SetClampsI(msrPins, tp.iRange, -tp.iRange);

            double dummyVar(0.0);
            double fiOffsetSpec(0.0);
            double fiGainSpec(0.0);
            double miOffsetSpec(0.0);
            double miGainSpec(0.0);
            stringstream limitName;
            limitName << "FIGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIGainSpec" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);

            for (int bankCnt = 0; bankCnt < 8; ++bankCnt) {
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
                if (verbose > 1) {
                    std::cout << "gangChPin: " << gangChPins << std::endl;
                    std::cout << "slavePins: " << slavePins << std::endl;
                }
                if (gangChIPins.GetNumPins() == 0) // If without qualified ganging channels, skip test.
                    continue;

                StringS sharkfinChRly("ChRly");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[bankCnt], RLY_CLOSE);
                int bankIdx = bankCnt / 2;
                sharkfinObj.SharkfinDMM(DMM_MI, bankIdx, RLY_CLOSE);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }

                VI100_DcvUtil::SafeMode(gangChIPins);
                VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

                int multiply(0);
                if (tp.iForce == VI100_DcvUtil::r500mA && tp.gang > 2)
                    multiply = 2;
                else
                    multiply = tp.gang;
                int gangFactor(tp.gang);
                VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, VI100_DcvUtil::r500mA * gangFactor, 5); //500mA//1A//1.5A//2A
                VI.SetClampsI(masterPins, VI100_DcvUtil::r500nA * multiply, -VI100_DcvUtil::r500nA * multiply);
                VI.SetMeasureIRange(masterPins, tp.iRange * multiply);
                VI.SetClampsI(masterPins, tp.iRange * multiply, -tp.iRange * multiply);
                VI.SetMeasureVRange(masterPins, VI100_DcvUtil::r2p5V * multiply);

                for (int testPoint = 0; testPoint < testPointNum; ++testPoint) {
                    double iForce = -tp.iForce * multiply + (testPoint * (tp.iForce * 2 * multiply) / (testPointNum - 1));
                    double expectVal = iForce;
                    double meterMeasureI(0.0);
                    FloatM1D measureI(masterPins.GetNumPins(), 0.0);
                    FloatM1D actualValue(masterPins.GetNumPins(), 0.0);
                    FloatM1D fiError(masterPins.GetNumPins(), 0.0);
                    FloatM1D miError(masterPins.GetNumPins(), 0.0);
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, tp.dmmIRange, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    if (tp.iForce == VI100_DcvUtil::r500mA && testPoint == 0)
                        VI.SetClampsV(masterPins, 0.1, -tp.vClamp * multiply * 2);
                    else if (tp.iForce == VI100_DcvUtil::r500mA && testPoint == 4)
                        VI.SetClampsV(masterPins, tp.vClamp * multiply * 2, -0.1);
                    else
                        VI.SetClampsV(masterPins, tp.vClamp * multiply, -tp.vClamp * multiply);
                    VI.ForceI(masterPins, iForce, tp.iRange * multiply);
                    VI.Gate(masterPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
                    if (useStartMeasure) {
                        VI.ClearMeasurements(masterPins);
                        VI.StartMeasure(masterPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, tp.iRange * multiply, samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureIAverage(masterPins, measureI, expectVal);

                    g_dcv_meter->make_meter_measurement(meterMeasureI);

                    if (useStartMeasure)
                        VI.ReadMeasureAverage(masterPins, measureI, expectVal);

                    actualValue = meterMeasureI;
                    fiError = iForce - meterMeasureI;
                    miError = measureI - meterMeasureI;
                    
                    double tpFIRangeExpect(iForce);
                    double tpFIRangeLoLim = iForce - ((fabs(iForce) * fiGainSpec + fiOffsetSpec * gangFactor));
                    double tpFIRangeHiLim = iForce + ((fabs(iForce) * fiGainSpec + fiOffsetSpec * gangFactor));
                    
                    double tpMIRangeExpect(iForce);
                    double tpMIRangeLoLim = iForce - (fabs(iForce) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec) * gangFactor);
                    double tpMIRangeHiLim = iForce + (fabs(iForce) * (miGainSpec + fiGainSpec) + (miOffsetSpec + fiOffsetSpec) * gangFactor);
                                
                    double tpMIRangeErrExpect(0);
                    double tpMIRangeErrLoLim = tpMIRangeErrExpect - ((miOffsetSpec + fiOffsetSpec) * gangFactor);
                    double tpMIRangeErrHiLim = tpMIRangeErrExpect + ((miOffsetSpec + fiOffsetSpec) * gangFactor);

                    stringstream dLogMsg;
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / Gang x" << gangFactor << " / DMM MI" << std::endl;

                    int measureDlogId = tp.idx * 10000 + testPoint * 100;
                    
                    if (VI100_DcvUtil::isSim()) {
                        actualValue = tpFIRangeExpect;
                        measureI = tpMIRangeExpect;
                    }
                    
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ actualValue[SITE_1],
                        /* expected  */ tpFIRangeExpect,
                        /* loLim     */ tpFIRangeLoLim,
                        /* hiLim     */ tpFIRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);\
                    
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / Gang x" << gangFactor << " / ADC MI" << std::endl;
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
                    
                    FloatM1D tpMIRangeErr(masterPins.GetNumPins(), 0.0);
                    tpMIRangeErr = actualValue[SITE_1] - measureI;  
                    if (VI100_DcvUtil::isSim())
                        tpMIRangeErr = tpMIRangeErrExpect;
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / Gang x" << gangFactor << " / MI Error (DMM MI - ADC MI)" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ tpMIRangeErr[SITE_1],
                        /* expected  */ tpMIRangeErrExpect,
                        /* loLim     */ tpMIRangeErrLoLim,
                        /* hiLim     */ tpMIRangeErrHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                }

                VI.SetClampsV(masterPins, -0.0, 0.0);
                VI.ForceI(masterPins, 0.0);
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
    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentGangingAccuracy::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}