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
// Module: VI100_MeasureOverRangeRecovery.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_MeasureOverRangeRecovery.h"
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
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
using namespace LTXC::VI100_SUP_LIB;
// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_MeasureOverRangeRecovery::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool mvOverRangeRecovery(true);
    bool dvmOverRangeRecovery(true);
    DiagSupportLib::GetCharParameter("MVOverRangeRecovery", mvOverRangeRecovery);
    DiagSupportLib::GetCharParameter("DVMOverRangeRecovery", dvmOverRangeRecovery);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (mvOverRangeRecovery == true) {
        DCV::GenericDlog::DLogSubtitle("Measure Voltage Over Range Recovery");
        totalTestPassed &= MeasureVoltageOverRangeRecovery(iPins);
    }
    
    if (dvmOverRangeRecovery == true) {
        DCV::GenericDlog::DLogSubtitle("Measure Differential Voltage Over Range Recovery");
        totalTestPassed &= MeasureDifferentialVoltageOverRangeRecovery(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool VI100_MeasureOverRangeRecovery::MeasureVoltageOverRangeRecovery(const utl_IPinML& iPins)
{
    struct mvOverRangeStruct
    {
        
        int idx;
        double vForce;
        double vRange;
        double expectedValue;

        // Constructor
        mvOverRangeStruct(
                double idx,
                double vForce,
                double vRange,
                double expectedValue) :
            idx(idx),
            vForce(vForce),
            vRange(vRange),
            expectedValue(expectedValue)
        {}
    };

    std::vector<mvOverRangeStruct> mvOverRangeStructs = {
        // idx  vForce  vRange  expectedValue
        // ---  ------  ------  -------------
        {   1,    0.0,    10,           0.0, },
        {   2,   1.25,    10,          1.25, },
        {   3,   10.0,    10,           999, },
        {   4,   1.25,    10,          1.25, },
        {   5,    0.0,    10,           0.0, },
        {   6,    0.0,    10,           0.0, },
        {   7,  -1.25,    10,         -1.25, },
        {   8,  -10.0,    10,          -999, },
        {   9,  -1.25,    10,         -1.25, },
        {  10,    0.0,    10,           0.0, }
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    FloatM1D resultM1D(viAPins.GetNumPins());
    FloatM simM = (float) 0.0;
    
    int samples(0);
    DiagSupportLib::GetCharParameter("Samples", samples);
    
    int meterType(1);
    int calInterval(0);
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
    std::string limName;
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
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW20k);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r2p5V);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
    VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
    VI.Gate(viAPins, VI_GATE_ON);
    
    for(auto tp : mvOverRangeStructs) {
        VI.SetInvalidMeasureValue(viAPins, tp.expectedValue);
        VI.ForceV(viAPins, tp.vForce, tp.vRange);
          
        VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r1p25V); // The mv range is changed by VI.ForceV(), so range needs to be set again.
        if(tp.idx == 4 || tp.idx == 9)
          Cosmos::MicroSecDelay::wait(3e3); // 3ms delay
        else
          Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#if 0
        if(tp.idx == 4 || tp.idx == 9){
        FloatM2D capVResult(viAPins.GetNumPins(),samples); 
        const double simV = 0.25; // Simulation data
        VI.ClearMeasurements(viAPins);
        VI.StartMeasure(viAPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r1p25V, samples, UTL_VOID);
        VI.ReadMeasureSamples(viAPins, capVResult, simV);
        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "After Capture Samples", "After Samples Capture");
        }
#endif

        VI.MeasureVAverage(viAPins, resultM1D, simM);

        double dummyVar(0.0);
        double fvOffsetSpec = 0.0;
        double fvGainSpec = 0.0;
        double mvOffsetSpec = 0.0;
        double mvGainSpec = 0.0;
        stringstream limitName;
        limitName << "FvOffsetSpec_" << tp.vRange << "V" << limName;
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("FvGainSpec_24hr_3458", dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
        
        limitName.str("");
        limitName << "MvOffsetSpec_" << VI100_DcvUtil::r1p25V << "V" << limName;
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("MvGainSpec_24hr_3458", dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);

        double loLim(0);
        double hiLim(0);
        loLim = tp.expectedValue - (fabs(tp.expectedValue) * mvGainSpec + mvOffsetSpec) - (fabs(tp.expectedValue) * fvGainSpec + fvOffsetSpec);
        hiLim = tp.expectedValue + (fabs(tp.expectedValue) * mvGainSpec + mvOffsetSpec) + (fabs(tp.expectedValue) * fvGainSpec + fvOffsetSpec);
        if(fabs(tp.expectedValue) == 999) {
            loLim = tp.expectedValue;
            hiLim = tp.expectedValue;
        }
        
        int testID = 10000 + 100 * tp.idx;
        std::stringstream dlogMsg;
        dlogMsg << "FV = " << tp.vForce << "V ADC MV Range " << VI100_DcvUtil::r1p25V << "V";
        if(VI100_DcvUtil::isSim())
            resultM1D[SITE_1] = tp.expectedValue;
        testPassed &= VI100_DcvUtil::DLog(
            /* testID    */ testID,
            /* utl_IPinML*/ viAiPins,
            /* FloatS1D  */ resultM1D[SITE_1],
            /* expected  */ tp.expectedValue,
            /* loLim     */ loLim,
            /* hiLim     */ hiLim,
            /* scaling   */ DCV::DLOG_SCALE_AUTO,
            /* units     */ DCV::DLOG_UNIT_VOLT,
            /* comment   */ dlogMsg.str().c_str(),
            /* numDigits */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR
            );
        //if(tp.idx == 3 || tp.idx == 8)
        //Cosmos::MicroSecDelay::wait(2e3); // 50ms delay
           // Cosmos::MicroSecDelay::wait(50e3); // 50ms delay
    }
    
    VI.ForceV(viAPins, 0.0);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    return testPassed;
}

bool VI100_MeasureOverRangeRecovery::MeasureDifferentialVoltageOverRangeRecovery(const utl_IPinML& iPins)
{
    struct dvmOverRangeStruct
    {
        int idx;
        double vForceChA;
        double vRangeChA;
        double vForceChB;
        double vRangeChB;
        double expectedValue
        ;

        // Constructor
        dvmOverRangeStruct(
                int idx,
                double vForceChA,
                double vRangeChA,
                double vForceChB,
                double vRangeChB,
                double expectedValue) :
            idx(idx),
            vForceChA(vForceChA),
            vRangeChA(vRangeChA),
            vForceChB(vForceChB),
            vRangeChB(vRangeChB),
            expectedValue(expectedValue)
        {}
    };

    std::vector<dvmOverRangeStruct> dvmOverRangeStructs = {
        // idx  vForceChA  vRangeChA  vForceChB  vRangeChB  expectedValue
        // ---  ---------  ---------  ---------  ---------  -------------
        {   1,       0.0,       2.5,      0.0,        2.5,           0.0, },
        {   2,      -3.0,       5.0,      0.0,        2.5,           3.0, },
        {   3,     -15.0,      25.0,      0.0,        2.5,           999, },
        {   4,      -3.0,       5.0,      0.0,        2.5,           3.0, },
        {   5,       0.0,       2.5,      0.0,        2.5,           0.0, },
        {   6,       0.0,       2.5,      0.0,        2.5,           0.0, },
        {   7,       3.0,       5.0,      0.0,        2.5,          -3.0, },
        {   8,      15.0,      25.0,      0.0,        2.5,          -999, },
        {   9,       3.0,       5.0,      0.0,        2.5,          -3.0, },
        {  10,       0.0,       2.5,      0.0,        2.5,           0.0, }
    };
    
    bool testPassed(true);
    int verbose(0);
    int diffSamples(0);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("DiffSamples", diffSamples);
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
    //std::cout << "limName = " << limName << std::endl;
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW20k);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
    VI.SetMeasureSamples(viAPins, diffSamples);
    VI.SetMeasureVRange(viAPins, VI100_DcvUtil::r5V);
    VI.SetMeasureIRange(viAPins, VI100_DcvUtil::r5mA);
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
    for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
        int slot = (*slotItr).GetBoardSlot();
        PinML perSlotPins;
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int pinSlot = (*pinItr).GetBoardSlot();
            if (slot == pinSlot) {
                perSlotPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            }
        }
        utl_IPinML perSlotIPins(UTL_GetInternalPinML(perSlotPins));
        VI100_DcvUtil::GetPairPins(perSlotIPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
        if(verbose == 2) {
            std::cout << "All Odd Pins: " << oddPinML << std::endl;
            std::cout << "All Even Pins: " << evenPinML << std::endl;
        }
    
        UTL::PinML pinMLChA;
        UTL::PinML pinMLChB;
        UTL::PinML pinMLPairCh;
    
        utl_IPinML iPinsChA;
        utl_IPinML iPinsChB;
        utl_IPinML iPinsPairCh;
    
        pinMLChA = oddPinML;
        pinMLChB = evenPinML;
                
        if(verbose == 2) {
            std::cout << "pinMLChA: " << pinMLChA << std::endl;
            std::cout << "pinMLChB: " << pinMLChB << std::endl;
        }
                
        pinMLPairCh += pinMLChA;//refPin
        pinMLPairCh += pinMLChB;//diffPin
    
        iPinsChA = UTL_GetInternalPinML(pinMLChA);
        iPinsChB = UTL_GetInternalPinML(pinMLChB);
        iPinsPairCh = UTL_GetInternalPinML(pinMLPairCh);
                
        //check pin
        for(utl_IPinMLIter chAPinItr = iPinsChA.Begin(), chBPinItr = iPinsChB.Begin(); !chAPinItr.End(), !chBPinItr.End(); ++chAPinItr, ++chBPinItr) {
            int chASlot = (*chAPinItr).GetBoardSlot();
            int chAChan = (*chAPinItr).GetBoardChannel() + 1;
            int chBSlot = (*chBPinItr).GetBoardSlot();
            int chBChan = (*chBPinItr).GetBoardChannel() + 1;
            
            if(chASlot != chBSlot) {
                std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                continue;
            }
            if((chAChan >= chBChan) || (abs(chBChan - chAChan) != 1)) {
                std::cout << "chAChan" << chAChan << std::endl;
                std::cout << "chBChan" << chBChan << std::endl;
                std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                continue;
            }
        }
        VI.ForceV(viAPins, 0.0, VI100_DcvUtil::r2p5V);
        VI.Gate(pinMLPairCh, VI_GATE_ON);
                
        for(auto tp : dvmOverRangeStructs) {        
            FloatM1D dvmMeasureV1M1D(iPinsChA.GetNumPins(), 0.0);
            FloatM simM = (float) 0.0;
            VI.SetInvalidMeasureValue(pinMLPairCh, tp.expectedValue);
            VI.SetTimeout(diffSamples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
            VI.ClearMeasurements(pinMLPairCh);
            VI.SetAccuracy(pinMLPairCh, VI_ACCURACY_LOW);
            VI.SetMeasureVRange(pinMLChB, pinMLChA, VI100_DcvUtil::r3V);
                
            VI.ForceV(pinMLChA, tp.vForceChA, tp.vRangeChA);
            VI.ForceV(pinMLChB, tp.vForceChB, tp.vRangeChB);
#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
            VI.MeasureVdiffAverage(pinMLChB, pinMLChA, dvmMeasureV1M1D, simM);
            
            double dummyVar(0.0);
            double fvOffsetSpec = 0.0;
            double fvGainSpec = 0.0;
            double dvmOffsetSpec = 0.0;
            double dvmGainSpec = 0.0;
            double dvmVcmSpec = 0.0;
            double Vcm = (tp.vForceChA + tp.vForceChB) / 2;
            stringstream limitName;
            limitName << "FvOffsetSpec_" << tp.vRangeChA << "V" << limName;
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
            DiagSupportLib::GetTaskLimits("FvGainSpec_24hr_3458", dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
            
            limitName.str("");
            limitName << "DVM_GainSpec" << limName;
            DiagSupportLib::GetTaskLimits("DVM_OffsetSpec_3V", dummyVar, dummyVar, dvmOffsetSpec, 0.0, 0.0, 0.0);
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, dvmGainSpec, 0.0, 0.0, 0.0);
            DiagSupportLib::GetTaskLimits("DVM_VcmSpec", dummyVar, dummyVar, dvmVcmSpec, 0.0, 0.0, 0.0);
    
            double loLim(0);
            double hiLim(0);
            loLim = tp.expectedValue - (fabs(tp.expectedValue) * dvmGainSpec + dvmOffsetSpec) - dvmVcmSpec * fabs(Vcm) - (fabs(tp.expectedValue) * fvGainSpec + fvOffsetSpec);
            hiLim = tp.expectedValue + (fabs(tp.expectedValue) * dvmGainSpec + dvmOffsetSpec) + dvmVcmSpec * fabs(Vcm) + (fabs(tp.expectedValue) * fvGainSpec + fvOffsetSpec);
            if(fabs(tp.expectedValue) == 999) {
                loLim = tp.expectedValue;
                hiLim = tp.expectedValue;
            }
            
            int testID = 20000 + 100 * tp.idx;
            std::stringstream dlogMsg;
            dlogMsg << "ChA FV = " << tp.vForceChA << "V ChB FV = " << tp.vForceChB << "V DVM Range " << VI100_DcvUtil::r3V << "V";
            if(VI100_DcvUtil::isSim())
                dvmMeasureV1M1D[SITE_1] = tp.expectedValue;
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ iPinsChB,
                /* FloatS1D  */ dvmMeasureV1M1D[SITE_1],
                /* expected  */ tp.expectedValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
            if(tp.idx == 3 || tp.idx == 8)
                Cosmos::MicroSecDelay::wait(50e3); // 50ms delay      
            VI.ForceV(pinMLChA, 0.0, tp.vRangeChA);
            VI.ForceV(pinMLChB, 0.0, tp.vRangeChB);
        }
        VI.Gate(pinMLPairCh, VI_GATE_OFF_LOZ);
    }
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    
    return testPassed;
}

// ---------------------------------------------------------------------------

void VI100_MeasureOverRangeRecovery::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
