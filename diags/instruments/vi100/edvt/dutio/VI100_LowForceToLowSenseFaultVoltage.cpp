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
// Module: VI100_LowForceToLowSenseFaultVoltage.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_LowForceToLowSenseFaultVoltage.h"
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
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include <string.h>
#include <ctime>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace std;
using namespace LTXC::PHX_VI100::SEG1::VIC;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_LowForceToLowSenseFaultVoltage::Execute(const utl_IPinML& iPins)
{
    struct faultLFtoLSVoltageStruct
    {
        int idx;
        double vForce;
        double chAExpetedValue;
        double chBExpetedValue;
        double chCExpetedValue;
        double posRailValue;
        double negRailValue;

        // Constructor
        faultLFtoLSVoltageStruct(
                int idx,
                double vForce,
                double chAExpetedValue,
                double chBExpetedValue,
                double chCExpetedValue,
                double posRailValue,
                double negRailValue) :
            idx(idx),
            vForce(vForce),
            chAExpetedValue(chAExpetedValue),
            chBExpetedValue(chBExpetedValue),
            chCExpetedValue(chCExpetedValue),
            posRailValue(posRailValue),
            negRailValue(negRailValue)
        {}
    };
    
    std::vector<faultLFtoLSVoltageStruct> faultLFtoLSVoltageStructs = {
        //  idx   vForce  chAExpetedValue   chBExpetedValue  chCExpetedValue  posRailValue  negRailValue
        //  ---   ------  ---------------   ---------------  ---------------  ------------  ------------
        {    1,     2.0,           2e-6,              0.0,             2.0,            5,            -5 },
        {    2,    -2.0,          -2e-6,              0.0,            -2.0,            5,            -5 },
        {    3,    20.0,         740e-6,              0.0,            20.0,           45,            -3 },
        {    4,   -20.0,        -740e-6,              0.0,           -20.0,            3,           -45 },
        {    5,     0.0,            0.0,              0.0,             0.0,            5,            -5 },
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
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
    double mvTolerance(0.0);
    double miTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);
    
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
    
    VI100_DcvUtil::GetOnePinPerSlot(iPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    PinML groupPins;
    utl_IPinML groupiPins;
    std::vector<int> groupFirstPinVector;
    
    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI.SetMeasureSamples(viAPins, samples);

    double mvOffsetSpec_1p25V(0.0);
    double mvGainSpec_1p25V(0.0);
    stringstream limitName;
    limitName << "MvOffsetSpec_1.25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec_1p25V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvGainSpec_1.25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec_1p25V, 0.0, 0.0, 0.0);

    double fvOffsetSpec_2p5V(0.0);
    double fvGainSpec_2p5V(0.0);
    double mvOffsetSpec_2p5V(0.0);
    double mvGainSpec_2p5V(0.0);
    limitName.str("");
    limitName << "FvOffsetSpec_2.5V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec_2p5V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "FvGainSpec_2.5V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec_2p5V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvOffsetSpec_2.5V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec_2p5V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvGainSpec_2.5V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec_2p5V, 0.0, 0.0, 0.0);

    double fvOffsetSpec_25V(0.0);
    double fvGainSpec_25V(0.0);
    double mvOffsetSpec_25V(0.0);
    double mvGainSpec_25V(0.0);
    //stringstream limitName;
    limitName.str("");
    limitName << "FvOffsetSpec_25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec_25V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "FvGainSpec_25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec_25V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvOffsetSpec_25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec_25V, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MvGainSpec_25V" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec_25V, 0.0, 0.0, 0.0);
    
    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    for(cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        int thcSlotNum(FIRST_THCTL_SLOT);
        if(thisCage == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        
        //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF", true);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", true);
        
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
            utl_IPinML perSlotiPins(UTL_GetInternalPinML(perSlotPins));
                    
            int swapCount(2);
            for(int i = 0; i < swapCount; ++i) {
                for(utl_IPinMLIter chanItr = perSlotiPins.Begin(); !chanItr.End(); ++chanItr) {
                    int chan = (*chanItr).GetBoardChannel() + 1;
                    std::vector<int> pinVector;
                    if(chan%2 == 1 && i == 0) {
                        if(chan == 15 || chan == 31)
                            continue;
                        int pinArray[3] = {0+(chan-1)*2,2+(chan-1)*2,4+(chan-1)*2};
                        int size = sizeof(pinArray)/sizeof(pinArray[0]);
                        for(int idx = 0; idx <= size-1; idx++)
                            pinVector.push_back(pinArray[idx]);
                    }
                    else if(chan%2 == 0 && chan != 1 && i == 1) {
                        if(chan == 16 || chan == 32)
                            continue;
                        int pinArray[3] = {0+(chan-1)*2,2+(chan-1)*2,4+(chan-1)*2};
                        int size = sizeof(pinArray)/sizeof(pinArray[0]);
                        for(int idx = 0; idx <= size-1; idx++)
                            pinVector.push_back(pinArray[idx]);
                    }
                    PinGroupFilter filtGrpVi(perSlotiPins, pinVector);
                    
                    groupiPins = filtGrpVi.PinMLGroup();
                    if(groupiPins.GetNumPins() == 3) {
                        int runAgain(0);
                        if(chan == 1 || chan == 14 || chan == 17 || chan == 30)
                            runAgain = 2;
                        else
                            runAgain = 1;
                        UTL::PinML pinMLChA;//ch1
                        UTL::PinML pinMLChB;//ch2
                        UTL::PinML pinMLChC;//ch3
                        UTL::PinML pinMLGroupCh;
                    
                        utl_IPinML iPinsChA;
                        utl_IPinML iPinsChB;
                        utl_IPinML iPinsChC;
                        utl_IPinML iPinsGroupCh;
                        for(int chanLoop = 0; chanLoop < runAgain; ++chanLoop) {
                            groupFirstPinVector.push_back(chan);
                            groupPins = UTL_GetPinMLFromPgid(groupiPins.GetPgid());
                            
                            if(i == 0) {
                                if(chanLoop == 0) {
                                    pinMLChA = groupPins[0];
                                    pinMLChB = groupPins[1];
                                    pinMLChC = groupPins[2];
                                }
                                else if(chanLoop == 1 && (chan == 1 || chan == 17)) {
                                    pinMLChA = groupPins[1];
                                    pinMLChB = groupPins[0];
                                    pinMLChC = groupPins[2];
                                }
                                if(verbose > 1) {
                                    std::cout << "pinMLChA: " << pinMLChA << std::endl;
                                    std::cout << "pinMLChB: " << pinMLChB << std::endl;
                                    std::cout << "pinMLChC: " << pinMLChC << std::endl;
                                }
                                pinMLGroupCh +=  pinMLChA;
                                pinMLGroupCh +=  pinMLChB;
                                pinMLGroupCh +=  pinMLChC;
                            }
                            else {
                                if(chanLoop == 0) {
                                    pinMLChC = groupPins[0];
                                    pinMLChB = groupPins[1];
                                    pinMLChA = groupPins[2];
                                }
                                else if(chanLoop == 1 && (chan == 14 || chan == 30)) {
                                    pinMLChC = groupPins[0];
                                    pinMLChB = groupPins[2];
                                    pinMLChA = groupPins[1];
                                }
                                if(verbose > 1) {
                                    std::cout << "pinMLChA: " << pinMLChA << std::endl;
                                    std::cout << "pinMLChB: " << pinMLChB << std::endl;
                                    std::cout << "pinMLChC: " << pinMLChC << std::endl;
                                }
                                pinMLGroupCh +=  pinMLChA;
                                pinMLGroupCh +=  pinMLChB;
                                pinMLGroupCh +=  pinMLChC;
                            }
                            iPinsChA = UTL_GetInternalPinML(pinMLChA);
                            iPinsChB = UTL_GetInternalPinML(pinMLChB);
                            iPinsChC = UTL_GetInternalPinML(pinMLChC);
                            iPinsGroupCh = UTL_GetInternalPinML(pinMLGroupCh);
                            VI100_DcvUtil::SafeMode(iPinsGroupCh);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChA, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChA, VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsChA, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                            
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsChB, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChB, VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                            
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChC, VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
    
                            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsGroupCh, VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                            VI100_DcvUtil::ConnectVI100CalResistor(iPinsGroupCh, 0.5, VI100_DcvUtil::DISCONNECT);
                            
                            
                            FloatM1D vMeasA(pinMLChA.GetNumPins());
                            FloatM1D vMeasB(pinMLChB.GetNumPins());
                            FloatM1D vMeasC(pinMLChC.GetNumPins());
                            FloatM simM = 0.0;
                            
                            VI.SetBandwidth(pinMLChA, VI100_DcvUtil::BW20k);
                            VI.SetClampsI(pinMLChA, VI100_DcvUtil::r50uA, -VI100_DcvUtil::r50uA);
                            VI.SetMeasureIRange(pinMLChA, VI100_DcvUtil::r50uA);
                            VI.SetMeasureVRange(pinMLChA, VI100_DcvUtil::r2p5V);
                            VI.ForceV(pinMLChA, 0.0, 2.5);
                            
                            VI.SetBandwidth(pinMLChB, VI100_DcvUtil::BW5k);
                            VI.SetClampsI(pinMLChB, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                            VI.SetMeasureVRange(pinMLChB, VI100_DcvUtil::r1p25V);
                            VI.ForceV(pinMLChB, 0.0);
                            
                            VI.SetBandwidth(pinMLChC, VI100_DcvUtil::BW160k);
                            VI.SetClampsI(pinMLChC, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                            VI.SetClampsV(pinMLChC, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                            VI.SetMeasureVRange(pinMLChC, VI100_DcvUtil::r2p5V);
                            VI.ForceI(pinMLChC, 0.0, VI100_DcvUtil::r500nA);
    
                            VI.Gate(pinMLGroupCh, VI_GATE_ON);
                            VI.Wait(pinMLGroupCh);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                            VI.MeasureVAverage(pinMLChB, vMeasB, simM);
                            VI.MeasureVAverage(pinMLChC, vMeasC, simM);
    
                            int measureDlogId(100);
                            double expectedValue(0);
                            double loLim = -(fvOffsetSpec_2p5V + mvOffsetSpec_2p5V);
                            double hiLim = fvOffsetSpec_2p5V + mvOffsetSpec_2p5V;
                            std::stringstream measureDlogMsg;
                            measureDlogMsg <<"TP: 1 FI = 0A ADC MV";
    
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ iPinsChC,
                                /* FloatS1D  */ vMeasC[SITE_1],
                                /* expected  */ expectedValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                            
                            double fiOffsetSpec(0.0);
                            double miOffsetSpec(0.0);
                            loLim = -(fvOffsetSpec_2p5V + mvOffsetSpec_1p25V);
                            hiLim = fvOffsetSpec_2p5V + mvOffsetSpec_1p25V;
                            measureDlogMsg.str("");
                            measureDlogMsg << "TP: 1 FV = 0V ADC MV";
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId+1,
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
                            
                            for(auto tp : faultLFtoLSVoltageStructs) {
                                VI.SetRailsV(pinMLGroupCh, tp.posRailValue, tp.negRailValue);
                                if(tp.idx >= 3) {
                                    VI.SetMeasureVRange(pinMLChC, VI100_DcvUtil::r25V);
                                    if(tp.idx == 3)
                                        VI.SetClampsV(pinMLChC, VI100_DcvUtil::r25V, -1.0);
                                    else if(tp.idx == 4)
                                        VI.SetClampsV(pinMLChC, 1.0, -VI100_DcvUtil::r25V);
                                    VI.SetMeasureIRange(pinMLChA, VI100_DcvUtil::r5mA);
                                    VI.SetClampsI(pinMLChA, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
                                }
                                
                                VI.ForceV(pinMLChA, tp.vForce);
                                VI.Wait(pinMLGroupCh);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                                VI.MeasureIAverage(pinMLChA, vMeasA, simM);
                                VI.MeasureVAverage(pinMLChB, vMeasB, simM);
                                VI.MeasureVAverage(pinMLChC, vMeasC, simM);
                                
                                measureDlogId = tp.idx * 10000 + 100;
                                expectedValue = tp.chCExpetedValue;
                                if(tp.idx == 1 || tp.idx == 2) {
                                    loLim = expectedValue - (fabs(expectedValue) * fvGainSpec_2p5V + fvOffsetSpec_2p5V) - (fabs(expectedValue) * mvGainSpec_2p5V + mvOffsetSpec_2p5V);
                                    hiLim = expectedValue + (fabs(expectedValue) * fvGainSpec_2p5V + fvOffsetSpec_2p5V) + (fabs(expectedValue) * mvGainSpec_2p5V + mvOffsetSpec_2p5V);
                                }
                                else if(tp.idx == 3 || tp.idx == 4) {
                                    loLim = expectedValue - (fabs(expectedValue) * fvGainSpec_25V + fvOffsetSpec_25V) - (fabs(expectedValue) * mvGainSpec_25V + mvOffsetSpec_25V);
                                    hiLim = expectedValue + (fabs(expectedValue) * fvGainSpec_25V + fvOffsetSpec_25V) + (fabs(expectedValue) * mvGainSpec_25V + mvOffsetSpec_25V);
                                }
                                else if(tp.idx == 5) {
                                    loLim = -(fvOffsetSpec_2p5V + mvOffsetSpec_2p5V);
                                    hiLim = fvOffsetSpec_2p5V + mvOffsetSpec_2p5V;
                                }
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP: " << tp.idx + 1 << " FI = 0A ADC MV";
                                if (VI100_DcvUtil::isSim())
                                    vMeasC[SITE_1] = expectedValue;

                                testPassed &= VI100_DcvUtil::DLog(
                                    /* testID    */ measureDlogId,
                                    /* utl_IPinML*/ iPinsChC,
                                    /* FloatS1D  */ vMeasC[SITE_1],
                                    /* expected  */ expectedValue,
                                    /* loLim     */ loLim,
                                    /* hiLim     */ hiLim,
                                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                    /* units     */ DCV::DLOG_UNIT_VOLT,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                
                                limitName.str("");
                                limitName << "FIOffsetSpec_5mA" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                                limitName.str("");
                                limitName << "MIOffsetSpec_5mA" << limName;
                                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                                expectedValue = tp.chBExpetedValue;
                                if(tp.idx == 1 || tp.idx == 2) {
                                    loLim = -(fvOffsetSpec_2p5V + mvOffsetSpec_1p25V + 0.001 * 2);
                                    hiLim = fvOffsetSpec_2p5V + mvOffsetSpec_1p25V + 0.001 * 2;
                                }
                                else if(tp.idx == 3 || tp.idx == 4) {
                                    loLim = -0.3;
                                    hiLim = 0.3;
                                }
                                else if(tp.idx == 5) {
                                    loLim = -(fvOffsetSpec_2p5V + mvOffsetSpec_1p25V);
                                    hiLim = fvOffsetSpec_2p5V + mvOffsetSpec_1p25V;
                                }
                                
                                measureDlogMsg.str("");
                                measureDlogMsg << "TP: " << tp.idx + 1 << " FV = 0V ADC MV";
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
                                    
                                expectedValue = tp.chAExpetedValue;
                                if(tp.idx >= 3)
                                    miTolerance = 0.075;
                                else
                                    miTolerance = 0.05;
                                loLim = expectedValue - fabs(expectedValue) * miTolerance;
                                hiLim = expectedValue + fabs(expectedValue) * miTolerance;

                                if (expectedValue == 0.0) {
                                    loLim = -(fiOffsetSpec + miOffsetSpec);
                                    hiLim = fiOffsetSpec + miOffsetSpec;
                                }

                                measureDlogMsg.str("");
                                measureDlogMsg << "TP: " << tp.idx + 1 << " FV = " << tp.vForce << "V ADC MI";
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
                                    /* units     */ DCV::DLOG_UNIT_AMP,
                                    /* comment   */ measureDlogMsg.str().c_str(),
                                    /* numDigits */ DCV::DlogDefaultPrecision,
                                    /*           */ DCV::STDF_RATIO_LINEAR
                                    );
                                //VI.ForceV(pinMLChA, 0.0, VI100_DcvUtil::r25V);
                                VI.ForceV(pinMLChA, 0.0);
                                VI.SetClampsV(pinMLChC, 2.5, -2.5);
                            }
                            VI.ForceV(pinMLGroupCh, 0.0, VI100_DcvUtil::r25V);
                            VI.Gate(pinMLGroupCh, VI_GATE_OFF_LOZ);
                            
                            VI100_DcvUtil::SafeMode(iPinsGroupCh);
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsGroupCh, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsGroupCh, VI100_DcvUtil::SW_CAL_ALL, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsGroupCh, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                            
                            VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                        } // chanLoop
                    }// group pins equal to 0
                }// utl_IPinMLIter chanItr
            }// swap
        }// utl_IPinMLIter slotItr
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF", false);
        UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF", false);
    }// utl_IPinMLIter cageItr
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_LowForceToLowSenseFaultVoltage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
