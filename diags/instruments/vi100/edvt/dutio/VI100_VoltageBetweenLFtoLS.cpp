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
// Module: VI100_VoltageBetweenLFtoLS.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_VoltageBetweenLFtoLS.h"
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
#include <string.h>
#include <ctime>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_VoltageBetweenLFtoLS::Execute(const utl_IPinML& iPins)
{
    struct faultLFtoLSVoltageStruct
    {
        int idx;
        double vForceChA;
        double vRangeChA;
        double vForceReverseChA;
        double vRangeReverseChA;
        double vForceChB;
        double vRangeChB;
        double posRailValue;
        double negRailValue;

        // Constructor
        faultLFtoLSVoltageStruct(
                int idx,
                double vForceChA,
                double vRangeChA,
                double vForceReverseChA,
                double vRangeReverseChA,
                double vForceChB,
                double vRangeChB,
                double posRailValue,
                double negRailValue) :
            idx(idx),
            vForceChA(vForceChA),
            vRangeChA(vRangeChA),
            vForceReverseChA(vForceReverseChA),
            vRangeReverseChA(vRangeReverseChA),
            vForceChB(vForceChB),
            vRangeChB(vRangeChB),
            posRailValue(posRailValue),
            negRailValue(negRailValue)
        {}
    };
    
    std::vector<faultLFtoLSVoltageStruct> faultLFtoLSVoltageStructs = {
        //  idx   vForceChA  vRangeChA  vForceReverseChA  vRangeReverseChA  vForceChB  vRangeChB  posRailValue  negRailValue
        //  ---   ---------  ---------  ----------------  ----------------  ---------  ---------  ------------  ------------
        {    1,        5.0,       5.0,             -5.0,              5.0,       0.0,       5.0,          7.0,          -7.0 },
        {    2,       4.75,       5.0,            -4.75,              5.0,       0.25,      5.0,          7.0,          -7.0 },
        {    3,        4.5,       5.0,             -4.5,              5.0,       0.5,       5.0,          7.0,          -7.0 },
        {    4,        4.0,       5.0,             -4.0,              5.0,       1.0,       5.0,          7.0,          -7.0 },
        {    5,        3.0,       5.0,             -3.0,              5.0,       2.0,       5.0,          7.0,          -7.0 },
        {    6,       -5.0,       5.0,              5.0,              5.0,       0.0,       5.0,          7.0,          -7.0 },
        {    7,      -4.75,       5.0,             4.75,              5.0,      -0.25,      5.0,          7.0,          -7.0 },
        {    8,       -4.5,       5.0,              4.5,              5.0,      -0.5,       5.0,          7.0,          -7.0 },
        {    9,       -4.0,       5.0,              4.0,              5.0,      -1.0,       5.0,          7.0,          -7.0 },
        {   10,       -3.0,       5.0,              3.0,              5.0,      -2.0,       5.0,          7.0,          -7.0 },
        {   11,        0.0,       5.0,             -5.0,              5.0,       0.0,       5.0,          7.0,          -7.0 },
        {   12,        0.0,       5.0,            -4.75,              5.0,       0.25,      5.0,          7.0,          -7.0 },
        {   13,        0.0,       5.0,             -4.5,              5.0,       0.5,       5.0,          7.0,          -7.0 },
        {   14,        0.0,       5.0,             -4.0,              5.0,       1.0,       5.0,          7.0,          -7.0 },
        {   15,        0.0,       5.0,             -3.0,              5.0,       2.0,       5.0,          7.0,          -7.0 },
        {   16,        0.0,       5.0,              5.0,              5.0,       0.0,       5.0,          7.0,          -7.0 },
        {   17,        0.0,       5.0,             4.75,              5.0,      -0.25,      5.0,          7.0,          -7.0 },
        {   18,        0.0,       5.0,              4.5,              5.0,      -0.5,       5.0,          7.0,          -7.0 },
        {   19,        0.0,       5.0,              4.0,              5.0,      -1.0,       5.0,          7.0,          -7.0 },
        {   20,        0.0,       5.0,              3.0,              5.0,      -2.0,       5.0,          7.0,          -7.0 },
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int verbose(0);
    int selectedTpIdx(0);
    int samples(0);
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    
    bool testPassed = true;
    int meterType(1);
    int calInterval(0);
    std::string limName;
    
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
    
    string railModeName[2] = {"Auto Rails","Expert Rails"};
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
    
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    PinML groupPins;
    utl_IPinML groupiPins;
    std::vector<int> groupFirstPinVector;
    
    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    g_dcv_meter->meter_reset();
    // Program DMM input resistance to 10 GOhms
    g_dcv_meter->SetInputResistance(10.0E+09);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI.SetMeasureSamples(viAPins, samples);
    
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for(cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        
        VI100_DcvUtil::getAPins(thisCageiPinML, viAPins, viAiPins);
    
        for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
            int slot = (*slotItr).GetBoardSlot();
            PinML perSlotPins;
            for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                int pinSlot = (*pinItr).GetBoardSlot();
                if (slot == pinSlot) {
                    perSlotPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                }
            }
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            utl_IPinML perSlotiPins(UTL_GetInternalPinML(perSlotPins));
            g_dcv_meter->ConnectDVMVoltage(slot);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  true);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3);
                    
            int swapCount(2);
            for(int i = 0; i < swapCount; ++i) {
                for(int railMode = 0; railMode < 2; ++railMode) {
                    for(utl_IPinMLIter chanItr = perSlotiPins.Begin(); !chanItr.End(); ++chanItr) {
                        int chan = (*chanItr).GetBoardChannel() + 1;
                        int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                        double realRes = calData.resistor.accessElement()[3].getD(segIdx);// 1k resistor
                        std::vector<int> pinVector;
                        std::vector<double> dmmVec;
                        std::vector<double> forceVec;
                        if(chan%2 == 1) {
                            int pinArray[2] = {0+(chan-1)*2,2+(chan-1)*2};
                            int size = sizeof(pinArray)/sizeof(pinArray[0]);
                            for(int idx = 0; idx <= size-1; idx++)
                                pinVector.push_back(pinArray[idx]);
                        }
                        PinGroupFilter filtGrpVi(perSlotiPins, pinVector);
                        
                        groupiPins = filtGrpVi.PinMLGroup();
                        if(groupiPins.GetNumPins() == 2) {
                            groupFirstPinVector.push_back(chan);
                            groupPins = UTL_GetPinMLFromPgid(groupiPins.GetPgid());
                            UTL::PinML pinMLChA;
                            UTL::PinML pinMLChB;
                            UTL::PinML pinMLGroupCh;
                    
                            utl_IPinML iPinsChA;
                            utl_IPinML iPinsChB;
                            utl_IPinML iPinsGroupCh;
                            
                            if(i == 0) {
                                pinMLChA = groupPins[0];
                                pinMLChB = groupPins[1];
                                if(verbose > 1) {
                                    std::cout << "pinMLChA: " << pinMLChA << std::endl;
                                    std::cout << "pinMLChB: " << pinMLChB << std::endl;
                                }
                                pinMLGroupCh +=  pinMLChA;
                                pinMLGroupCh +=  pinMLChB;
                            }
                            else {
                                pinMLChB = groupPins[0];
                                pinMLChA = groupPins[1];
                                if(verbose > 1) {
                                    std::cout << "pinMLChA: " << pinMLChA << std::endl;
                                    std::cout << "pinMLChB: " << pinMLChB << std::endl;
                                }
                                pinMLGroupCh +=  pinMLChA;
                                pinMLGroupCh +=  pinMLChB;
                            }
                            iPinsChA = UTL_GetInternalPinML(pinMLChA);
                            iPinsChB = UTL_GetInternalPinML(pinMLChB);
                            iPinsGroupCh = UTL_GetInternalPinML(pinMLGroupCh);
                            
                            int chan(0);
                            for(utl_IPinMLIter pinItr = iPinsChA.Begin(); !pinItr.End(); ++pinItr) {
                                slot = (*pinItr).GetBoardSlot();
                                chan = (*pinItr).GetBoardChannel() + 1;
                            }
                            VI100_DcvUtil::SafeMode(iPinsGroupCh);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChA, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChB, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsChB, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                            
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                            
                            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsGroupCh, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectVI100CalResistor(iPinsGroupCh, 1000.0, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectVI100CalResistor(iPinsGroupCh, 1000.0, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
                            
                            FloatM1D iMeasA(pinMLChA.GetNumPins());
                            FloatM1D vMeasA(pinMLChA.GetNumPins());
                            //FloatM1D iMeasB(pinMLChB.GetNumPins());
                            FloatM1D vMeasB(pinMLChB.GetNumPins());
                            double meterMeasure(0.0);
                            FloatM simM = 0.0;                                                                                                                                                       
                            VI.SetTimeout(samples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                            //ChA
                            VI.SetBandwidth(pinMLChA, VI100_DcvUtil::BW5k);
                            VI.SetMeasureIRange(pinMLChA, VI100_DcvUtil::r5mA);
                            VI.SetClampsI(pinMLChA, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                            
                            //ChB
                            VI.SetBandwidth(pinMLChB, VI100_DcvUtil::BW20k);
                            VI.SetClampsI(pinMLChB, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                            VI.ForceV(pinMLChB, 0.0, VI100_DcvUtil::r2p5V);
                            
                            for(auto tp : faultLFtoLSVoltageStructs) {
                                if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                                    continue;
                                if(railMode == 1)
                                    VI.SetRailsV(pinMLGroupCh, tp.posRailValue, tp.negRailValue);
                                else
                                    VI.EnableAutomaticRails(pinMLGroupCh);
                                
                                double vForceChA(0.0);
                                double vRangeChA(0.0);
                                vForceChA = tp.vForceChA;
                                vRangeChA = tp.vRangeChA;
                                double factor(1.02008);
                                VI.ForceV(pinMLChA, vForceChA, vRangeChA);
                                VI.ForceV(pinMLChB, tp.vForceChB * factor, tp.vRangeChB);
                                VI.SetMeasureVRange(pinMLChA, vRangeChA);
                                VI.SetMeasureVRange(pinMLChB, tp.vRangeChB);
                                VI.Gate(pinMLGroupCh, VI_GATE_ON);
                                VI.Wait(pinMLGroupCh);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(200000);//3ms delay
#endif
                                VI.MeasureVAverage(pinMLChA, vMeasA, simM);
                                VI.MeasureIAverage(pinMLChA, iMeasA, simM);
                                
                                VI.MeasureVAverage(pinMLChB, vMeasB, simM);
                                //VI.MeasureIAverage(pinMLChB, iMeasB, simM);
                                g_dcv_meter->make_meter_measurement(meterMeasure);
                                if(tp.idx == 15 || tp.idx == 20) {
                                    dmmVec.push_back(meterMeasure);
                                    forceVec.push_back(tp.vForceChB);
                                }
                                
                                double dummyVar(0.0);
                                double fvGainSpec(0.0);
                                double fvOffsetSpec(0.0);
                                double mvGainSpec(0.0);
                                double mvOffsetSpec(0.0);
                                double fiGainSpec(0.0);
                                double fiOffsetSpec(0.0);
                                double miGainSpec(0.0);
                                double miOffsetSpec(0.0);
                                double miCmrrSpec(0.0);
                                stringstream limitName;
                                limitName << "FvGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "FvOffsetSpec_" << vRangeChA << "V" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MvGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MvOffsetSpec_" << vRangeChA << "V" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "FIGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "FIOffsetSpec_5mA" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIGainSpec" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIOffsetSpec_5mA" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MI_Cmrr_5mA";
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrSpec, 0.0, 0.0, 0.0);
                                
                                int measureDlogId(railMode * 100000 + tp.idx * 100 + 10);
                                double expectedValue(vForceChA);
                                double loLim = expectedValue - (fabs(expectedValue) * fvGainSpec + fvOffsetSpec) - 0.001 * fabs(tp.vForceChB);
                                double hiLim = expectedValue + (fabs(expectedValue) * fvGainSpec + fvOffsetSpec) + 0.001 * fabs(tp.vForceChB);
                                std::stringstream measureDlogMsg;
                                measureDlogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.vForceChB << "V - FV" << " / " << railModeName[railMode] 
                                << " / FvRange:" << vRangeChA << "V / DMM MV" << std::endl;
                                if (VI100_DcvUtil::isSim())
                                    meterMeasure = expectedValue;
                                
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ measureDlogId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ meterMeasure,
                                    /* expected */ expectedValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_VOLT,
                                    /* comment  */ measureDlogMsg.str().c_str(),
                                    /* numDigits*/ DCV::DlogDefaultPrecision,
                                    /*          */ DCV::STDF_RATIO_LINEAR);
                                
                                expectedValue = vForceChA;
                                loLim = expectedValue - (fabs(expectedValue) * fvGainSpec + fvOffsetSpec) - 0.001 * fabs(tp.vForceChB) - (fabs(expectedValue) * mvGainSpec + mvOffsetSpec);
                                hiLim = expectedValue + (fabs(expectedValue) * fvGainSpec + fvOffsetSpec) + 0.001 * fabs(tp.vForceChB) + (fabs(expectedValue) * mvGainSpec + mvOffsetSpec);
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.vForceChB << "V - FV" << " / " << railModeName[railMode] 
                                << " / MvRange:" << vRangeChA << "V / ADC MV" << std::endl;
                                if (VI100_DcvUtil::isSim())
                                    vMeasA[SITE_1] = expectedValue;
                                    
                                measureDlogId += 10;
                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ iPinsChA,
                                    /* FloatS1D  */ vMeasA[SITE_1],
                                    /* expected  */ expectedValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                    /* units     */ DCV::DLOG_UNIT_VOLT,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                    
                                double fvOffsetSpecChB(0.0);
                                limitName.str("");
                                limitName << "FvOffsetSpec_" << tp.vRangeChB << "V" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpecChB, 0.0, 0.0, 0.0);
                                if (VI100_DcvUtil::isSim())
                                    realRes = 1000;
                                expectedValue = (vForceChA + tp.vForceChB) / realRes;
                                if(verbose) {
                                    std::cout << "expectedValue: " << expectedValue << std::endl;
                                    std::cout << "realRes: " << realRes << std::endl;
                                    std::cout << "vForceChA: " << vForceChA << std::endl;
                                    std::cout << "vForceChB: " << tp.vForceChB << std::endl;
                                    std::cout << "fvGainSpec: " << fvGainSpec << std::endl;
                                    std::cout << "fvOffsetSpec: " << fvOffsetSpec << std::endl;
                                    std::cout << "fvOffsetSpecChB: " << fvOffsetSpecChB << std::endl;
                                    std::cout << "miGainSpec: " << miGainSpec << std::endl;
                                    std::cout << "miOffsetSpec: " << miOffsetSpec << std::endl;
                                }

                                loLim = expectedValue
                                - (fabs(vForceChA) * fvGainSpec + fvOffsetSpec + fabs(tp.vForceChB) * 0.001 + fabs(tp.vForceChB) * fvGainSpec + fvOffsetSpec) / realRes
                                - (fabs(expectedValue) * miGainSpec + miOffsetSpec + miCmrrSpec * fabs(vForceChA + tp.vForceChB));
                                hiLim = expectedValue
                                + (fabs(vForceChA) * fvGainSpec + fvOffsetSpec + fabs(tp.vForceChB) * 0.001 + fabs(tp.vForceChB) * fvGainSpec + fvOffsetSpec) / realRes
                                + (fabs(expectedValue) * miGainSpec + miOffsetSpec + miCmrrSpec * fabs(vForceChA + tp.vForceChB));

                                measureDlogMsg.str("");
                                measureDlogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.vForceChB << "V - FV" << " / " << railModeName[railMode] 
                                << " / MiRange:5mA / ADC MI" << std::endl;
                                if (VI100_DcvUtil::isSim())
                                    iMeasA[SITE_1] = expectedValue;
                                    
                                measureDlogId += 10;
                                if (iMeasA[SITE_1][0] < loLim)
                                  std::cout << "Chan: " << pinMLChA << " Diff: " << fabs(iMeasA[SITE_1][0] - loLim) << " Lim: " << fabs(expectedValue -loLim) << " TestId: " << measureDlogId << std::endl;
                                else if (iMeasA[SITE_1][0] > hiLim)
                                  std::cout << "Chan: " << pinMLChA  << " Diff: " << fabs(iMeasA[SITE_1][0] - hiLim) << " Lim: " << fabs(expectedValue -hiLim) << " TestId: " << measureDlogId << std::endl;
                                
                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ iPinsChA,
                                    /* FloatS1D  */ iMeasA[SITE_1],
                                    /* expected  */ expectedValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                    /* units     */ DCV::DLOG_UNIT_AMP,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                    
                                double mvOffsetSpecChB(0.0);
                                limitName.str("");
                                limitName << "MvOffsetSpec_" << tp.vRangeChB << "V" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpecChB, 0.0, 0.0, 0.0);
                                expectedValue = tp.vForceChB * factor;
                                loLim = expectedValue - (fabs(expectedValue) * fvGainSpec + fvOffsetSpecChB) - (fabs(expectedValue) * mvGainSpec + mvOffsetSpecChB);
                                hiLim = expectedValue + (fabs(expectedValue) * fvGainSpec + fvOffsetSpecChB) + (fabs(expectedValue) * mvGainSpec + mvOffsetSpecChB);
                                if (tp.vForceChB == 0.0) {
                                    loLim = -(fvOffsetSpecChB + mvOffsetSpecChB);
                                    hiLim = fvOffsetSpecChB + mvOffsetSpecChB;
                                }
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP " << tp.idx << " / Voltage Overhead " << tp.vForceChB << "V - FV" << " / " << railModeName[railMode] 
                                << " / MvRange:" << tp.vRangeChB << "V / ADC MV" << std::endl;
                                if (VI100_DcvUtil::isSim())
                                    vMeasB[SITE_1] = expectedValue;
                                    
                                measureDlogId += 10;
                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ iPinsChB,
                                    /* FloatS1D  */ vMeasB[SITE_1],
                                    /* expected  */ expectedValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                    /* units     */ DCV::DLOG_UNIT_VOLT,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                
                                measureDlogId += 10;
                                expectedValue = 0;
                                loLim = -0.001;
                                hiLim = 0.001;
                                measureDlogMsg.str("");
                                measureDlogMsg << "FV CMRR = (DMM MV (TP15) - DMM MV (TP20)) / (CH2FV(TP15) - CH2FV(TP20))" << std::endl;
                                if(tp.idx == 20) {
                                    FloatS1D fvCmrr(1, 0);
                                    fvCmrr[0] = (dmmVec[0] - dmmVec[1]) / (forceVec[0] - forceVec[1]);
                                    testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ iPinsChA,
                                    /* FloatS1D  */ fvCmrr,
                                    /* expected  */ expectedValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_MICRO,
                                    /* units     */ DCV::DLOG_UNIT_VOLT,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                }
                                VI.ForceV(pinMLGroupCh, 0.0, VI100_DcvUtil::r2p5V);
                            }
                            VI.Gate(pinMLGroupCh, VI_GATE_OFF_LOZ);
                            
                            VI100_DcvUtil::SafeMode(iPinsGroupCh);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsGroupCh, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsGroupCh, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsGroupCh, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectVI100CalResistor(iPinsGroupCh, 1000.0, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                        }// group pins equal to 0
                    }// utl_IPinMLIter chanItr
                }// railMode
            }// swap
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF",  false);
            UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF",  false);
            g_dcv_meter->DisconnectDVM(slot);
        }// utl_IPinMLIter slotItr
    }// utl_IPinMLIter cageItr
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    g_dcv_meter->meter_reset();

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_VoltageBetweenLFtoLS::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
