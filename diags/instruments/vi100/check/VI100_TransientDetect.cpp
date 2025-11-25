/*************************************************************************\
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_TransientDetect.cpp
//
// Purpose:
// Transient Detect Check 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_TransientDetect.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "UnisonDiag.h"
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "iomanip"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_VI100;

namespace {
    struct TransientDetectStruct
    {
        double forceValue;
        int highLimitAlarm;
        int lowLimitAlarm;                

        // Constructor
        TransientDetectStruct(double forceValue,
                int highLimitAlarm,
                int lowLimitAlarm):                 
            forceValue(forceValue),
            highLimitAlarm(highLimitAlarm),
            lowLimitAlarm(lowLimitAlarm)            
        {}
    };  
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_TransientDetect::Execute(const utl_IPinML& iPins)
{    
    PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());    
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;

    double const maxBoundary = 80.0;
    double const minBoundary = -36.0;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);   

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());    

    std::vector <TransientDetectStruct> detectVStruct = {
        // Force Voltage   // High Limit Alarm   // Low Limit Alarm
        //--------------   ------------------   -------------------
        {           0.0,                   0,                  0 },
        {          90.0,                   1,                  0 },
        {          70.0,                   0,                  0 },
        {         -40.0,                   0,                  1 },
        {         -30.0,                   0,                  0 },
    };

    std::vector <TransientDetectStruct> detectIStruct = {        
        // FI Percentage   // High Limit Alarm   // Low Limit Alarm
        //--------------   ------------------   -------------------
        {             0,                   0,                  0 },        
        {           0.5,                   1,                  0 },
        {           0.1,                   0,                  0 },
        {          -0.5,                   0,                  1 },
        {          -0.1,                   0,                  0 },
    };

    //Initialize the VI100
    VI.Initialize(viAPins);

    // Transient Detect Voltage Chk
    DCV::GenericDlog::DLogSubtitle("Voltage Transient Detect");

    int tpLen = detectVStruct.size();
    int loLimit  = 0;
    int hiLimit  = 0;    

    VI.SetTransientLimits (viAPins, VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH, maxBoundary, minBoundary);
    VI.EnableTransientDetect(viAPins);

    // Close LS_GND, HS_LCL
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);

    // Voltage detect test point
    for (int testPoint = 0; testPoint < tpLen; ++testPoint) {
        double const forceV = detectVStruct[testPoint].forceValue;            

        VI.ForceV(viAPins, forceV);
        VI.Gate(viAPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif        

        IntM1D alarm = VI.ReadAlarms(viAPins);

        int pinIdx = 0;
        for(utl_IPinMLIter pinIter = viAiPins.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {
            PinM meaPin = UTL_GetPinMFromPgid((*pinIter).GetPgid());            
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel() + 1;

            IntM highAlarm = (alarm[pinIdx] & VI_ALARM_TRANSIENT_HIGHLIMIT).AnyEqual(VI_ALARM_TRANSIENT_HIGHLIMIT);
            IntM lowAlarm = (alarm[pinIdx] & VI_ALARM_TRANSIENT_LOWLIMIT).AnyEqual(VI_ALARM_TRANSIENT_LOWLIMIT);

            loLimit = detectVStruct[testPoint].lowLimitAlarm;
            hiLimit = detectVStruct[testPoint].highLimitAlarm;          

            if (verbose) {
                if ((alarm[pinIdx] & VI_ALARM_TRANSIENT_HIGHLIMIT).AnyEqual(VI_ALARM_TRANSIENT_HIGHLIMIT)) {
                    std::cout << "A voltage transient high alarm occurred with the VI pin: " << meaPin << std::endl;
                }

                if ((alarm[pinIdx] & VI_ALARM_TRANSIENT_LOWLIMIT).AnyEqual(VI_ALARM_TRANSIENT_LOWLIMIT)) {
                    std::cout << "A voltage transient low alarm occurred with the VI pin: " << meaPin << std::endl;
                }
            }

            int dVDlogId = (testPoint * 100) + 1000 + pinIdx;
            std::stringstream dvDlogMsg;
            
            if (forceV >= 0)
                dvDlogMsg << "FV " << forceV << "V Check High Limit Alarm VRange: 100V";
            else 
                dvDlogMsg << "FV " << forceV << "V Check High Limit Alarm VRange: 50V";
                
            if (VI100_DcvUtil::isSim()) {
                highAlarm = hiLimit;
                lowAlarm = loLimit;    
            }

            // Detect voltage log, high limit
            testPassed &= GenericDlog::DLog(
                    dVDlogId, 
                    slot, 
                    chan, 
                    highAlarm[SITE_1],                                     
                    hiLimit,
                    hiLimit,  
                    hiLimit, 
                    DCV::DLOG_SCALE_NONE, 
                    DCV::DLOG_UNIT_INT, 
                    dvDlogMsg.str().c_str(),
                    DCV::DlogDefaultPrecision,
                    DCV::STDF_RATIO_LINEAR); 	

            dVDlogId = (testPoint * 100) + 2000 + pinIdx;
            dvDlogMsg.str("");
            
            if (forceV >= 0)
                dvDlogMsg << "FV " << forceV << "V Check Low Limit Alarm VRange: 100V";            
            else
                dvDlogMsg << "FV " << forceV << "V Check Low Limit Alarm VRange: 50V";
            // Detect voltage log, low limit
            testPassed &= GenericDlog::DLog(
                    dVDlogId, 
                    slot, 
                    chan, 
                    lowAlarm[SITE_1],                                     
                    loLimit,
                    loLimit,  
                    loLimit, 
                    DCV::DLOG_SCALE_NONE, 
                    DCV::DLOG_UNIT_INT, 
                    dvDlogMsg.str().c_str(),
                    DCV::DlogDefaultPrecision,
                    DCV::STDF_RATIO_LINEAR);
        } // Pin iterator
        VI.Gate(viAPins, VI_GATE_OFF_LOZ);                    

    } // Voltage test point loop        

    VI100_DcvUtil::SafeMode(viAiPins);
    // Open LS_GND, HS_LCL, HS_LS
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    VI.DisableTransientDetect(viAPins);    

    // Transient Detect Current Chk
    DCV::GenericDlog::DLogSubtitle("Current Transient Detect");

    VI.SetClampsV(viAPins, 3.0_V, -3.0_V);

    VI.ForceV(viAPins, 0.0);
    
    VI.SetRailsV(viAPins, 3.0_V, -3.0_V);

    int pinIdx = 0;
    for(utl_IPinMLIter pinIter = viAiPins.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {
        PinM meaPin = UTL_GetPinMFromPgid((*pinIter).GetPgid());
        const utl_IPinML meaiPin = UTL_GetInternalPinML(meaPin);
        int slot = (*pinIter).GetBoardSlot();
        int chan = (*pinIter).GetBoardChannel() + 1;

        tpLen = detectIStruct.size();
        
        VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL , VI100_DcvUtil::CONNECT);

        // Current range: 500nA, 5uA, 50uA, 500uA, 5mA, 50mA, 500mA     
        for (int iRange = 0; iRange < MAX_FI_RANGES; ++iRange) {
             VI100_DcvUtil::ConnectVI100CalResistor(meaiPin, VI100_DcvUtil::CALResistor[iRange], VI100_DcvUtil::CONNECT);

            for (int testPoint = 0; testPoint < tpLen; ++testPoint) {            
                double const forceI = VI100_DcvUtil::FIRanges[iRange] * detectIStruct[testPoint].forceValue;
                double const currentLowLimit = VI100_DcvUtil::FIRanges[iRange] * -0.25;
                double const currentHighLimit = VI100_DcvUtil::FIRanges[iRange] * 0.25;
                int lowAlarm = detectIStruct[testPoint].lowLimitAlarm; 
                int highAlarm = detectIStruct[testPoint].highLimitAlarm;                 

                VI.SetTransientLimits (meaPin, VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH, currentHighLimit, currentLowLimit);
                VI.EnableTransientDetect(meaPin);            
                VI.Gate(meaPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif                
                VI.ForceI(meaPin, forceI, VI100_DcvUtil::FIRanges[iRange]);

                IntM alarm = VI.ReadAlarms(meaPin);
                IntM pinHihgAlarm = (alarm & VI_ALARM_TRANSIENT_HIGHLIMIT).AnyEqual(VI_ALARM_TRANSIENT_HIGHLIMIT);
                IntM pinLowAlarm = (alarm & VI_ALARM_TRANSIENT_LOWLIMIT).AnyEqual(VI_ALARM_TRANSIENT_LOWLIMIT);

                if (verbose) {
                    if ((alarm & VI_ALARM_TRANSIENT_HIGHLIMIT).AnyEqual(VI_ALARM_TRANSIENT_HIGHLIMIT)) {
                        std::cout << "A current transient high alarm occurred with the VI pin: " << meaPin << std::endl;
                    }

                    if ((alarm & VI_ALARM_TRANSIENT_LOWLIMIT).AnyEqual(VI_ALARM_TRANSIENT_LOWLIMIT)) {
                        std::cout << "A current transient low alarm occurred with the VI pin: " << meaPin << std::endl;
                    }
                }

                int dIDlogId = pinIdx + (iRange * 100) + (testPoint * 10) + 3000;
                std::stringstream dCurrentDlogMsg;                
                dCurrentDlogMsg << "FI " << std::setprecision(2) << Cosmos::AmperageValue(forceI) << " Check high Limit Alarm" << " IRange: " << std::setprecision(2) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRange]);

                if (VI100_DcvUtil::isSim()) {
                    pinHihgAlarm = highAlarm;
                    pinLowAlarm = lowAlarm;
                }

                // Detect current log, high limit
                testPassed &= GenericDlog::DLog(
                        dIDlogId, 
                        slot, 
                        chan, 
                        pinHihgAlarm[SITE_1],                                     
                        highAlarm,
                        highAlarm,  
                        highAlarm, 
                        DCV::DLOG_SCALE_NONE, 
                        DCV::DLOG_UNIT_INT, 
                        dCurrentDlogMsg.str().c_str(),
                        DCV::DlogDefaultPrecision,
                        DCV::STDF_RATIO_LINEAR);

                dIDlogId = pinIdx + (iRange * 100) + (testPoint * 10) + 4000;
                dCurrentDlogMsg.str("");                
                dCurrentDlogMsg << "FI " << std::setprecision(2) << Cosmos::AmperageValue(forceI) << " Check low Limit Alarm" << " IRange: " << std::setprecision(2) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRange]);

                // Detect current log, low limit
                testPassed &= GenericDlog::DLog(
                        dIDlogId, 
                        slot, 
                        chan, 
                        pinLowAlarm[SITE_1],                                     
                        lowAlarm,
                        lowAlarm,  
                        lowAlarm, 
                        DCV::DLOG_SCALE_NONE, 
                        DCV::DLOG_UNIT_INT, 
                        dCurrentDlogMsg.str().c_str(),
                        DCV::DlogDefaultPrecision,
                        DCV::STDF_RATIO_LINEAR);
                        
                VI.DisableTransientDetect(viAPins);                    
            } // Test point loop
            VI.ForceI(meaPin, 0.0, VI100_DcvUtil::FIRanges[iRange]);
            VI.Gate(meaPin, VI_GATE_OFF_LOZ);        
            VI100_DcvUtil::SafeMode(meaiPin);
            VI100_DcvUtil::ConnectVI100CalResistor(meaiPin, VI100_DcvUtil::CALResistor[iRange], VI100_DcvUtil::DISCONNECT);
        } // Current range loop

        VI100_DcvUtil::ConnectChannelSwitches(meaiPin, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL| VI100_DcvUtil::LS_CAL , VI100_DcvUtil::DISCONNECT);
    }// Pin iterator

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void VI100_TransientDetect::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}


