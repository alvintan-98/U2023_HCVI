/*************************************************************************\
* (c) Copyright 2021-2021, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceCurrentMeasureCurrent.cpp
//
// Purpose:
// Force Current Measure Current calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceCurrentMeasureCurrent.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"


//#define FI_WORKAROUND

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentMeasureCurrent::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    UTL::PinML viASegPins;
    utl_IPinML viAiSegPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct fiStruct
    {
        double resistor;
        int iRangeIdx;
        int vRangeIdx;
        
        // Constructor
        fiStruct(
            double resistor,
            int iRangeIdx,
            int vRangeIdx) :
        resistor(resistor),
        iRangeIdx(iRangeIdx),
        vRangeIdx(vRangeIdx)
        {} 
    };
    
    std::vector<fiStruct> fiStructs = {
        // resistor   iRangeIdx vRangeIdx
        //---------- ---------- ---------
        {       1e6,         0,        0},
        {     100e3,         1,        0},
        {      10e3,         2,        0},
        {       1e3,         3,        0},
        {       100,         4,        0},
        {        10,         5,        0},
        {         1,         6,        0},
    };
   
    double const chkPoints[7][3] = {
      { 500e-9, 0.0, -500e-9 },
      { 5.0e-6, 0.0, -5.0e-6 },
      {  50e-6, 0.0,  -50e-6 },
      { 500e-6, 0.0, -500e-6 },
      { 5.0e-3, 0.0, -5.0e-3 },
      {  50e-3, 0.0,  -50e-3 },
      { 500e-3, 0.0, -500e-3 },
    };

    double const calPoints[7][2] = {
        { 450e-9, -450e-9 },
        { 4.5e-6, -4.5e-6 },
        {  45e-6,  -45e-6 },
        { 450e-6, -450e-6 },
        { 4.5e-3, -4.5e-3 },
        {  45e-3,  -45e-3 },
        { 450e-3, -450e-3 },
    };
    
    double const vrfPoints[7][2] = {
        { 500e-9, -500e-9 },
        { 5.0e-6, -5.0e-6 },
        {  50e-6,  -50e-6 },
        { 500e-6, -500e-6 },
        { 5.0e-3, -5.0e-3 },
        {  50e-3,  -50e-3 },
        { 500e-3, -500e-3 },
    };

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int dcvMode = 0;
    int samples = 0;
    double selectRange = 0.0;
    int verbose = 0;
    double forceMultiplier = 0.0;
    int useStartMeasure = 0;
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("ForceMultiplier", forceMultiplier);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    
    double Multiplier(1);
    if(dcvMode == DCV::checker || dcvMode == DCV::calibrate)
        Multiplier = 1.2;
    
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fi.writeDefaultsToHw(hwc);
                calData.adc.mi.writeDefaultsToHw(hwc);
            }
        }
    }
    
    //Initialize the VI100 and DMM
    //VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, 80e3);
    VI.SetMeasureSamples(viAPins, samples);
    
    // TODO: if need 0.5mA, then the vmax must less or equal to 0.9V for now
    //VI.ForceI(viAPins, 0.0);
    VI.SetClampsV(viAPins, 0.7, -0.7);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
        PinML msrPins;
        utl_IPinML msriPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, msrPins, msriPins, pin);
        if(msrPins.GetNumPins() == 0)
            continue;
        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        if(dcvMode == DCV::calibrate) {
            int pinCount(0);

            for(auto tp : fiStructs) {
              // TODO: Temporary work-around to limit current to less than 12mA
              //if (VI100_DcvUtil::FIRanges[tp.iRangeIdx] > VI100_DcvUtil::r5mA)
              //  continue;

                if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                    continue;
                    
                FloatM1D measureI1M1D(msrPins.GetNumPins());
                FloatM1D measureI2M1D(msrPins.GetNumPins());
                FloatM1D measureI1Calculation(msrPins.GetNumPins());
                FloatM1D measureI2Calculation(msrPins.GetNumPins());
                FloatM1D measureV1M1D(msrPins.GetNumPins());
                FloatM1D measureV2M1D(msrPins.GetNumPins());
                FloatM simM = (float) calPoints[tp.iRangeIdx][0];
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::CONNECT);
                
                FloatS1D miCmrrArray(msrPins.GetNumPins());
                pinCount = 0;
                for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                    double miCmrr = calData.adc.miCmrrL.accessElement()[tp.iRangeIdx][chan-1].getD(0);
                    miCmrrArray[pinCount] = miCmrr;
                }

                //Force I = +90% Range
                // Need to Force 0V at desired IRange to avoid glitches due to
                // ammeter changes
                VI.SetMeasureSamples(viAPins, samples);                
                VI.Force(msrPins, VI_FORCE_V, 0.0, 2.5, VI100_DcvUtil::FIRanges[tp.iRangeIdx], -VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                VI.ForceI(msrPins, calPoints[tp.iRangeIdx][0], VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[tp.vRangeIdx]);
                VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                //Measure V, Measure I, Force current +90%
                VI.MeasureVAverage(msrPins, measureV1M1D, simM);
                VI.MeasureIAverage(msrPins, measureI1M1D, simM);
                int measureDlogId(tp.iRangeIdx * 10000 + 10000);
                double loLim(0.0);
                double hiLim(0.0);
                double expectValue(0.0);
                std::stringstream measureDlogMsg;
                measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][0]) << " ADC Measure Voltage " 
                << VI100_DcvUtil::MVRanges[tp.vRangeIdx] << "V Range";
                expectValue = calPoints[tp.iRangeIdx][0] * tp.resistor;
                        
                double dummyVar(0.0);
                double miTol(0);
                double mvTol(0);
                DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
                DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);

                loLim = expectValue - (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                hiLim = expectValue + (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);

                if(VI100_DcvUtil::isSim())
                    measureV1M1D[SITE_1] = expectValue;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureV1M1D[SITE_1],
                    /* expected  */ expectValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                            
                //Measure I Dlog, Force current +90%
                expectValue = calPoints[tp.iRangeIdx][0];                
                if(VI100_DcvUtil::isSim()) {
                    measureI1M1D[SITE_1] = expectValue;
                }
                loLim = expectValue - (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                hiLim = expectValue + (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][0])
                << " ADC Measure Current " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                measureDlogId += 10;
                pinCount = 0;
                //calculate measure current +90%
                for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    double cmrrInt(0.0);
                    double miCalculation = measureI1M1D[SITE_1][pinCount] - (miCmrrArray[pinCount] * measureV1M1D[SITE_1][pinCount] + cmrrInt);
                    measureI1Calculation[SITE_1][pinCount] = miCalculation;
                }
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureI1Calculation[SITE_1],
                    /* expected  */ expectValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                    
                //Force I = -90% Range
#ifdef FI_WORKAROUND                    
                VI.ForceI(msrPins, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                VI.ForceV(msrPins, 0);
                Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay                    
#endif
                VI.ForceI(msrPins, calPoints[tp.iRangeIdx][1], VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][1]) << " ADC Measure Voltage " 
                << VI100_DcvUtil::MVRanges[tp.vRangeIdx] << "V Range";
                expectValue = calPoints[tp.iRangeIdx][1] * tp.resistor;
                
                loLim = expectValue - (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                hiLim = expectValue + (VI100_DcvUtil::MVRanges[tp.vRangeIdx] * mvTol);
                
                //Measure V, Measure I, Force current -90%
                VI.MeasureVAverage(msrPins, measureV2M1D, simM);
                VI.MeasureIAverage(msrPins, measureI2M1D, simM);
                if(VI100_DcvUtil::isSim())
                    measureV2M1D = expectValue;
                            
                measureDlogId += 10;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureV2M1D[SITE_1],
                    /* expected  */ expectValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                //Measure I Dlog, Force current -90%
                expectValue = calPoints[tp.iRangeIdx][1];                
                if(VI100_DcvUtil::isSim()) {
                    measureI2M1D[SITE_1] = expectValue;
                }
                loLim = expectValue - (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                hiLim = expectValue + (VI100_DcvUtil::MIRanges[tp.iRangeIdx] * miTol);
                measureDlogMsg.str("");
                measureDlogMsg << "Force " << std::setprecision(1) << Cosmos::AmperageValue(calPoints[tp.iRangeIdx][1])
                << " ADC Measure Current " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                measureDlogId += 10;
                pinCount = 0;
                //calculate measure current -90%
                for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    double cmrrInt(0.0);
                    double miCalculation = measureI2M1D[SITE_1][pinCount] - (miCmrrArray[pinCount] * measureV2M1D[SITE_1][pinCount] + cmrrInt);
                    measureI2Calculation[SITE_1][pinCount] = miCalculation;
                }
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureI2Calculation[SITE_1],
                    /* expected  */ expectValue,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                
                bool fiTestPassed = true;
                bool miTestPassed = true;
                pinCount = 0;
                
#ifdef FI_WORKAROUND                    
                VI.ForceI(msrPins, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                VI.ForceV(msrPins, 0);
                Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay                    
#endif
                VI.ForceI(msrPins, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);    
                VI100_DcvUtil::SafeMode(msriPins);                
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::DISCONNECT);
                
                for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                    
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                    double realRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(segIdx);
                    double miCmrrSlope = calData.adc.miCmrrSlope.accessElement()[tp.iRangeIdx][chan-1].getD(0);
                    double deltaIMV = (measureV1M1D[SITE_1][pinCount] - measureV2M1D[SITE_1][pinCount] ) / realRes;
                    double deltaMI = measureI1Calculation[SITE_1][pinCount] - measureI2Calculation[SITE_1][pinCount];
                    double miGain = deltaIMV / deltaMI;
                    double miOffset = measureV1M1D[SITE_1][pinCount] / realRes - miGain * measureI1Calculation[SITE_1][pinCount];
                    
                    double cmrrInt(0.0);
                    double miCalP = miGain * measureI1M1D[SITE_1][pinCount] - (miGain * miCmrrSlope) * measureV1M1D[SITE_1][pinCount] - (miGain * cmrrInt - miOffset);
                    double miCalN = miGain * measureI2M1D[SITE_1][pinCount] - (miGain * miCmrrSlope) * measureV2M1D[SITE_1][pinCount] - (miGain * cmrrInt - miOffset);
                    double deltaIMICal = miCalP - miCalN;
                    
                    if(verbose) {
                        std::cout << "realRes:" << realRes << std::endl;
                        std::cout << "miCmrrSlope:" << miCmrrSlope << std::endl;
                        std::cout << "measureV1M1D:" << measureV1M1D[SITE_1][pinCount] << std::endl;
                        std::cout << "measureV2M1D:" << measureV2M1D[SITE_1][pinCount] << std::endl;
                        std::cout << "deltaIMV:" << deltaIMV << std::endl;
                        std::cout << "measureI1Calculation:" << measureI1Calculation[SITE_1][pinCount] << std::endl;
                        std::cout << "measureI2Calculation:" << measureI2Calculation[SITE_1][pinCount] << std::endl;
                        std::cout << "deltaMI:" << deltaMI << std::endl;
                        std::cout << "miGain:" << miGain << std::endl;
                        std::cout << "miOffset:" << miOffset << std::endl;
                        
                        std::cout << "cmrrInt:" << cmrrInt << std::endl;
                        std::cout << "measureI1M1D:" << measureI1M1D[SITE_1][pinCount] << std::endl;
                        std::cout << "measureI2M1D:" << measureI2M1D[SITE_1][pinCount] << std::endl;
                        std::cout << "miCalP:" << miCalP << std::endl;
                        std::cout << "miCalN:" << miCalN << std::endl;
                        std::cout << "deltaIMICal:" << deltaIMICal << std::endl;
                    }
                    
                    int calDataDlogId = measureDlogId + 10;
                    
                    std::stringstream offsetDlogMsg;
                    std::stringstream gainDlogMsg;
                    stringstream limitName;
                    //limitName << "mi_cal_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << "_offset";
                    limitName << "MiOffset";
                    double tolerance(0);
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
                    expectValue = 0.0;
                    loLim = VI100_DcvUtil::MIRanges[tp.iRangeIdx] * -tolerance;
                    hiLim = VI100_DcvUtil::MIRanges[tp.iRangeIdx] * tolerance;
                    offsetDlogMsg.str("");
                    offsetDlogMsg << "MI Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                    //MI Offset
                    miTestPassed &= GenericDlog::DLog(
                        /* testID   */ calDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ miOffset,
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ offsetDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                        
                    limitName.str("");
                    //limitName << "mi_cal_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << "_gain";
                    limitName << "MiGain";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
                    expectValue = 1.0;
                    loLim = expectValue - (expectValue * tolerance);
                    hiLim = expectValue + (expectValue * tolerance);
                    gainDlogMsg.str("");
                    gainDlogMsg << "MI Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                    //MI Gain
                    calDataDlogId += 10;
                    miTestPassed &= GenericDlog::DLog(
                        /* testID   */ calDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ miGain,
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_GAIN,
                        /* comment  */ gainDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    double fiGain = (calPoints[tp.iRangeIdx][0] - calPoints[tp.iRangeIdx][1]) / deltaIMICal;
                    double fiOffset = calPoints[tp.iRangeIdx][0] - fiGain * miCalP;
                    fiOffset = fiOffset * -1;
                
                    limitName.str("");
                    //limitName << "fi_cal_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << "_offset";
                    limitName << "FiOffset";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), tolerance, loLim, hiLim, 0.0, 0.0, 0.0);
                    expectValue = 0.0;
                    loLim = VI100_DcvUtil::MIRanges[tp.iRangeIdx] * -tolerance;
                    hiLim = VI100_DcvUtil::MIRanges[tp.iRangeIdx] * tolerance;
                    offsetDlogMsg.str("");
                    offsetDlogMsg << "FI Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";
                    gainDlogMsg.str("");
                    gainDlogMsg << "FI Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";

                    //FI Offset
                    calDataDlogId += 10;
                    fiTestPassed &= GenericDlog::DLog(
                        /* testID   */ calDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ fiOffset,
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ offsetDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                        
                    limitName.str("");
                    //limitName << "fi_cal_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << "_gain";
                    limitName << "FiGain";
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, loLim, hiLim, 0.0, 0.0, 0.0);
                    expectValue = 1.0;
                    loLim = expectValue - (expectValue * tolerance);
                    hiLim = expectValue + (expectValue * tolerance);
                    //FI Gain
                    calDataDlogId += 10;
                    fiTestPassed &= GenericDlog::DLog(
                        /* testID   */ calDataDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ fiGain,
                        /* expected */ expectValue,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_GAIN,
                        /* comment  */ gainDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    std::vector<double> coeffs1D;
                    coeffs1D.clear();
                    coeffs1D.push_back((fiOffset));
                    coeffs1D.push_back((fiGain));
                    coeffs1D.push_back((0));//C2
                    coeffs1D.push_back((0));//C3
                        
                    Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false);
                    //write gain and offset into register     
                    if(fiTestPassed)
                        calData.dac.fi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                    
                    coeffs1D.clear();
                    coeffs1D.push_back((miOffset));
                    coeffs1D.push_back((miGain));
                    coeffs1D.push_back((0));//C2
                    coeffs1D.push_back((0));//C3
                    if(miTestPassed)
                        calData.adc.mi.accessElement()[tp.iRangeIdx][chan-1].setDArray(coeffs);
                    coeffs1D.clear();
                    
                    testPassed &= (fiTestPassed & miTestPassed);
                }
            }
        }
        if(dcvMode == DCV::verify || dcvMode == DCV::checker) {
            int numTestPoints(5);
            int pinCount(0);
            if(dcvMode == DCV::verify)
                DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
            else
                numTestPoints = 3;//checker should test max, 0, and min

            for(auto tp : fiStructs) {
                if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRangeIdx] != selectRange))
                    continue;

                double realRes(0.0);
                FloatS1D realResArray(msrPins.GetNumPins());
                pinCount = 0;
                for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    int segIdx = (chan - 1) / MAX_CHANNELS_PER_SEGMENT;
                    if(dcvMode == DCV::verify) {
                        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                        realRes = calData.resistor.accessElement()[tp.iRangeIdx].getD(segIdx);
                    }
                    else
                        realRes = tp.resistor;
                    realResArray[pinCount] = realRes;
                }
                FloatS1D fiError(msriPins.GetNumPins());
                double cme(0.0);
                FloatM1D measureIM1D(msriPins.GetNumPins());
                FloatM1D measureVM1D(msriPins.GetNumPins());
                FloatM1D pickMeasureIM1D(1);
                FloatM1D pickMeasureVM1D(1);
                FloatM1D simM(msriPins.GetNumPins());
                FloatM1D measureVIData(2 * msriPins.GetNumPins(), 0.0);
                simM = (float) vrfPoints[tp.iRangeIdx][0];
                if(dcvMode == DCV::checker)
                    simM = (float) chkPoints[tp.iRangeIdx][0] * forceMultiplier;
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::CONNECT);
                VI.Force(msrPins, VI_FORCE_V, 0.0, 2.5, VI100_DcvUtil::FIRanges[tp.iRangeIdx], -VI100_DcvUtil::FIRanges[tp.iRangeIdx]);                
                
                for(int testpoint = 0; testpoint < numTestPoints; ++testpoint) {
                    double forceI = (vrfPoints[tp.iRangeIdx][0] - testpoint * ((vrfPoints[tp.iRangeIdx][0] - vrfPoints[tp.iRangeIdx][1]) / (numTestPoints - 1)));
                    if(dcvMode == DCV::checker)
                        forceI = chkPoints[tp.iRangeIdx][testpoint] * forceMultiplier;
#ifdef FI_WORKAROUND                    
                    VI.ForceI(msrPins, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                    VI.ForceV(msrPins, 0);
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay                    
#endif                          

                    VI.ForceI(msrPins, forceI, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                    VI.SetMeasureVRange(msrPins, VI100_DcvUtil::MVRanges[tp.vRangeIdx]);
                    VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif                          
                    if (useStartMeasure) {
                        for(int pin=0; pin<msriPins.GetNumPins(); pin++) {
                            VI.ClearMeasurements(msrPins[pin]);
                            VI.StartMeasure(msrPins[pin], VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVRanges[tp.vRangeIdx], 1, UTL_VOID, samples); 
                            VI.ReadMeasureSamples(msrPins[pin], measureVIData, simM);
                            VP.Pick(measureVIData, 0, 2, pickMeasureVM1D, 0, 1, 1);
                            VP.Pick(measureVIData, 1, 2, pickMeasureIM1D, 0, 1, 1);
                            measureVM1D[SITE_1][pin] = pickMeasureVM1D[SITE_1][0];
                            measureIM1D[SITE_1][pin] = pickMeasureIM1D[SITE_1][0];
                        }
                    }
                    else {
                        VI.MeasureVAverage(msrPins, measureVM1D, simM);
                        VI.MeasureIAverage(msrPins, measureIM1D, simM);
                    }
                    
                    double dummyVar(0.0);
                    double fiOffsetSpec(0.0);
                    double fiGainSpec(0.0);
                    double miOffsetSpec(0.0);
                    double miGainSpec(0.0);

                    double tpFIRangeExpect(forceI);
                    double tpFIRangeLoLim(0);
                    double tpFIRangeHiLim(0);

                    double tpMIRangeExpect(forceI);
                    double tpMIRangeLoLim(0);
                    double tpMIRangeHiLim(0);

                    double tpMIRangeAdjExpect(forceI);
                    double tpMIRangeAdjLoLim(0);
                    double tpMIRangeAdjHiLim(0);

                    if (dcvMode == DCV::verify) {
                      stringstream limitName;
                      limitName << "FIGainSpec";
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                      limitName.str("");
                      limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                      limitName.str("");
                      limitName << "MIGainSpec";
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                      limitName.str("");
                      limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]);
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);

                      tpFIRangeLoLim = forceI - ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);
                      tpFIRangeHiLim = forceI + ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);

                      tpMIRangeLoLim = forceI - ((fabs(forceI) * miGainSpec + miOffsetSpec) * Multiplier) - ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);
                      tpMIRangeHiLim = forceI + ((fabs(forceI) * miGainSpec + miOffsetSpec) * Multiplier) + ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);

                      tpMIRangeAdjLoLim = forceI - ((fabs(forceI) * miGainSpec + miOffsetSpec) * Multiplier);
                      tpMIRangeAdjHiLim = forceI + ((fabs(forceI) * miGainSpec + miOffsetSpec) * Multiplier);

                      if(tp.iRangeIdx == 0 || tp.iRangeIdx == 1) {
                        tpFIRangeLoLim = forceI - ((fabs(forceI) * fiGainSpec + fiOffsetSpec + cme) * Multiplier);
                        tpFIRangeHiLim = forceI + ((fabs(forceI) * fiGainSpec + fiOffsetSpec + cme) * Multiplier);
                        tpMIRangeLoLim = forceI - ((fabs(forceI) * miGainSpec + miOffsetSpec + cme) * Multiplier) - ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);
                        tpMIRangeHiLim = forceI + ((fabs(forceI) * miGainSpec + miOffsetSpec + cme) * Multiplier) + ((fabs(forceI) * fiGainSpec + fiOffsetSpec) * Multiplier);
                        tpMIRangeAdjLoLim = forceI - ((fabs(forceI) * miGainSpec + miOffsetSpec + cme) * Multiplier);
                        tpMIRangeAdjHiLim = forceI + ((fabs(forceI) * miGainSpec + miOffsetSpec + cme) * Multiplier);
                      }
                    } // if verify
                    else { //check
                      double fiTol(0);
                      double miTol(0);
                      stringstream limitName;
                      limitName << "FiTolerance";
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiTol, 0.0, 0.0, 0.0);
                      limitName.str("");
                      limitName << "MiTolerance";
                      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);

                      tpFIRangeLoLim = forceI - (fabs(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) * fiTol);
                      tpFIRangeHiLim = forceI + (fabs(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) * fiTol);
                      
                      tpMIRangeLoLim = forceI - (fabs(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) * miTol);
                      tpMIRangeHiLim = forceI + (fabs(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) * miTol);
                    }

                    int measureDlogId(tp.iRangeIdx * 10000 + 10000 + testpoint * 100 + 100);
                    std::stringstream measureDlogMsg;
                    measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI) << " FI " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[tp.iRangeIdx]) << " Range";

                    std::stringstream measureDlogMsgFV;
                    measureDlogMsgFV << measureDlogMsg.str();
                    measureDlogMsg << " (MV/Res)";                                        
                    
                    if(dcvMode == DCV::verify) {
                        pinCount = 0;
                        FloatS1D actualValue(msriPins.GetNumPins());
                        for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                            actualValue[pinCount] = measureVM1D[SITE_1][pinCount] / realResArray[pinCount];
                            fiError[pinCount] = forceI - actualValue[pinCount];
                            if(verbose) {
                                std::cout << "MV value:" << measureVM1D[SITE_1][pinCount] << std::endl;
                                std::cout << "MI Value:" << measureIM1D[SITE_1] << std::endl;                                
                                std::cout << "Real res value:" << realResArray[pinCount] << std::endl;
                                std::cout << "MV/Res value: " << actualValue[pinCount] << std::endl;
                                std::cout << "Force I value:" << forceI << std::endl;
                                std::cout << "Force I error:" << fiError[pinCount] << std::endl;
                            }
                            if(VI100_DcvUtil::isSim()) {
                                actualValue[pinCount] = tpFIRangeExpect;
                                fiError[pinCount] = 0;
                            }
                        }
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ msriPins,
                            /* FloatS1D  */ actualValue,
                            /* expected  */ tpFIRangeExpect,
                            /* loLim     */ tpFIRangeLoLim,
                            /* hiLim     */ tpFIRangeHiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_AMP,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );
                        tpFIRangeLoLim = -fiOffsetSpec;
                        tpFIRangeHiLim = fiOffsetSpec;
                        measureDlogMsgFV << " -> FI Error (FI - MV/Res)";

                        
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId+1,
                            /* utl_IPinML*/ msriPins,
                            ///* FloatS1D  */ actualValue,
                            /* FloatS1D  */ fiError,
                            /* expected  */ 0,
                            /* loLim     */ tpFIRangeLoLim,
                            /* hiLim     */ tpFIRangeHiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_AMP,
                            /* comment   */ measureDlogMsgFV.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR
                            );

                    }
                    
                    if(VI100_DcvUtil::isSim())
                        measureIM1D[SITE_1] = tpMIRangeExpect;
                        
                    measureDlogMsg.str("");
                    measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                    << " ADC MI " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                    measureDlogId += 10;
                    
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ msriPins,
                        /* FloatS1D  */ measureIM1D[SITE_1],
                        /* expected  */ tpMIRangeExpect,
                        /* loLim     */ tpMIRangeLoLim,
                        /* hiLim     */ tpMIRangeHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ measureDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );

                    if(dcvMode == DCV::verify) {
                        pinCount = 0;
                        measureDlogId += 10;
                        FloatS1D tpMIRangeAdj(msriPins.GetNumPins());
                        for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                            tpMIRangeAdj[pinCount] = measureIM1D[SITE_1][pinCount] - fiError[pinCount];
                            if(VI100_DcvUtil::isSim())
                                tpMIRangeAdj = tpMIRangeAdjExpect;
                        }
                                
                        measureDlogMsg.str("");
                        measureDlogMsg << "TP " << Cosmos::AmperageValue(forceI)
                        << " ADC MI Error Adjusted " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                        measureDlogMsg <<  " (MI - fiError)";

                        testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ msriPins,
                        /* FloatS1D  */ tpMIRangeAdj,
                        /* expected  */ tpMIRangeAdjExpect,
                        /* loLim     */ tpMIRangeAdjLoLim,
                        /* hiLim     */ tpMIRangeAdjHiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ measureDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
                    }

                }
                VI.ForceI(msrPins, 0.0, VI100_DcvUtil::FIRanges[tp.iRangeIdx]);
                Cosmos::MicroSecDelay::wait(3000);//3ms delay                                
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                VI100_DcvUtil::SafeMode(msriPins);
                VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::DISCONNECT);
            }
        }
        VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
    }
    if (dcvMode == DCV::calibrate){
        // Write calData to Hw
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.fi.writeDataToHw(hwc);
                calData.adc.mi.writeDataToHw(hwc);
            }
        }
    }
    VI.Initialize(viAPins);
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentMeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
