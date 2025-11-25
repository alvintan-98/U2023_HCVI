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
// Module: VI100_HighForcePathResistance.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_HighForcePathResistance.h"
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
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "dev/PinGroupFilter.h"
using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_HighForcePathResistance::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int samples = 0;
    double selectRange = 0.0;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    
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

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.Wait(viAPins);
    
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly = 3000;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly = 0;
    }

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
        
        string relayName[2] = {"HF_A", "HF_B"};
        
        PinML groupPins;
        utl_IPinML groupiPins;
        std::vector<int> groupFirstPinVector;
        
        VI.SetMeasureSamples(viAPins, samples);
        VI100_DcvUtil::GetOnePinPerSlot(thisCageiPinML, viOnePerSlotPins, viOnePerSlotiPins, -1);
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
            for(int pinGroupIdx = 0; pinGroupIdx < 4; ++ pinGroupIdx) { // 4 groups
                UTL::PinML pinMLChA;
                UTL::PinML pinMLChB;
                UTL::PinML pinMLGroupCh;
                utl_IPinML iPinsChA;
                utl_IPinML iPinsChB;
                utl_IPinML iPinsGroupCh;
                
                std::vector<int> pinVector;
                int pinArray[8] = {
                    0+pinGroupIdx*4, 2+pinGroupIdx*4,
                    16+pinGroupIdx*4, 18+pinGroupIdx*4,
                    32+pinGroupIdx*4, 34+pinGroupIdx*4,
                    48+pinGroupIdx*4, 50+pinGroupIdx*4 };
                int size = sizeof(pinArray)/sizeof(pinArray[0]);
                for(int idx = 0; idx <= size-1; idx++)
                    pinVector.push_back(pinArray[idx]);
                PinGroupFilter filtGrpVi(perSlotiPins, pinVector);
                groupiPins = filtGrpVi.PinMLGroup();
                
                utl_IPinML oddIPinML;
                utl_IPinML evenIPinML;
                PinML oddPinML;
                PinML evenPinML;
                VI100_DcvUtil::GetPairPins(groupiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
                if(oddIPinML.GetNumPins() == 0 || evenIPinML.GetNumPins() == 0)
                    continue;
                if(verbose == 2) {
                    std::cout << "Odd Pins: " << oddPinML << std::endl;
                    std::cout << "Even Pins: " << evenPinML << std::endl;
                }
                sharkfinObj.SharkfinRelayClearAll();
                StringS sharkfinChRly("ChRly");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
//                int relayIdx = (pinIdx - 1) / 4;
                StringS shortRelayName = "K21,K23,K25,K7,K11,K17,K37,K39";//CH1_32_A_HF
                sharkfinObj.SharkfinRelay(sharkfinChRly, shortRelayName, RLY_CLOSE);
                shortRelayName = "U8,U12,U16,U20,K12,K18,K8,K15";//CH1_32_A_HS, CH1_32_B_LOAD
                sharkfinObj.SharkfinRelay(sharkfinChRly, shortRelayName, RLY_CLOSE);
                if (verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }
                shortRelayName = "K22,K24,K14,K26,K9,K20";//CH1_16_B_HF, CH1_16_B_LOAD
                sharkfinObj.SharkfinRelay(sharkfinChRly, shortRelayName, RLY_CLOSE);
                shortRelayName = "K13,K19,K10,K38,K40,K16";//CH17_32_B_HF, CH17_32_B_LOAD
                sharkfinObj.SharkfinRelay(sharkfinChRly, shortRelayName, RLY_CLOSE);
                shortRelayName = "K10_1,K10_2,K10_3,K10_4";//Short to GND
                sharkfinObj.SharkfinRelay(sharkfinChRly, shortRelayName, RLY_CLOSE);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }
                for(int setUp = 0; setUp < 2; ++setUp) {
                    if(setUp == 0) {
                        pinMLChA = oddPinML;
                        pinMLChB = evenPinML;
                    }
                    else {
                        pinMLChA = evenPinML;
                        pinMLChB = oddPinML;;
                    }
                    iPinsChA = UTL_GetInternalPinML(pinMLChA);
                    iPinsChB = UTL_GetInternalPinML(pinMLChB);
                    if(verbose == 2) {
                        std::cout << "pinMLChA:" << pinMLChA << std::endl;
                        std::cout << "pinMLChB:" << pinMLChB << std::endl;
                    }
                    pinMLGroupCh += pinMLChA;
                    pinMLGroupCh += pinMLChB;
                    iPinsGroupCh = UTL_GetInternalPinML(pinMLGroupCh);
                    
                    VI100_DcvUtil::SafeMode(iPinsGroupCh);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChB, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    
                    for(int changeRelay = 0; changeRelay < 2; ++changeRelay) {
                        if(changeRelay == 1) {
                            VI100_DcvUtil::SafeMode(iPinsGroupCh);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                            VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::B_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                        }
                        FloatM1D iMeasA(pinMLChA.GetNumPins());
                        FloatM1D dvmMeasAB(pinMLChA.GetNumPins());
                        FloatM simM = 0.0;
                        
                        VI.SetAccuracy(pinMLChA, VI_ACCURACY_LOW);
                        VI.SetAccuracy(pinMLChB, VI_ACCURACY_LOW);                                                                                                                                                       
                        VI.SetTimeout(samples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                        VI.SetMeasureVRange(pinMLChA, pinMLChB, VI100_DcvUtil::r3V);
                        
                        VI.SetBandwidth(pinMLChA, VI100_DcvUtil::BW5k);
                        VI.SetMeasureVRange(pinMLChA, VI100_DcvUtil::r2p5V);
                        VI.SetClampsV(pinMLChA, 1.0, -0.7);
                        VI.ForceI(pinMLChA, 0.5, VI100_DcvUtil::r500mA);
                        
                        VI.SetBandwidth(pinMLChB, VI100_DcvUtil::BW5k);
                        VI.SetMeasureVRange(pinMLChB, VI100_DcvUtil::r2p5V);
                        VI.SetClampsV(pinMLChB, 1.0, -1.0);
                        VI.ForceI(pinMLChB, 0.0, VI100_DcvUtil::r5uA);
                        
                        VI.Gate(pinMLGroupCh, VI_GATE_ON);
                        VI.Wait(pinMLGroupCh);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(50000);//3ms delay
#endif
                        VI.ClearMeasurements(pinMLGroupCh);
                        //VI.MeasureVdiffAverage(pinMLChA, pinMLChB, dvmMeasAB, simM);
                        VI.MeasureIAverage(pinMLChA, iMeasA, simM);
                        VI.MeasureVdiffAverage(pinMLChA, pinMLChB, dvmMeasAB, simM);
                        
                        double dummyVar(0.0);
                        double fiGainSpec(0.0);
                        double fiOffsetSpec(0.0);
                        double miGainSpec(0.0);
                        double miOffsetSpec(0.0);
                        stringstream limitName;
                        limitName << "FIGainSpec" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "FIOffsetSpec_500mA" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "MIGainSpec" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "MIOffsetSpec_500mA" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                        
                        int measureDlogId(0);
                        double expectedValue(0);
                        double loLim(0);
                        double hiLim(0);
                        std::stringstream measureDlogMsg;
                            
                        int chAIdx(0);
                        for(utl_IPinMLIter chAPinItr = iPinsChA.Begin(); !chAPinItr.End(); ++chAPinItr, ++chAIdx) {
                            int chan = (*chAPinItr).GetBoardChannel() + 1;
                            measureDlogId = 10000 * changeRelay + chAIdx;

                            expectedValue = 0.5;
                            loLim = expectedValue - (fabs(expectedValue) * fiGainSpec + fiOffsetSpec) - (fabs(expectedValue) * miGainSpec + miOffsetSpec);
                            hiLim = expectedValue + (fabs(expectedValue) * fiGainSpec + fiOffsetSpec) + (fabs(expectedValue) * miGainSpec + miOffsetSpec);

                            measureDlogMsg.str("");
                            measureDlogMsg << "ChA ADC MI / Range: 500mA / " << relayName[changeRelay] << " / FI = 500mA";
                            if (VI100_DcvUtil::isSim())
                              iMeasA[SITE_1] = expectedValue;

                            //measureDlogId += 100;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ iMeasA[SITE_1][chAIdx],
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            limitName.str("");
                            limitName << relayName[changeRelay] << "_MvdLimits_" << (chAIdx+1);
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectedValue, loLim, hiLim, 0.0, 0.0, 0.0);
                            measureDlogMsg.str("");
                            measureDlogMsg << "ChA to ChB ADC MVD / Range: 3V / " << relayName[changeRelay] << " / FI = 500mA";
                            measureDlogId += 100;
                            if (VI100_DcvUtil::isSim())
                              dvmMeasAB[SITE_1] = expectedValue;

                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ dvmMeasAB[SITE_1][chAIdx],
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            double resistance = dvmMeasAB[SITE_1][chAIdx] / iMeasA[SITE_1][chAIdx];
                            limitName.str("");
                            limitName << relayName[changeRelay] << "_ResLimits_" << (chAIdx+1);
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectedValue, loLim, hiLim, 0.0, 0.0, 0.0);
                            measureDlogMsg.str("");
                            measureDlogMsg << "Resistance (MVD/500mA) / " << relayName[changeRelay] << " / FI = 500mA";
                            measureDlogId += 100;
                            if (VI100_DcvUtil::isSim())
                                dvmMeasAB[SITE_1] = expectedValue;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ resistance,
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_OHM,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                        }
                        
                        //VI.SetClampsV(pinMLChA, 0.0, 0.0);//change voltage clamp value to 0
                        VI.ForceI(pinMLChA, -0.5, VI100_DcvUtil::r500mA);
                        VI.Wait(pinMLGroupCh);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(50000);//3ms delay
#endif
                        VI.ClearMeasurements(pinMLGroupCh);
                        //VI.MeasureVdiffAverage(pinMLChA, pinMLChB, dvmMeasAB, simM);
                        VI.MeasureIAverage(pinMLChA, iMeasA, simM);
                        VI.MeasureVdiffAverage(pinMLChA, pinMLChB, dvmMeasAB, simM);
                        
                        chAIdx = 0;
                        for(utl_IPinMLIter chAPinItr = iPinsChA.Begin(); !chAPinItr.End(); ++chAPinItr, ++chAIdx) {
                            int chan = (*chAPinItr).GetBoardChannel() + 1;
                            measureDlogId = 10000 * changeRelay + chAIdx + 2000;                        
                            expectedValue = -0.5;
                            loLim = expectedValue - (fabs(expectedValue) * fiGainSpec + fiOffsetSpec) - (fabs(expectedValue) * miGainSpec + miOffsetSpec);
                            hiLim = expectedValue + (fabs(expectedValue) * fiGainSpec + fiOffsetSpec) + (fabs(expectedValue) * miGainSpec + miOffsetSpec);

                            measureDlogMsg.str("");
                            measureDlogMsg << "ChA ADC MI / Range: 500mA / " << relayName[changeRelay] << " / FI = -500mA";
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ iMeasA[SITE_1][chAIdx],
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_AMP,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            limitName.str("");
                            limitName << relayName[changeRelay] << "_Neg_MvdLimits_" << (chAIdx+1);
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectedValue, loLim, hiLim, 0.0, 0.0, 0.0);
                            measureDlogMsg.str("");
                            measureDlogMsg << "ChA to ChB ADC MVD / Range: 3V / " << relayName[changeRelay] << " / FI = -500mA";
                            measureDlogId += 100;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ dvmMeasAB[SITE_1][chAIdx],
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_VOLT,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                            
                            double resistance = dvmMeasAB[SITE_1][chAIdx] / iMeasA[SITE_1][chAIdx];
                            limitName.str("");
                            limitName << relayName[changeRelay] << "_Neg_ResLimits_" << (chAIdx+1);
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectedValue, loLim, hiLim, 0.0, 0.0, 0.0);
                            measureDlogMsg.str("");
                            measureDlogMsg << "Resistance (MVD/500mA) / " << relayName[changeRelay] << " / FI = -500mA";
                            measureDlogId += 100;
                            if (VI100_DcvUtil::isSim())
                                dvmMeasAB[SITE_1] = expectedValue;
                            
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ resistance,
                                /* expected */ expectedValue,
                                /* loLim    */ loLim,
                                /* hiLim    */ hiLim,
                                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                /* units    */ DCV::DLOG_UNIT_OHM,
                                /* comment  */ measureDlogMsg.str().c_str(),
                                /* numDigits*/ DCV::DlogDefaultPrecision,
                                /*          */ DCV::STDF_RATIO_LINEAR);
                        }
                        VI.ForceI(pinMLGroupCh, 0.0, VI100_DcvUtil::r5mA);
                        VI.Gate(pinMLGroupCh, VI_GATE_OFF_HIZ);
                    }
                    VI100_DcvUtil::SafeMode(iPinsGroupCh);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsGroupCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChA, VI100_DcvUtil::A_HF | VI100_DcvUtil:: B_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChB, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                    sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }
            }
        }
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr

    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_HighForcePathResistance::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
