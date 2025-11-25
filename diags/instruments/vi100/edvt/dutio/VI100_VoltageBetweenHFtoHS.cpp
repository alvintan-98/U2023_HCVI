/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_VoltageBetweenHFtoHS.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_VoltageBetweenHFtoHS.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "DcvMeter.h"
#include "dev/PinGroupFilter.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include <string.h>
#include <ctime>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace std;
using namespace VI100SHARKFIN;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_VoltageBetweenHFtoHS::Execute(const utl_IPinML& iPins)
{
    struct voltageBetweenHFtoHSStruct
    {
        int idx;
        int forceMode;
        double rLoad;
        double bandwidth;
        double vRange;
        double iRange;
        double forceValue;
        double clamp;
        DcvMeter::Measure_Range dmmVRange;
        double posRail;
        double negRail;
        double diffValue;

        // Constructor
        voltageBetweenHFtoHSStruct(
                int idx,
                int forceMode,
                double rLoad,
                double bandwidth,
                double vRange,
                double iRange,
                double forceValue,
                double clamp,
                DcvMeter::Measure_Range dmmVRange,
                double posRail,
                double negRail,
                double diffValue) :
            idx(idx),
            forceMode(forceMode),
            rLoad(rLoad),
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            forceValue(forceValue),
            clamp(clamp),
            dmmVRange(dmmVRange),
            posRail(posRail),
            negRail(negRail),
            diffValue(diffValue)
        {}
    };
    
    std::vector<voltageBetweenHFtoHSStruct> voltageBetweenHFtoHSStructs = {
        //  idx   forceMode  rLoad   bandwidth  vRange  iRange  forceValue   clamp       dmmVRange        posRail  negRail  diffValue
        //  ---   ---------  -----   ---------  ------  ------  ----------  ------  --------------------  -------  -------  ---------
        {    1,          0,   1e3,        5e3,    5.0,   5e-3,        5.0,    5e-3,  DcvMeter::DCVM_10_V,    7.0,     0.0,       0.2 },
        {    2,          1,   1e3,        5e3,    5.0,   5e-3,       5e-3,     5.0,  DcvMeter::DCVM_10_V,    7.0,     0.0,       0.2 },
        {    3,          0,   1e3,        5e3,   25.0,  50e-3,       12.5,   50e-3, DcvMeter::DCVM_100_V,   14.5,     0.0,       0.5 },
        {    4,          1,   1e3,        5e3,   25.0,  50e-3,    12.5e-3,    13.0, DcvMeter::DCVM_100_V,   14.5,     0.0,       0.5 },
        {    5,          0,   100,        5e3,    5.0,  50e-3,        2.5,   50e-3,  DcvMeter::DCVM_10_V,    7.5,     0.0,       1.0 },
        {    6,          1,   100,        5e3,    5.0,  50e-3,      25e-3,     3.5,  DcvMeter::DCVM_10_V,    7.5,     0.0,       1.0 },
        {    7,          0,   100,        5e3,    5.0,  50e-3,        5.0,   50e-3,  DcvMeter::DCVM_10_V,   10.0,     0.0,       2.0 },
        {    8,          1,   100,        5e3,   10.0,  50e-3,      50e-3,     7.0,  DcvMeter::DCVM_10_V,   10.0,     0.0,       2.0 },
        {    9,          0,   1e3,        5e3,    5.0,   5e-3,       -5.0,    5e-3,  DcvMeter::DCVM_10_V,    0.0,    -7.5,      -0.2 },
        {   10,          1,   1e3,        5e3,    5.0,   5e-3,      -5e-3,    -5.0,  DcvMeter::DCVM_10_V,    0.0,    -7.5,      -0.2 },
        {   11,          0,   1e3,        5e3,   25.0,  50e-3,      -12.5,   50e-3, DcvMeter::DCVM_100_V,    0.0,   -13.0,      -0.5 },
        {   12,          1,   1e3,        5e3,   25.0,  50e-3,   -12.5e-3,   -13.0, DcvMeter::DCVM_100_V,    0.0,   -13.0,      -0.5 },
        {   13,          0,   100,        5e3,    5.0,  50e-3,       -2.5,   50e-3,  DcvMeter::DCVM_10_V,    0.0,    -7.5,      -1.0 },
        {   14,          1,   100,        5e3,    5.0,  50e-3,     -25e-3,    -3.5,  DcvMeter::DCVM_10_V,    0.0,    -7.5,      -1.0 },
        {   15,          0,   100,        5e3,    5.0,  50e-3,       -5.0,   50e-3,  DcvMeter::DCVM_10_V,    0.0,   -10.0,      -2.0 },
        {   16,          1,   100,        5e3,   10.0,  50e-3,     -50e-3,    -7.0,  DcvMeter::DCVM_10_V,    0.0,   -10.0,      -2.0 },
    };
    
    StringS dmmMiRelayName[8] = {
    "K21,K12,U7,U34,U4_1,U5_1,K9_1",
    "K23,K12,U7,U34,U4_1,U5_1,K9_1",
    "K25,K18,U11,U33,U4_2,U5_2,K9_2",
    "K7,K18,U11,U33,U4_2,U5_2,K9_2",
    "K11,K8,U15,U36,U4_3,U5_3,K9_3",
    "K17,K8,U15,U36,U4_3,U5_3,K9_3",
    "K37,K15,U19,U35,U4_4,U5_4,K9_4",
    "K39,K15,U19,U35,U4_4,U5_4,K9_4"};
    
    StringS k17RelayName[4] = {
    "0,2",
    "0,4",
    "0,8",
    "0,16"};
    
    string forceModeName[2] = {"FV", "FI"};
    string railModeName[2] = {"Auto Rails","Expert Rails"};
    string rLoadName[2] = {"Connect Resistor Load", "Disconnect Resistor Load"};
    
    
    bool testPassed(true);
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int verbose(0);
    // Default(0) to run all testpoint.
    int selectedTpIdx(0);
    int samples(2048);
    bool useSystemDmm(false);
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("UseSystemDmm", useSystemDmm);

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

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    VI.EnableAutomaticRails(viAPins);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI.SetMeasureSamples(viAPins, samples);

    // Sharkfin setup ===
    constexpr int sharkfinDutPwrDly = 1e+6;
    constexpr int sharkfinRlyDly    = 3000;

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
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
        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);
        
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr)
        {
            PinM       msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int        slot = (*pinItr).GetBoardSlot();
            int        chan = (*pinItr).GetBoardChannel() + 1;
            
            // Sharkfin: Close HS, HF, and 1-ohm load relay for channel 1
            sharkfinObj.SharkfinRelayClearAll();
            StringS sharkfinChRly("ChRly");
            sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
            sharkfinObj.SharkfinGroupSet(sharkfinChRly);
            // One sharkfin load bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;
            int relayIdx = (chan - 1) / 4;
            sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[relayIdx], RLY_CLOSE);
            sharkfinObj.SharkfinSPI2(k17RelayName[bankIdx]);
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            if (verbose) {
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }
            int thcSlotNum(0);
            if(slot < 20)
                thcSlotNum = FIRST_THCTL_SLOT;
            else
                thcSlotNum = SECOND_THCTL_SLOT;
    
            VI100_DcvUtil::SafeMode(msriPin);
            if(useSystemDmm) {
                g_dcv_meter->ConnectDVMVoltage(slot);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
                VI100_DcvUtil::ConnectCalBusToBackplane(msriPin, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(msriPin, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            }
            else
                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            for(int modeLoop = 0; modeLoop < 2; ++modeLoop) {
                for(auto tp : voltageBetweenHFtoHSStructs) {
                    // Run the selected test point. selectedTpIdx start from 1.
                    if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                        continue;
                    int setupCount(1);
                    double dmmMeasV[2] = { 0 };
                    if(tp.forceMode == 0)
                        setupCount = 2;
                    for(int setup = 0; setup < setupCount; ++setup) {
                        if(modeLoop == 1)
                            VI.SetRailsV(msrPin, tp.posRail, tp.negRail);
                        else
                            VI.EnableAutomaticRails(msrPin);
                        if(setup == 0) {
                            if(tp.rLoad == 100)
                                sharkfinObj.SharkfinLoad(R100, bankIdx, RLY_CLOSE);
                            else if(tp.rLoad == 1000)
                                sharkfinObj.SharkfinLoad(R1K, bankIdx, RLY_CLOSE);
                            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                        }
                        if (verbose) {
                            sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                        }
                        
                        double dummyVar(0.0);
                        double fiOffsetSpec(0.0);
                        double fiGainSpec(0.0);
                        double miOffsetSpec(0.0);
                        double miGainSpec(0.0);
                        double fvOffsetSpec(0.0);
                        double fvGainSpec(0.0);
                        double mvOffsetSpec(0.0);
                        double mvGainSpec(0.0);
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
                        
                        limitName.str("");
                        limitName << "FvGainSpec" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "FvOffsetSpec_" << tp.vRange << "V" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "MvGainSpec" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "MvOffsetSpec_" << tp.vRange << "V" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                        
                        //NPLC=1
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, tp.dmmVRange, DcvMeter::DCVM_SLOW_RATE, 1E-3);
                        //NPLC=10
                        //g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, tp.dmmVRange, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                        VI.SetBandwidth(msrPin, tp.bandwidth);
                        if(tp.forceMode == 0 ) { //FV mode
                            VI.Force(msrPin, VI_FORCE_V, tp.forceValue, tp.vRange, tp.iRange, tp.clamp, -tp.clamp, UTL_VOID);
                        }
                        else if(tp.forceMode == 1 && tp.forceValue > 0) { // FI mode
                            VI.Force(msrPin, VI_FORCE_I, tp.forceValue, tp.iRange, tp.vRange, tp.clamp, 0.0, UTL_VOID);
                        }
                        else if(tp.forceMode == 1 && tp.forceValue < 0) {
                            VI.Force(msrPin, VI_FORCE_I, tp.forceValue, tp.iRange, tp.vRange, 0.0, tp.clamp, UTL_VOID);
                        }
                        VI.Gate(msrPin, VI_GATE_ON);
                        VI.Wait(msrPin);
#if 0
                        FloatM2D capVResult(msriPin.GetNumPins(),samples); 
                        const double simV = 0.25; // Simulation data
                        VI.ClearMeasurements(msrPin);
                        VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, tp.vRange, samples, UTL_VOID);
                        VI.ReadMeasureSamples(msrPin, capVResult, simV);
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "After Capture Samples", "After Samples Capture");
#endif
    
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(50000);//3ms delay
#endif
                        double expectVal = tp.forceValue;
                        double meterMeasureV(0.0);
                        FloatM1D measureI(msriPin.GetNumPins(), 0.0);
                        FloatM1D measureV(msriPin.GetNumPins(), 0.0);
                        
                        VI.MeasureIAverage(msrPin, measureI, expectVal);
                        VI.MeasureVAverage(msrPin, measureV, expectVal);
                        g_dcv_meter->make_meter_measurement(meterMeasureV);
                        
                        double loMultiplyRate(0.0);
                        double hiMultiplyRate(0.0);
                        if(tp.forceValue > 0) {
                            loMultiplyRate = 0.99;
                            hiMultiplyRate = 1.01;
                        }
                        else {
                            loMultiplyRate = 1.01;
                            hiMultiplyRate = 0.99;
                        }
                        
                        double tpFvExpect(tp.forceValue);
                        double tpFvLoLim = tp.forceValue - (fabs(tp.forceValue) * fvGainSpec + fvOffsetSpec);
                        double tpFvHiLim = tp.forceValue + (fabs(tp.forceValue) * fvGainSpec + fvOffsetSpec);
                        
                        double tpFvMvExpect(tp.forceValue);
                        double tpFvMvLoLim = tpFvLoLim - (fabs(tp.forceValue) * mvGainSpec + mvOffsetSpec);
                        double tpFVMvLoLim = tpFvHiLim + (fabs(tp.forceValue) * mvGainSpec + mvOffsetSpec);
                        
                        double tpFvRloadMiExpect = tp.forceValue / tp.rLoad;
                        double tpFvRloadMiLoLim = (tpFvLoLim / tp.rLoad - (fabs(tpFvRloadMiExpect) * miGainSpec + miOffsetSpec)) * loMultiplyRate;
                        double tpFvRloadMiHiLim = (tpFvHiLim / tp.rLoad + (fabs(tpFvRloadMiExpect) * miGainSpec + miOffsetSpec)) * hiMultiplyRate;
                        
                        double tpFiRloadExpect(tp.forceValue*tp.rLoad);
                        double tpFiRloadLoLim = ((tp.forceValue - (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * tp.rLoad) * loMultiplyRate;
                        double tpFiRloadHiLim = ((tp.forceValue + (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * tp.rLoad) * hiMultiplyRate;
                        
                        double tpFiRloadMvExpect(tp.forceValue*tp.rLoad);
                        double tpFiRloadMvLoLim = ((tp.forceValue - (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * tp.rLoad - (fabs(tp.forceValue*tp.rLoad) * mvGainSpec + mvOffsetSpec)) * loMultiplyRate;
                        double tpFiRloadMvHiLim = ((tp.forceValue + (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * tp.rLoad + (fabs(tp.forceValue*tp.rLoad) * mvGainSpec + mvOffsetSpec)) * hiMultiplyRate;
                                    
                        double tpFiMiExpect(tp.forceValue);
                        double tpFiMiLoLim = tp.forceValue - (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec) - (fabs(tp.forceValue) * miGainSpec + miOffsetSpec);
                        double tpFiMiHiLim = tp.forceValue + (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec) + (fabs(tp.forceValue) * miGainSpec + miOffsetSpec);
            
                        double newRload = tp.rLoad + 40.2;
                        double tpFiRloadMvOpenHSExpect (tp.forceValue*newRload);
                        double tpFiRloadMvOpenHSLoLim = ((tp.forceValue - (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * newRload - (fabs(tp.forceValue*newRload) * mvGainSpec + mvOffsetSpec)) * loMultiplyRate;
                        double tpFiRloadMvOpenHSHiLim = ((tp.forceValue + (fabs(tp.forceValue) * fiGainSpec + fiOffsetSpec)) * newRload + (fabs(tp.forceValue*newRload) * mvGainSpec + mvOffsetSpec)) * hiMultiplyRate;
                        
                        double oldMv = measureV[SITE_1][0];
                        double newMv(0.0);
                        stringstream dLogMsg;
                        int measureDlogId = modeLoop * 10000 + tp.idx * 100 + setup;
                        
                        if(tp.forceMode == 0) {
                            dmmMeasV[setup] = meterMeasureV;
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / FvRange:" << tp.vRange << "V / DMM MV / " << rLoadName[setup] << std::endl;
                            if (VI100_DcvUtil::isSim())
                                meterMeasureV = tpFvExpect;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasureV,
                                /* expected */ tpFvExpect,
                                /* loLim    */ tpFvLoLim,
                                /* hiLim    */ tpFvHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                                
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / MvRange:" << tp.vRange << "V / ADC MV / " << rLoadName[setup] << std::endl;
                            measureDlogId += 10;
                            if (VI100_DcvUtil::isSim())
                                measureV[SITE_1][0] = tpFvMvExpect;
                                
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureV[SITE_1][0],
                                /* expected */ tpFvMvExpect,
                                /* loLim    */ tpFvMvLoLim,
                                /* hiLim    */ tpFVMvLoLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            if(setup == 1) {
                                tpFvRloadMiExpect = 0.0;
                                tpFvRloadMiLoLim = -miOffsetSpec;
                                tpFvRloadMiHiLim = miOffsetSpec;
                            }
                            if (VI100_DcvUtil::isSim())
                                measureI[SITE_1][0] = tpFvRloadMiExpect;
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / MiRange:" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ADC MI / " << rLoadName[setup] << std::endl;
                            measureDlogId += 10;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureI[SITE_1][0],
                                /* expected */ tpFvRloadMiExpect,
                                /* loLim    */ tpFvRloadMiLoLim,
                                /* hiLim    */ tpFvRloadMiHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                                
                            if(setup == 1) {
                                dLogMsg.str("");
                                dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                                << " / FvRange:" << tp.vRange << "V / DMM2 - DMM1 " << std::endl;
                                double dmmDiff = dmmMeasV[1] - dmmMeasV[0];
                                if (VI100_DcvUtil::isSim())
                                    dmmDiff = 0.0;
                                measureDlogId += 10;
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ dmmDiff,
                                    /* expected */ 0.0,
                                    /* loLim    */ -mvOffsetSpec,
                                    /* hiLim    */ mvOffsetSpec,
                                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ dLogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                            }
                            
                            VI.ForceV(msrPin, 0.0, tp.vRange);
                            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                        }
                        else {
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / FiRange:" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / Rload:" << tp.rLoad << "ohm / DMM MV" << std::endl;
                            if (VI100_DcvUtil::isSim())
                                meterMeasureV = tpFiRloadExpect;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ meterMeasureV,
                                /* expected */ tpFiRloadExpect,
                                /* loLim    */ tpFiRloadLoLim,
                                /* hiLim    */ tpFiRloadHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                                
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / MvRange:" << tp.vRange << "V / Rload:" << tp.rLoad << "ohm / ADC MV" << std::endl;
                            measureDlogId += 10;
                            if (VI100_DcvUtil::isSim())
                                measureV[SITE_1][0] = tpFiRloadMvExpect;
                                
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureV[SITE_1][0],
                                /* expected */ tpFiRloadMvExpect,
                                /* loLim    */ tpFiRloadMvLoLim,
                                /* hiLim    */ tpFiRloadMvHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            if (VI100_DcvUtil::isSim())
                                measureI[SITE_1][0] = tpFiMiExpect;
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - " << forceModeName[tp.forceMode] << " / " << railModeName[modeLoop] 
                            << " / MiRange:" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / Rload:" << tp.rLoad << "ohm / ADC MI" << std::endl;
                            measureDlogId += 10;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureI[SITE_1][0],
                                /* expected */ tpFiMiExpect,
                                /* loLim    */ tpFiMiLoLim,
                                /* hiLim    */ tpFiMiHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            VI.SetClampsV(msrPin, 0.0, -0.0);
                            VI.ForceI(msrPin, 0.0, tp.iRange);
                            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                            VI100_DcvUtil::SafeMode(msriPin);
                            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::DISCONNECT);
                            
                            
                            if(tp.forceMode == 1 && tp.forceValue > 0) {
                                VI.Force(msrPin, VI_FORCE_I, tp.forceValue, tp.iRange, tp.vRange, tp.clamp, 0.0, UTL_VOID);
                            }
                            else if(tp.forceMode == 1 && tp.forceValue < 0) {
                                VI.Force(msrPin, VI_FORCE_I, tp.forceValue, tp.iRange, tp.vRange, 0.0, tp.clamp, UTL_VOID);
                            }
                            VI.Gate(msrPin, VI_GATE_ON);
                            VI.Wait(msrPin);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(50000);//3ms delay
#endif
                            VI.MeasureVAverage(msrPin, measureV, expectVal);
                            newMv = measureV[SITE_1][0];
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - Local Kelvin / " << railModeName[modeLoop] 
                            << " / FiRange:" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / Rload:" << newRload << "ohm / ADC MV" << std::endl;
                            if (VI100_DcvUtil::isSim())
                                measureV = tpFiRloadMvOpenHSExpect;
                            measureDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ measureV[SITE_1][0],
                                /* expected */ tpFiRloadMvOpenHSExpect,
                                /* loLim    */ tpFiRloadMvOpenHSLoLim,
                                /* hiLim    */ tpFiRloadMvOpenHSHiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            dLogMsg.str("");
                            dLogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.diffValue << "V - (High Kelvin - Local Kelvin) / " << railModeName[modeLoop];
                            double diffMv = newMv - oldMv;
                            if (VI100_DcvUtil::isSim())
                                diffMv = tpFiRloadMvOpenHSExpect-tpFiRloadMvExpect;
                            measureDlogId += 10;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ diffMv,
                                /* expected */ tpFiRloadMvOpenHSExpect-tpFiRloadMvExpect,
                                /* loLim    */ tpFiRloadMvOpenHSLoLim-tpFiRloadMvExpect,
                                /* hiLim    */ tpFiRloadMvOpenHSHiLim-tpFiRloadMvExpect,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ dLogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            VI.SetClampsV(msrPin, 0.0, -0.0);
                            VI.ForceI(msrPin, 0.0, tp.iRange);
                            VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                            VI100_DcvUtil::SafeMode(msriPin);
                            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                        }
                        if(tp.rLoad == 100)
                            sharkfinObj.SharkfinLoad(R100, bankIdx, RLY_OPEN);
                        else if(tp.rLoad == 1000)
                            sharkfinObj.SharkfinLoad(R1K, bankIdx, RLY_OPEN);
                        sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                        if (verbose) {
                            sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                        }
                    }// setup
                } // tp loop
            } // auto mode and expert mode loop
            
            VI100_DcvUtil::SafeMode(viAPins);
            if(useSystemDmm) {
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
                VI100_DcvUtil::ConnectCalBusToBackplane(viAiPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(viAiPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            }
            else
                VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

            // Reset rLoad relay (Set as open)
            sharkfinObj.SharkfinRelaySet(RLY_OPEN);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        } // utl_IPinMLIter

        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr

    g_dcv_meter->meter_reset();
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_VoltageBetweenHFtoHS::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
