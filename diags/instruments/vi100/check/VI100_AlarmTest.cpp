
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_AlarmTest.cpp
//
// Purpose: This test checks that the alarms bit set by the FPGA are set
//          when the hardware conditions trigger them.
//
// History:
//          07/23/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_AlarmTest.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "UDSDiagSupport.h"                         // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "DCVBase.h"
#include <math.h>
#include "config/phx_vi100/VI100Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // VI100 register defs
#include "cosmlib/numeric/EngValue.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsV;


bool VI100_AlarmTest::AlarmTestOnMV(const utl_IPinML& iPins)
{
    struct setupInfo {
        /*TestIndex*/       const char* testIdx;
        /*FovceV value*/    double      fiVal;
        /*FovceV Range*/    double      fvRange;
        /*Measure V Range*/ double      mvRange;
        /*Expected Value*/  double      expectedValue;
        /*Alarm Status*/    int         alarmStatus;
    };

    vector<setupInfo> mvSetup = {
        //       Idx       fiVal          fvRange            mvRange
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r10V, VI100_DcvUtil::r5V,  0, 0 },//VI_ALARM_NONE
        {      "Overflow", 0.001, VI100_DcvUtil::r10V, VI100_DcvUtil::r5V,  5, 1 },//VI_ALARM_MEASURE_OVERFLOW
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r10V, VI100_DcvUtil::r5V,  0, 0 },//VI_ALARM_NONE
        {     "Underflow",-0.001, VI100_DcvUtil::r10V, VI100_DcvUtil::r5V, -5, 1 },//VI_ALARM_MEASURE_UNDERFLOW
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r10V, VI100_DcvUtil::r5V,  0, 0 } //VI_ALARM_NONE
    };

    int verbose = 0;
    int samples = 2048;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);

    std::stringstream dLogMsg;
    FloatM1D measV(viAPins.GetNumPins(), 0.0);
    double   vmeasSim(0.0);
    double   expOvfUnf(0.0);
    bool     testPassed(true);
    int      testId(0);
    UnsignedM1D alarmMask, alarmUnmask;

    for(const auto &tp : mvSetup) {
        VI.ClearMeasurements(viAPins);
        ++testId;
        expOvfUnf = tp.alarmStatus;

        VI.SetClampsV(viAPins, 5, -5);
        VI.ForceV(viAPins, 0.0, tp.fvRange);
        VI.SetMeasureVRange(viAPins, tp.mvRange);
        VI.ForceI(viAPins, tp.fiVal);
        VI.Gate(viAPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
        VI.MeasureVAverage(viAPins, measV, vmeasSim);
        if (verbose == 1) {
            double posClamp = ClampsV::GetAdjustedClampVmax(5); 
            double negClamp = ClampsV::GetAdjustedClampVmin(-5);
            double loLim(0.0);
            double hiLim(0.0);
            double expectedValue(0.0);
            if(tp.fiVal > 0) {
                loLim = posClamp - 0.5;
                hiLim = posClamp + 0.5;
                expectedValue = posClamp;
            }
            else if(tp.fiVal == 0) {
                loLim = -0.5;
                hiLim = 0.5;
                expectedValue = 0;
            }
            else {
                loLim = negClamp - 0.5;
                hiLim = negClamp + 0.5;
                expectedValue = negClamp;
            }
                
            dLogMsg.str("");
            dLogMsg << tp.testIdx << " Force: " << std::setprecision(1) << Cosmos::AmperageValue(tp.fiVal) << " Measure Range: " << tp.mvRange << "V" << std::endl;

            if (VI100_DcvUtil::isSim())
                measV[SITE_1] = expectedValue;
            VI100_DcvUtil::DLog(
                /* testID    */ testId * 100 + 50,
                /* utl_IPinML*/ viAiPins,
                /* FloatS1D  */ measV[SITE_1],
                /* expected  */ expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dLogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
        }

        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            //SPR 191562
            //The temperature in CalData will be read when using VI.ReadAlarms().
            //The CalData isn't used in the DCV checker. It needs to add VI.ManageAlarms() to mask temperature bit.
            alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
            alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), UTL_VOID);
            VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
            VI.ReadAlarms(viAPins);//clear alarm status
            IntM1D bitOvfUnf = VI.ReadAlarms(msrPins, VI_ALARM_NONE);

            if(verbose)
                std::cout << "alarm status: " << std::hex << bitOvfUnf << std::endl;

            if(tp.fiVal > 0)
                bitOvfUnf = bitOvfUnf & tp.alarmStatus;
            else
                bitOvfUnf = bitOvfUnf & (tp.alarmStatus << 1);

            int alarmResult = (bitOvfUnf > 0)? 1 : 0;

            if (VI100_DcvUtil::isSim())
                alarmResult = expOvfUnf;

            dLogMsg.str("");
            dLogMsg << tp.testIdx << " Force: " << std::setprecision(1) << Cosmos::AmperageValue(tp.fiVal) << " Measure Range: " << tp.mvRange << "V" << std::endl;
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId * 100,
                /* slot     */ slot,
                /* chan     */ chan,
                /* value    */ alarmResult,
                /* expected */ expOvfUnf, // bitOvfUnf value = 1 or 0
                /* loLim    */ expOvfUnf,
                /* hiLim    */ expOvfUnf,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ dLogMsg.str().c_str());
        }
        // Initialize
        VI.ForceI(viAPins, 0.0);
        VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        Cosmos::MicroSecDelay::wait(3000); // 3ms delay
        VI.ReadAlarms(viAPins);//clear alarm status
        //SPR 191562 Unmask the temperature bit to the VI.ReadAlarms().
        alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_NONE);
        alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
        VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
    } // For loop test point

    return testPassed;
}

bool VI100_AlarmTest::AlarmTestOnMI(const utl_IPinML& iPins)
{
    struct setupInfo {
        /*TestIndex*/       const char* testIdx;
        /*FovceV value*/    double      fvVal;
        /*FovceV Range*/    double      fvRange;
        /*Measure V Range*/ double      miRange;
        /*Expected Value*/  double      expectedValue;
        /*Alarm Status*/    int         alarmStatus;
    };

    vector<setupInfo> miSetup = {
        //       Idx    fvVal             fvRange            miRange
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r2p5V, VI100_DcvUtil::r5mA,    0.0, 0 },//VI_ALARM_NONE
        {      "Overflow",   1.0, VI100_DcvUtil::r2p5V, VI100_DcvUtil::r5mA,  0.005, 1 },//VI_ALARM_MEASURE_OVERFLOW
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r2p5V, VI100_DcvUtil::r5mA,    0.0, 0 },//VI_ALARM_NONE
        {     "Underflow",  -1.0, VI100_DcvUtil::r2p5V, VI100_DcvUtil::r5mA, -0.005, 1 },//VI_ALARM_MEASURE_UNDERFLOW
        {  "Clear Alarms",   0.0, VI100_DcvUtil::r2p5V, VI100_DcvUtil::r5mA,    0.0, 0 } //VI_ALARM_NONE
    };

    int verbose = 0;
    int samples = 2048;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);

    std::stringstream dLogMsg;
    FloatM1D measI(viAPins.GetNumPins(), 0.0);
    double   vmeasSim(0.0);
    double   expOvfUnf(0.0);
    bool     testPassed(true);
    int      testId(0);
    UnsignedM1D alarmMask, alarmUnmask;

    for(const auto &tp : miSetup) {
        VI.ClearMeasurements(viAPins);
        ++testId;
        expOvfUnf = tp.alarmStatus;

        VI.SetClampsV(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
        VI.SetMeasureVRange(viAPins, tp.miRange);

        for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
            PinML msrPins;
            utl_IPinML msriPins;
            VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, msrPins, msriPins, pin);
            if(msrPins.GetNumPins() == 0)
                continue;
            VI100_DcvUtil::SafeMode(msrPins);
            VI100_DcvUtil::ConnectVI100CalResistor(msriPins, VI100_DcvUtil::r100ohm, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

            VI.ForceV(msrPins, tp.fvVal, tp.fvRange);
            VI.Gate(msrPins, VI_GATE_ON);

#ifdef DEBUG_DELAY
        Cosmos::MicroSecDelay::wait(3000); // 3ms delay
#endif
            VI.MeasureIAverage(msrPins, measI, vmeasSim);
            if (verbose == 1) {
                double loLim = tp.expectedValue - fabs(tp.expectedValue) * 0.01;
                double hiLim = tp.expectedValue + fabs(tp.expectedValue) * 0.01;
                if(tp.expectedValue == 0) {
                    loLim = tp.expectedValue - 0.005;
                    hiLim = tp.expectedValue + 0.005;
                }
                dLogMsg.str("");
                dLogMsg << tp.testIdx << " Force: " << tp.fvVal << "V Measure Range: " << std::setprecision(1) << Cosmos::AmperageValue(tp.miRange) << std::endl;
    
                if (VI100_DcvUtil::isSim())
                    measI[SITE_1] = tp.expectedValue;
                VI100_DcvUtil::DLog(
                    /* testID    */ testId * 100 + 50,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measI[SITE_1],
                    /* expected  */ tp.expectedValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ dLogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
            }

            for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                PinML msrPins = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                //SPR 191562
                //The temperature in CalData will be read when using VI.ReadAlarms().
                //The CalData isn't used in the DCV checker. It needs to add VI.ManageAlarms() to mask temperature bit.
                alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
                alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), UTL_VOID);
                VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
                IntM1D bitOvfUnf = VI.ReadAlarms(msrPins, VI_ALARM_NONE);
    
                if(verbose)
                    std::cout << "alarm status: " << std::hex << bitOvfUnf << std::endl;
    
                if(tp.fvVal > 0)
                    bitOvfUnf = bitOvfUnf & tp.alarmStatus;
                else
                    bitOvfUnf = bitOvfUnf & (tp.alarmStatus << 1);
    
                int alarmResult = (bitOvfUnf > 0)? 1 : 0;
    
                if (VI100_DcvUtil::isSim())
                    alarmResult = expOvfUnf;
    
                dLogMsg.str("");
                dLogMsg << tp.testIdx << " Force: " << tp.fvVal << "V Measure Range: " << std::setprecision(1) << Cosmos::AmperageValue(tp.miRange) << std::endl;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId * 100,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ alarmResult,
                    /* expected */ expOvfUnf, // bitOvfUnf value = 1 or 0
                    /* loLim    */ expOvfUnf,
                    /* hiLim    */ expOvfUnf,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_INT,
                    /* comment  */ dLogMsg.str().c_str());
            }
            // Initialize
            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(3000); // 3ms delay
            VI100_DcvUtil::SafeMode(msrPins);
            VI100_DcvUtil::ConnectVI100CalResistor(msriPins, VI100_DcvUtil::r100ohm, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            VI.ReadAlarms(msrPins);//clear alarm status
        }
        //SPR 191562 Unmask the temperature bit to the VI.ReadAlarms().
        alarmMask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_NONE);
        alarmUnmask = UnsignedM1D(viAPins.GetNumPins(), VI_ALARM_TEMP);
        VI.ManageAlarms(viAPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
    } // For loop test point

    return testPassed;
}

bool VI100_AlarmTest::AlarmTestOnMVD(const utl_IPinML& iPins)
{
    bool testPassed(true);
    return testPassed;
}

LTXC::DCVAPI::DiagStatus VI100_AlarmTest::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool alarmTestOnMV(true);
    bool alarmTestOnMI(true);
    bool alarmTestOnMVD(true);
    DiagSupportLib::GetCharParameter("AlarmTestOnMV", alarmTestOnMV);
    DiagSupportLib::GetCharParameter("AlarmTestOnMI", alarmTestOnMI);
    DiagSupportLib::GetCharParameter("AlarmTestOnMVD", alarmTestOnMVD);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (alarmTestOnMV == true) {
        DCV::GenericDlog::DLogSubtitle("MV Overrange Test");
        totalTestPassed &= AlarmTestOnMV(iPins);
    }
    
    if (alarmTestOnMI == true) {
        DCV::GenericDlog::DLogSubtitle("MI Overrange Test");
        totalTestPassed &= AlarmTestOnMI(iPins);
    }
    
    if (alarmTestOnMVD == true) {
        DCV::GenericDlog::DLogSubtitle("MVD Overrange Test");
        totalTestPassed &= AlarmTestOnMVD(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

