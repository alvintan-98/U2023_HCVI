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
// Module: VI100_ResistorMeasurements.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ResistorMeasurements.h"
#include "VI100_SCPI.h"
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
LTXC::DCVAPI::DiagStatus VI100_ResistorMeasurements::Execute(const utl_IPinML& iPins)
{
    struct iForceStruct
    {
        LOAD_TYPE rLoadType;
        double rLoadVal;
        double bandwidth;
        double vRange;
        double iRange;
        double vForce;
        double iForce;
        double iClamp;
        double vClamp;
        DcvMeter::Measure_Range dmmRange;

        // Constructor
        iForceStruct(
                LOAD_TYPE rLoadType,
                double rLoadVal,
                double bandwidth,
                double vRange,
                double iRange,
                double vForce,
                double iForce,
                double iClamp,
                double vClamp,
                DcvMeter::Measure_Range dmmRange) :
            rLoadType(rLoadType),
            rLoadVal(rLoadVal),
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            iForce(iForce),
            iClamp(iClamp),
            vClamp(vClamp),
            dmmRange(dmmRange)
        {}
    };

    bool   testPassed      {true};
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int    verbose         {0};
    // Default(0) to run all testpoint.
    int    selectedTpIdx   {0};
    int    measAvgSamples  {2048};

    double uiBandWidth  {0.0};
    double uiForceI     {0.0};
    double uiVRange     {0.0};
    double uiIRange     {0.0};
    double uiVClamp     {0.0};

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose",           verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx",      selectedTpIdx);
    DiagSupportLib::GetCharParameter("MeasAvgSamples",    measAvgSamples);
    DiagSupportLib::GetCharParameter("BandWidth",         uiBandWidth);
    DiagSupportLib::GetCharParameter("VRange",            uiVRange);
    DiagSupportLib::GetCharParameter("IRange",            uiIRange);
    DiagSupportLib::GetCharParameter("IForceVal",         uiForceI);
    DiagSupportLib::GetCharParameter("VClamp",            uiVClamp);

    std::vector<iForceStruct> tp = {
        // rLoadType  rLoadVal  bandwidth  vRange  iRange  vForce   iForce  iClamp  vClamp       dmmRange
        // ---------  --------  ---------  ------  ------  ------  -------  ------  ------  -------------------
        {        R1,        1,       5e3,   1.25,   5e-3,    0.1,    5e-3,    5e-3,   1.0,   DcvMeter::DCVM_100_MILLI_V},
        {       R10,       10,       5e3,   1.25,   5e-3,    0.1,    1e-3,    5e-3,   1.0,   DcvMeter::DCVM_100_MILLI_V},
        {      R100,      100,       5e3,   1.25,   5e-3,    0.1,    1e-3,    5e-3,   1.0,   DcvMeter::DCVM_1_V},
        {       R1K,      1e3,       5e3,   1.25, 500e-6,    0.1,  500e-6,  500e-6,   1.0,   DcvMeter::DCVM_1_V},
        {      R10K,     10e3,       5e3,   1.25,  50e-6,    0.1,   50e-6,   50e-6,   1.0,   DcvMeter::DCVM_1_V},
        {     R100K,    100e3,       5e3,   1.25,   5e-6,    0.1,    5e-6,    5e-6,   1.0,   DcvMeter::DCVM_1_V},
        {      R10M,     10e6,       5e3,   10.0,   5e-6,    0.1,    1e-6,    5e-6,  10.0,   DcvMeter::DCVM_10_V}
//        {       R10,       10,       5e3,    2.5,   5e-3,    0.0,  0.001,    5e-3,   0.5,    DcvMeter::DCVM_10_MILLI_I},
//        {       R10,       10,       5e3,    2.5,  50e-3,    0.0,   0.01,   50e-3,   0.5,    DcvMeter::DCVM_100_MILLI_I},
//        {       R10,       10,       5e3,    2.5, 500e-3,    0.0,    0.1,  500e-3,   2.0,    DcvMeter::DCVM_1_I},
//        {       R10,       10,       5e3,    2.5, 500e-3,    0.0,   0.15,  500e-3,   2.0,    DcvMeter::DCVM_1_I}
    };
    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    VI.EnableAutomaticRails(viAPins);
    
    VI.SetMeasureSamples(viAPins, measAvgSamples);

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 3e+6;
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
        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);

        const     int tpSize = tp.size();
        int pinIdx {0};
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            PinM       msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int        slot = (*pinItr).GetBoardSlot();
            int        chan = (*pinItr).GetBoardChannel() + 1;

            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            StringS sharkfinChRly("ChRly");
            sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
            sharkfinObj.SharkfinGroupSet(sharkfinChRly);
            // Add to the active group
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
            // One sharkfin load bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;
            sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);

            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            double resTolerance(0.0);
            double dummyVar(0.0);
            DiagSupportLib::GetTaskLimits("ResTolerance", dummyVar, dummyVar, resTolerance, 0.0, 0.0, 0.0);

            for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;

                sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_CLOSE);
                
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if(verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }

                // If the user setup value is not equal to 0, use the value.
                double bwRng  = (uiBandWidth == 0) ? tp[tpIndex].bandwidth : uiBandWidth;
                double forceI = (uiForceI == 0)    ? tp[tpIndex].iForce : uiForceI;
                double iRng   = (uiIRange == 0)    ? tp[tpIndex].iRange : uiIRange;
                double vRng   = (uiVRange == 0)    ? tp[tpIndex].vRange : uiVRange;
                double vClamp = (uiVClamp == 0)    ? tp[tpIndex].vClamp : uiVClamp;

                double maxClampV(vClamp);
                if(vClamp > 45)
                    vClamp = 45;
                double minClampV(-vClamp);
                FloatM1D iMeasAverageAdc(1);
                FloatM1D vMeasAverageAdc(1);
                FloatM   iMeasSim      (0.0);
                FloatM   vMeasSim      (0.0);
                double dmmMeasV(0.0);
                double resistor(0.0);
                
                g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, tp[tpIndex].dmmRange, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                VI.SetBandwidth(msrPin, bwRng);
                // Test Routine
                if(tpIndex < 7) {
                    VI.SetMeasureVRange(msrPin, vRng);
                    VI.SetClampsV(msrPin, maxClampV, minClampV);
                    VI.ForceI(msrPin, forceI, iRng);
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(dmmMeasV);
                    VI.MeasureVAverage(msrPin, vMeasAverageAdc, vMeasSim);
                    VI.MeasureIAverage(msrPin, iMeasAverageAdc, vMeasSim);
                    
                    if(verbose) {
                        std::cout << "vMeasAverageAdc: " << vMeasAverageAdc[SITE_1][0] << std::endl;
                        std::cout << "iMeasAverageAdc: " << iMeasAverageAdc[SITE_1][0] << std::endl;
                        std::cout << "dmmMeasV: " << dmmMeasV << std::endl;
                        resistor = vMeasAverageAdc[SITE_1][0] / iMeasAverageAdc[SITE_1][0];
                        std::cout << "ADC MV / ADC MI = " << resistor << std::endl;
                        resistor = dmmMeasV / iMeasAverageAdc[SITE_1][0];
                        std::cout << "DMM MV / ADC MI = " << resistor << std::endl;
                    }
                    
                    resistor = dmmMeasV / iMeasAverageAdc[SITE_1][0];

                    std::stringstream DlogMsg;
                    int measureDlogId(tpIndex*1000);
                    double expectedValue = tp[tpIndex].rLoadVal;
                    double loLim = expectedValue - expectedValue * resTolerance;
                    double hiLim = expectedValue + expectedValue * resTolerance;
                    
                    if(VI100_DcvUtil::isSim())
                        resistor = expectedValue;
                    DlogMsg.str("");
                    DlogMsg << "FI = " << std::setprecision(1) << Cosmos::AmperageValue(forceI) << " : " << expectedValue << " Ohm Resistor";
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId + 10,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ resistor,
                        /* expected */ expectedValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_OHM,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    VI.ForceI(msrPin, 0, iRng);
                    VI.SetClampsV(msrPin, 1, -1);
                    VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                }
                // Testing for 60-Ohm Path Resistance
                else {
                    //VI.ForceI(msrPin, 0.0, iRng);
                    VI.SetMeasureVRange(msrPin, vRng);
                    VI.SetMeasureIRange(msrPin, iRng);
                    VI.SetClampsV(msrPin, maxClampV, minClampV);
                    VI.ForceI(msrPin, forceI, iRng);
                    VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    g_dcv_meter->make_meter_measurement(dmmMeasV);
                    VI.MeasureVAverage(msrPin, vMeasAverageAdc, vMeasSim);
                    VI.MeasureIAverage(msrPin, iMeasAverageAdc, vMeasSim);
                    
                    resistor = vMeasAverageAdc[SITE_1][0] / iMeasAverageAdc[SITE_1][0];
                    
                    std::cout << "vMeasAverageAdc: " << vMeasAverageAdc[SITE_1][0] << std::endl;
                    std::cout << "iMeasAverageAdc: " << iMeasAverageAdc[SITE_1][0] << std::endl;
                    std::cout << "dmmMeasV: " << dmmMeasV << std::endl;

                    std::stringstream DlogMsg;
                    int measureDlogId(tpIndex*1000);
                    double expectedValue = tp[tpIndex].rLoadVal;
                    double loLim = expectedValue - expectedValue * resTolerance;
                    double hiLim = expectedValue + expectedValue * resTolerance;
                    
                    if(VI100_DcvUtil::isSim())
                        resistor = expectedValue;
                    DlogMsg.str("");
                    DlogMsg << "FI = " << std::setprecision(2) << Cosmos::AmperageValue(forceI) << " : " << expectedValue << " Ohm Resistor";
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId + 10,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ resistor,
                        /* expected */ expectedValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_OHM,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    VI.ForceI(msrPin, 0, iRng);
                    VI.SetClampsV(msrPin, 1, -1);
                    VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                }

                // Reset rLoad relay (Set as open)
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                // Remove the rload relay from the active group
                sharkfinObj.SharkfinLoad(tp[tpIndex].rLoadType, bankIdx, RLY_OPEN);
            } // testPoint loop

            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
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

void VI100_ResistorMeasurements::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
