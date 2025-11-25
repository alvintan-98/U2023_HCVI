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
// Module: VI100_ForceCurrentAccuracy.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceCurrentAccuracy.h"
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
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include <string.h>
#include <ctime>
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
LTXC::DCVAPI::DiagStatus VI100_ForceCurrentAccuracy::Execute(const utl_IPinML& iPins)
{
    struct accuracyStruct
    {
        int idx;
        double vRange;
        double iRange;
        double vForce;
        double iForce;
        double rLoad;
        DcvMeter::Measure_Range dmmIRange;

        // Constructor
        accuracyStruct(
                int idx,
                double vRange,
                double iRange,
                double vForce,
                double iForce,
                double rLoad,
                DcvMeter::Measure_Range dmmIRange) :
            idx(idx),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            iForce(iForce),
            rLoad(rLoad),
            dmmIRange(dmmIRange)
        {}
    };
    
    std::vector<accuracyStruct> accuracyStructs = {
        //  idx   vRange  iRange   vForce  iForce    rLoad          dmmIRange
        //  ---   ------  -------  ------  -------   -----  ---------------------------
        {    1,     2.5,  500e-3,   0.25,  500e-3,  250e-6,         DcvMeter::DCVM_1_I },
        {    2,     2.5,   50e-3,    2.5,   50e-3,  250e-6, DcvMeter::DCVM_100_MILLI_I },
        {    3,     2.5,    5e-3,   0.25,    5e-3,  250e-6,  DcvMeter::DCVM_10_MILLI_I },
        {    4,     2.5,  500e-6,    2.5,  500e-6,  250e-6,   DcvMeter::DCVM_1_MILLI_I },
        {    5,     2.5,   50e-6,   0.25,   50e-6,  250e-6, DcvMeter::DCVM_100_MICRO_I },
        {    6,     2.5,    5e-6,    2.5,    5e-6,  250e-6,  DcvMeter::DCVM_10_MICRO_I },
        {    7,     2.5,  500e-9,   0.25,  500e-9,  250e-6,   DcvMeter::DCVM_1_MICRO_I },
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
    
    bool testPassed      {true};
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int verbose         {0};
    // Default(0) to run all testpoint.
    int selectedTpIdx(0);
    int samples(2048);
    int testPointNum(0);
    bool useStartMeasure(false);
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("TestPointNum", testPointNum);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);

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
            //int        slot = (*pinItr).GetBoardSlot();
            int        chan = (*pinItr).GetBoardChannel() + 1;
            
            // Sharkfin: Close HS, HF, and 1-ohm load relay for channel 1
            sharkfinObj.SharkfinRelayClearAll();
            StringS sharkfinChRly("ChRly");
            sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
            sharkfinObj.SharkfinGroupSet(sharkfinChRly);
            // Add to the active group
            //sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
            int relayIdx = (chan - 1) / 4;
            sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[relayIdx], RLY_CLOSE);
            // One sharkfin load bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;
            sharkfinObj.SharkfinDMM(DMM_MI, bankIdx, RLY_CLOSE);
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            if (verbose) {
              sharkfinObj.SharkfinRelayRead(sharkfinChRly);
              Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            for(auto tp : accuracyStructs) {
              // TODO: Due to the unintended swizzle on the Sharkfin, this path is
              // currently going through a photomos switch that is rated at max
              // 50mA current. Limit the current to 5mA range and below until the
              // Sharkfin layout is resolved.
                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                    continue;

                FloatM1D iMeasAverageAdc(1);
                FloatM   iMeasSim      (0.0);
                double iForce(0.0);
                
                double dummyVar(0.0);
                double fiOffsetSpec(0.0);
                double fiGainSpec(0.0);
                double miOffsetSpec(0.0);
                double miGainSpec(0.0);
                stringstream limitName;
                limitName << "FIGainSpec" << "_24hr_3458";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange)<< "_24hr_3458";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MIGainSpec" << "_24hr_3458";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << "_24hr_3458";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                
                for(int testPoint = 0; testPoint < testPointNum; ++testPoint) {

                    iForce = -tp.iForce + (testPoint * (tp.iForce * 2) / (testPointNum - 1));
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, tp.dmmIRange, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    VI.SetBandwidth(msrPin, VI100_DcvUtil::BW5k);
                    VI.SetMeasureVRange(msrPin, VI100_DcvUtil::r5V);
                    VI.SetClampsV(msrPin, 1.25, -1.25);
                    if(iForce > 0)
                        VI.SetClampsV(msrPin, 2.9, 0);
                    else if(iForce < 0)
                        VI.SetClampsV(msrPin, 0, -2.9);
                    VI.ForceI(msrPin, iForce, tp.iRange);
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    double expectVal = iForce;
                    double meterMeasureI(0.0);
                    FloatM1D measureI(msriPin.GetNumPins(), 0.0);
                    FloatM1D actualValue(msriPin.GetNumPins(), 0.0);
                    FloatM1D fiError(msriPin.GetNumPins(), 0.0);
                    FloatM1D miError(msriPin.GetNumPins(), 0.0);
                    
                    if (useStartMeasure){            
                        VI.ClearMeasurements(msrPin);
                        VI.StartMeasure(msrPin, VI_MEASURE_I, VI_MEASURE_AVERAGE, tp.iRange, samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureIAverage(msrPin, measureI, expectVal);

                    g_dcv_meter->make_meter_measurement(meterMeasureI);

                    if (useStartMeasure)            
                        VI.ReadMeasureAverage(msrPin, measureI, expectVal);
                    
                    actualValue = meterMeasureI;
                    fiError = iForce - meterMeasureI;
                    miError = measureI - meterMeasureI;
                    
                    double tpFIRangeExpect(iForce);
                    double tpFIRangeLoLim = iForce - ((fabs(iForce) * fiGainSpec + fiOffsetSpec));
                    double tpFIRangeHiLim = iForce + ((fabs(iForce) * fiGainSpec + fiOffsetSpec));
                    
                    double tpMIRangeExpect(iForce);
                    double tpMIRangeLoLim = iForce - (fabs(iForce) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                    double tpMIRangeHiLim = iForce + (fabs(iForce) * (miGainSpec+fiGainSpec) + (miOffsetSpec+fiOffsetSpec));
                                
                    double tpMIRangeAdjExpect(iForce);
                    double tpMIRangeAdjLoLim = iForce - ((fabs(iForce) * miGainSpec + miOffsetSpec));
                    double tpMIRangeAdjHiLim = iForce + ((fabs(iForce) * miGainSpec + miOffsetSpec));

                    stringstream dLogMsg;
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / DMM MI" << std::endl;

                    int measureDlogId = tp.idx * 10000 + testPoint * 100;
                    
                    if (VI100_DcvUtil::isSim()) {
                        actualValue = tpFIRangeExpect;
                        measureI = tpMIRangeExpect;
                    }
                    
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ msriPin,
                        /* FloatS1D  */ actualValue[SITE_1],
                        /* expected  */ tpFIRangeExpect,
                        /* loLim     */ tpFIRangeLoLim,
                        /* hiLim     */ tpFIRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                        
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / ADC MI (ADC + FI Error)" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ msriPin,
                        /* FloatS1D  */ measureI[SITE_1],
                        /* expected  */ tpMIRangeExpect,
                        /* loLim     */ tpMIRangeLoLim,
                        /* hiLim     */ tpMIRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    FloatM1D tpMIRangeAdj(msriPin.GetNumPins(), 0.0);
                    tpMIRangeAdj = measureI + fiError;  
                    if (VI100_DcvUtil::isSim())
                        tpMIRangeAdj = tpMIRangeAdjExpect;
                    dLogMsg.str("");
                    dLogMsg << "IRange: " << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange) << " / ForceI:" 
                    << std::setprecision(2) << Cosmos::AmperageValue(iForce) << " / ADC MI Error Adjusted (ADC Only Error)" << std::endl;
                    measureDlogId += 10;
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ msriPin,
                        /* FloatS1D  */ tpMIRangeAdj[SITE_1],
                        /* expected  */ tpMIRangeAdjExpect,
                        /* loLim     */ tpMIRangeAdjLoLim,
                        /* hiLim     */ tpMIRangeAdjHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    VI.ForceI(msrPin, 0, tp.iRange);
                    VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                }
            } // testPoint loop

            VI100_DcvUtil::SafeMode(viAPins);
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);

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

void VI100_ForceCurrentAccuracy::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
