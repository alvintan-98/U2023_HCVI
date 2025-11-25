/*************************************************************************\
* (c) Copyright 2021-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_CurrentClampsCal.cpp
//
// Purpose:
// Current Clamps calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_CurrentClampsCal.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"             // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using LTXC::VI100_SUP_LIB::ClampsI;

// ---------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus VI100_CurrentClampsCal::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    bool testPassed = true;
    int dcvMode = 0;
    int samples = 0;
    double selectIRange = 0.0;
    double selectBw = 5000;
    
    struct iClampStruct
    {
        double resistor;
        double iRange;
        int iRangeIdx;
        double calFVRange;
        double calFV;
        double calIClamp90;
        double calIClamp10;
        
        // Constructor
        iClampStruct(
            double resistor,
            double iRange,
            int iRangeIdx,
            double calFVRange,
            double calFV,
            double calIClamp90,
            double calIClamp10) :
        resistor(resistor),
        iRange(iRange),
        iRangeIdx(iRangeIdx),
        calFVRange(calFVRange),
        calFV(calFV),
        calIClamp90(calIClamp90),
        calIClamp10(calIClamp10)
        {} 
    };
    
    std::vector<iClampStruct> iClampStructs = {
        //resistor            iRange           iRangeIdx          calFVRange     calFV    calIClamp90  calIClamp10
        //---------     --------------------   ---------   ------------------- ---------  -----------  -----------
        {     1e6,     VI100_DcvUtil::r500nA,         0,   VI100_DcvUtil::r2p5V,     0.5,       450e-9,      50e-9},
        {   100e3,       VI100_DcvUtil::r5uA,         1,   VI100_DcvUtil::r2p5V,     0.5,       4.5e-6,     0.5e-6},
        {    10e3,      VI100_DcvUtil::r50uA,         2,   VI100_DcvUtil::r2p5V,     0.5,        45e-6,       5e-6},
        {     1e3,     VI100_DcvUtil::r500uA,         3,   VI100_DcvUtil::r2p5V,     0.5,       450e-6,      50e-6},
        {     100,       VI100_DcvUtil::r5mA,         4,   VI100_DcvUtil::r2p5V,     0.5,       4.5e-3,     0.5e-3},
        {      10,      VI100_DcvUtil::r50mA,         5,   VI100_DcvUtil::r2p5V,     0.5,        45e-3,       5e-3},
        {       1,     VI100_DcvUtil::r500mA,         6,   VI100_DcvUtil::r2p5V,     0.5,       450e-3,      50e-3},
    };
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectIRange);
    DiagSupportLib::GetCharParameter("SelectBw", selectBw);
    DiagSupportLib::GetCharParameter("Samples", samples);
    
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
        
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.dac.iClampSrc.writeDefaultsToHw(hwc);
                calData.dac.iClampSnk.writeDefaultsToHw(hwc);
            }
        }
    }
    
    //Initialize the VI100
    // TODO: VI.Initialize() not ready yet
    //VI.Initialize(viAPins);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetBandwidth(viAPins, selectBw);    

    for(auto tp : iClampStructs) {
        if((selectIRange != 0) && (tp.iRange != selectIRange))
            continue;
        for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
            PinML msrPins;
            utl_IPinML msriPins;
            VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, msrPins, msriPins, pin);
            if(msrPins.GetNumPins() == 0)
                continue;
            VI100_DcvUtil::SafeMode(msrPins);                
            VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            
            FloatM1D measureI(msriPins.GetNumPins());
            FloatS2D measureIClampValue(msriPins.GetNumPins(), 4, 0.0);// 4 is positive side value(90%, 10%) and negative side value(90%, 10%)
            FloatM simM = (float) tp.calIClamp90;
            double loLim  = 0.0;
            double hiLim  = 0.0;
            double gainLoLim = 0.0;
            double gainHiLim = 0.0;
            double offsetLoLim = 0.0;
            double offsetHiLim = 0.0;
            double iClampOffsetSpec = 0.0;
            double iClampGainSpec = 0.0;
            stringstream limitName;
            limitName << "IClampOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp.iRange);
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), iClampOffsetSpec, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "IClampGainSpec";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), iClampGainSpec, gainLoLim, gainHiLim, 0.0, 0.0, 0.0);
            
            VI.SetMeasureSamples(msrPins, samples);
            //VI.SetMeasureIRange(msrPins, tp.iRange);
            for(int clampHL = 0; clampHL < 2; ++clampHL) {//0: -90% +90%, 1:-10% +10%
                double iClamp(0.0);
                double expectVal(0.0);
                if(clampHL == 0)
                    iClamp = tp.calIClamp90;
                else
                    iClamp = tp.calIClamp10;

                double posClamp = ClampsI::GetUnadjustedClampImax(iClamp, tp.iRange);
                double negClamp = ClampsI::GetUnadjustedClampImin(-iClamp, tp.iRange);
                //std::cout << "Unadjusted Pos Clamp Val: " << posClamp << std::endl;
                //std::cout << "Unadjusted Neg Clamp Val: " << negClamp << std::endl;
                //VI.SetClampsI(msrPins, posClamp, negClamp);
                //VI.SetClampsI(msrPins, iClamp, -iClamp);   
                // Need to FV 0 at requested IRange before forcing a voltage
                // to reduce glitches
                VI.Force(msrPins, VI_FORCE_V, 0, tp.calFVRange, tp.iRange, posClamp, negClamp, UTL_VOID);           
                VI.Force(msrPins, VI_FORCE_V, -tp.calFV, tp.calFVRange, tp.iRange, posClamp, negClamp, UTL_VOID);           
                VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.MeasureIAverage(msrPins, measureI, simM);
                
                if(VI100_DcvUtil::isSim())
                    measureI[SITE_1] = -iClamp;
                for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx) {
                    measureIClampValue[pinIdx][clampHL * 2] = measureI[SITE_1][pinIdx];
                }

                std::stringstream DlogMsg;
                DlogMsg << "IClamp " << std::setprecision(3) << Cosmos::AmperageValue(-iClamp) << ": Force " 
                << -tp.calFV << "V MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iRange) << " Range";

                loLim = -iClamp - (iClamp * iClampGainSpec + iClampOffsetSpec);
                hiLim = -iClamp + (iClamp * iClampGainSpec + iClampOffsetSpec);
                expectVal = -iClamp;
                int measureIDlogId(tp.iRangeIdx * 10000 + 10000 + clampHL * 1000 + 1000 + 10);
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureIDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureI[SITE_1],
                    /* expected  */ expectVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ DlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);            
                VI.ForceV(msrPins, tp.calFV, tp.calFVRange);
                VI.Gate(msrPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.MeasureIAverage(msrPins, measureI, simM);
                
                if(VI100_DcvUtil::isSim())
                    measureI[SITE_1] = iClamp;
                for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx) {
                    measureIClampValue[pinIdx][clampHL * 2 + 1] = measureI[SITE_1][pinIdx];
                }

                DlogMsg.str("");
                DlogMsg << "IClamp " << std::setprecision(3) << Cosmos::AmperageValue(iClamp) << ": Force " 
                << tp.calFV << "V MI " << std::setprecision(2) << Cosmos::AmperageValue(tp.iRange) << " Range";

                loLim = iClamp - (iClamp * iClampGainSpec + iClampOffsetSpec);
                hiLim = iClamp + (iClamp * iClampGainSpec + iClampOffsetSpec);
                expectVal = iClamp;
                measureIDlogId += 10;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureIDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureI[SITE_1],
                    /* expected  */ expectVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ DlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                VI.Gate(msrPins, VI_GATE_OFF_LOZ);            
            }
            VI.SetClampsI(msrPins, 500e-9, -500e-9);
            VI.SetMeasureIRange(msrPins, 500e-9); 
            int pinIdx(0);
            for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                //measureIClampValue[pinIdx][0] - negative 90%
                //measureIClampValue[pinIdx][1] - positive 90%
                //measureIClampValue[pinIdx][2] - negative 10%
                //measureIClampValue[pinIdx][3] - positive 10%
                double iClampGainSrc = (tp.calIClamp90 - tp.calIClamp10) / (measureIClampValue[pinIdx][1] - measureIClampValue[pinIdx][3]);
                double iClampGainSnk = (-(tp.calIClamp90 - tp.calIClamp10)) / (measureIClampValue[pinIdx][0] - measureIClampValue[pinIdx][2]);
                double iClampOffsetSrc = tp.calIClamp90 - iClampGainSrc * measureIClampValue[pinIdx][1];
                double iClampOffsetSnk = -tp.calIClamp90 - iClampGainSnk * measureIClampValue[pinIdx][0];
                // Negative clamp coeffs need to be sign inverted
                iClampOffsetSnk *= -1;
                int gainIClampDlogId(tp.iRangeIdx * 10000 + 10000 + 10);
                
                stringstream limitName;
                double vexpect = 0.0;
                
                vexpect = 1.0;
                std::stringstream gainDlogMsg;
                gainDlogMsg << "IClamp Src Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                std::stringstream offsetDlogMsg;
                offsetDlogMsg << "IClamp Src Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                bool iClampTestPosPassed = true;
                bool iClampTestNegPassed = true;
                //Positive Gain
                iClampTestPosPassed &= GenericDlog::DLog(
                    /* testID   */ gainIClampDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ iClampGainSrc,
                    /* expected */ vexpect,
                    /* loLim    */ gainLoLim,
                    /* hiLim    */ gainHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_GAIN,
                    /* comment  */ gainDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                gainIClampDlogId += 10;
                //Negative Gain
                gainDlogMsg.str("");
                gainDlogMsg << "IClamp Snk Gain " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                iClampTestNegPassed &= GenericDlog::DLog(
                    /* testID   */ gainIClampDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ iClampGainSnk,
                    /* expected */ vexpect,
                    /* loLim    */ gainLoLim,
                    /* hiLim    */ gainHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_GAIN,
                    /* comment  */ gainDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                int offsetIClampDlog(gainIClampDlogId + 10);
                vexpect = 0.0;
                //Positive Offset
                iClampTestPosPassed &= GenericDlog::DLog(
                    /* testID   */ offsetIClampDlog,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ iClampOffsetSrc,
                    /* expected */ vexpect,
                    /* loLim    */ offsetLoLim,
                    /* hiLim    */ offsetHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ offsetDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                offsetIClampDlog += 10;
                //Negative Offset
                offsetDlogMsg.str("");
                offsetDlogMsg << "IClamp Snk Offset " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[tp.iRangeIdx]) << " Range";
                iClampTestNegPassed &= GenericDlog::DLog(
                    /* testID   */ offsetIClampDlog,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ iClampOffsetSnk,
                    /* expected */ vexpect,
                    /* loLim    */ offsetLoLim,
                    /* hiLim    */ offsetHiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ offsetDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                std::vector<double> coeffs1D;
                coeffs1D.clear();
                coeffs1D.push_back(iClampOffsetSrc);
                coeffs1D.push_back(iClampGainSrc);
                
                Cosmos::ConstArrayOfDouble srcCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                //write gain and offset into register     
                if(iClampTestPosPassed)
                    calData.dac.iClampSrc.accessElement()[tp.iRangeIdx][chan-1].setDArray(srcCoeffs);
                
                coeffs1D.clear();
                coeffs1D.push_back(iClampOffsetSnk);
                coeffs1D.push_back(iClampGainSnk);
                
                Cosmos::ConstArrayOfDouble negCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                if(iClampTestNegPassed)
                    calData.dac.iClampSnk.accessElement()[tp.iRangeIdx][chan-1].setDArray(negCoeffs);
            }
            VI100_DcvUtil::ConnectVI100CalResistor(msriPins, tp.resistor, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        }
    }
    // Write calData to Hw
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            Core::HWContext::ResourcePusher push(hwc, (*sItr));
            calData.dac.iClampSrc.writeDataToHw(hwc);
            calData.dac.iClampSnk.writeDataToHw(hwc);
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_CurrentClampsCal::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
