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
// Module: VI100_Rail.cpp
//
// Purpose:
// Rail calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_Rail.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"             // for VI100_ck_Registry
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
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus VI100_Rail::Execute(const utl_IPinML& iPins)
{
    double const calPoints[4] = { 0.8, 36.8, -37.5,  -1.5 };
    double const vrfPoints[4] = { 0.0, 45.0, -45.0,   0.0 };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    bool testPassed = true;
    int dcvMode = 0;
    int samples = 0;
    int verbose = 0;
    double selectBw = 0.0;
    int numTestPoints(5);
    bool doPlots(false);
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectBw", selectBw);
    DiagSupportLib::GetCharParameter("Samples", samples);
    if(dcvMode == DCV::calibrate)
        DiagSupportLib::GetCharParameter("Verbose", verbose); 
    if(dcvMode == DCV::verify) {
        DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);// numTestPoints default is 5
        DiagSupportLib::GetCharParameter("PlotData", doPlots);
    }
    
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
        
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
    
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.rail.railPos.writeDefaultsToHw(hwc);
                calData.rail.railNeg.writeDefaultsToHw(hwc);
            }
        }
    }
    
    //Initialize the VI100
    VI.Initialize(viAPins);
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI.SetBandwidth(viAPins, selectBw);
    VI.SetMeasureSamples(viAPins, samples);

    PinML bankPins;
    utl_IPinML bankiPins;
    VI100_DcvUtil::GetOnePinPerBank(viAiPins, bankPins, bankiPins);
    int numOfPins = bankPins.GetNumPins();
    int pinCountPos(0);
    int pinCountNeg(0);
    FloatS2D railPosErrorPlot(numOfPins+3, numTestPoints);
    FloatS1D recordRailPosSlot(numOfPins);
    FloatS1D recordRailPosChan(numOfPins);
    FloatS2D railNegErrorPlot(numOfPins+3, numTestPoints);
    FloatS1D recordRailNegSlot(numOfPins);
    FloatS1D recordRailNegChan(numOfPins);
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
        PinML msrPins;
        utl_IPinML msriPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(bankiPins, msrPins, msriPins, pin);
        if(msrPins.GetNumPins() == 0)
            continue;
        VI100_DcvUtil::SafeMode(msrPins);
        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
        
        FloatM1D measureV(msriPins.GetNumPins());
        FloatS2D measureVCalaulation(msriPins.GetNumPins(), 4, 0.0);// 4 is positive side value(min, max) and negative side value(min, max)
        FloatM simM = 0.0;
        double loLim  = 0.0;
        double hiLim  = 0.0;
        if (dcvMode == DCV::calibrate) {
            for(int posNeg = 0; posNeg < 2; ++posNeg) {//0: pos min, max 1: neg min, max
                double expectRailVal(calPoints[posNeg * 2]);
                double expectMeasVal(0.0);
                int wData(0);
                double posRailV(0.0);
                double negRailV(0.0);
                double vClampMax(0.0);
                double vClampMin(0.0);
                double multiplyValue(0.0);
                
                // Connect Channel in VM Mode, but disconnect DUT connections
                VI.EnableAutomaticRails(msrPins);
                VI.SetMeasureVRange(msrPins, 2.5);
                VI.SetClampsV(msrPins, 2.5, -2.5);
                VI.Connect(msrPins, VI_TO_DUT, VI_MODE_VM);
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);

                // Connect analog mux used for Xadc measurements to the cal bus
                for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    // Stick the xadc mux output to ground so there is no
                    // voltage when closing the Reed Relay
                    wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
                    reg.write(XADC_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);

                    wData = RAIL_CSR_RAIL_CAL_EN_WE | RAIL_CSR_RAIL_CAL_EN;
                    reg.write(RAIL_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);
                }
                if(posNeg == 0) {// positive rail
                    posRailV = expectRailVal;
                    negRailV = -10.0;
                    wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = 26.5;
                    vClampMax = expectRailVal;
                    if(vClampMax >= 2.5)
                        vClampMax = 2.5;
                    vClampMin = -2.5;
                    expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadPos;
                }
                else {// negative rail
                    posRailV = 10.0;
                    negRailV = expectRailVal;
                    wData =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4 + 24) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = -25.5;
                    vClampMax = 2.5;
                    vClampMin = expectRailVal;
                    if(vClampMin <= -2.5)
                        vClampMin = -2.5;
                    expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadNeg;
                }
                // Select the appropriate bank from the Xadc
                for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(XADC_CSR, wData);
                }

                VI.SetClampsV(msrPins, vClampMax, vClampMin);                
                VI.SetRailsV(msrPins, posRailV, negRailV);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.MeasureVAverage(msrPins, measureV, simM);
                measureV[SITE_1] *= multiplyValue;
                if(VI100_DcvUtil::isSim())
                    measureV[SITE_1] = expectMeasVal;
                for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx) {
                    measureVCalaulation[pinIdx][posNeg * 2] = measureV[SITE_1][pinIdx];
                }
    
                std::stringstream DlogMsg;
                DlogMsg << "Rail Value: "  << expectMeasVal << "V ADC MV";
    
                if(expectMeasVal > 0) {
                    loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.01 + 0.5);
                    hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.01 + 0.5);
                }
                else {
                    loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.01 + 1.0);
                    hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.01 + 1.0);
                }
                int measureIDlogId(posNeg * 1000 + 1000 + 10);
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureIDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureV[SITE_1],
                    /* expected  */ expectMeasVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ DlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                
                VI.EnableAutomaticRails(msrPins);//This is for the clamp setting.(line 232)
                expectRailVal = calPoints[posNeg * 2 + 1];
                if(posNeg == 0) {
                    posRailV = expectRailVal;
                    vClampMax = expectRailVal;
                    if(vClampMax >= 2.5)
                        vClampMax = 2.5;
                    expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadPos;
                }
                else {
                    negRailV = expectRailVal;
                    vClampMin = expectRailVal;
                    if(vClampMin <= -2.5)
                        vClampMin = -2.5;
                    expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadNeg;
                }
                VI.SetClampsV(msrPins, vClampMax, vClampMin);
                VI.SetRailsV(msrPins, posRailV, negRailV);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                VI.MeasureVAverage(msrPins, measureV, simM);
                measureV[SITE_1] *= multiplyValue;
                if(VI100_DcvUtil::isSim())
                    measureV[SITE_1] = expectMeasVal;
                for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx) {
                    measureVCalaulation[pinIdx][posNeg * 2 + 1] = measureV[SITE_1][pinIdx];
                }
    
                DlogMsg.str("");
                DlogMsg << "Rail Value: "  << expectMeasVal << "V ADC MV";
    
                if(expectMeasVal > 0) {
                    loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.01 + 0.5);
                    hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.01 + 0.5);
                }
                else {
                    loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.01 + 1.0);
                    hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.01 + 1.0);
                }
                measureIDlogId += 10;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureIDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureV[SITE_1],
                    /* expected  */ expectMeasVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ DlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );
                VI.SetClampsV(msrPins, 0.0, 0.0);
                VI.SetRailsV(msrPins, 1.5, -1.5);
                // Disconnect analog mix from the calbus
                for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    // Stick the xadc mux output to ground so there is no
                    // voltage when opening the Reed Relay
                    wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
                    reg.write(XADC_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);
                    
                    wData = RAIL_CSR_RAIL_CAL_EN_WE;
                    reg.write(RAIL_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);
                    
                    // Reset Mux override
                    wData = XADC_CSR_DBG_AMUX_WE;
                    reg.write(XADC_CSR, wData);
                }
                VI.Disconnect(msrPins);
            }
            VI100_DcvUtil::SafeMode(msrPins);                                            
            VI.Gate(msrPins, VI_GATE_OFF_LOZ);            
            int pinIdx(0);
            for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                //measureVCalaulation[pinIdx][0] - positive min
                //measureVCalaulation[pinIdx][1] - positive max
                //measureVCalaulation[pinIdx][2] - negative min
                //measureVCalaulation[pinIdx][3] - negative max
                double posRailGain = ((calPoints[1] + VI100_DcvUtil::railOverheadPos) - (calPoints[0] + VI100_DcvUtil::railOverheadPos)) / (measureVCalaulation[pinIdx][1] - measureVCalaulation[pinIdx][0]);
                double negRailGain = ((calPoints[3] + VI100_DcvUtil::railOverheadNeg) - (calPoints[2] + VI100_DcvUtil::railOverheadNeg)) / (measureVCalaulation[pinIdx][3] - measureVCalaulation[pinIdx][2]);
                double posRailOffset = (calPoints[0] + VI100_DcvUtil::railOverheadPos) - posRailGain * measureVCalaulation[pinIdx][0];
                double negRailOffset = (calPoints[3] + VI100_DcvUtil::railOverheadNeg) - negRailGain * measureVCalaulation[pinIdx][3];
                
                if(verbose > 0) {
                    std::cout << "Positive Rail:" << std::endl;
                    std::cout << "calPoint1: " << (calPoints[1] + VI100_DcvUtil::railOverheadPos) << std::endl;
                    std::cout << "calPoint0: " << (calPoints[0] + VI100_DcvUtil::railOverheadPos) << std::endl;
                    std::cout << "adcMV1: " << measureVCalaulation[pinIdx][1] << std::endl;
                    std::cout << "adcMV0: " << measureVCalaulation[pinIdx][0] << std::endl;
                    
                    std::cout << "Negative Rail:" << std::endl;
                    std::cout << "calPoint3: " << (calPoints[3] + VI100_DcvUtil::railOverheadNeg) << std::endl;
                    std::cout << "calPoint2: " << (calPoints[2] + VI100_DcvUtil::railOverheadNeg) << std::endl;
                    std::cout << "adcMV3: " << measureVCalaulation[pinIdx][3] << std::endl;
                    std::cout << "adcMV2: " << measureVCalaulation[pinIdx][2] << std::endl;
                }
                int railGainOffsetDlogId(10);
                
                stringstream limitName;
                double vexpect = 0.0;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                
                limitName.str("");
                limitName << "rail_cal_gain";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                std::stringstream gainDlogMsg;
                gainDlogMsg << "Positive Rail Gain";
                std::stringstream offsetDlogMsg;
                offsetDlogMsg << "Positive Rail Offset";
                bool posRailCalPassed = true;
                bool negRailCalPassed = true;
                //Positive Rail Gain
                posRailCalPassed &= GenericDlog::DLog(
                    /* testID   */ railGainOffsetDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ posRailGain,
                    /* expected */ vexpect,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_GAIN,
                    /* comment  */ gainDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                railGainOffsetDlogId += 10;
                limitName.str("");
                limitName << "rail_cal_offset_pos";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                //Positive Rail Offset
                posRailCalPassed &= GenericDlog::DLog(
                    /* testID   */ railGainOffsetDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ posRailOffset,
                    /* expected */ vexpect,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ offsetDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                railGainOffsetDlogId += 10;
                limitName.str("");
                limitName << "rail_cal_gain";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                gainDlogMsg.str("");
                gainDlogMsg << "Negative Rail Gain";
                offsetDlogMsg.str("");
                offsetDlogMsg << "Negative Rail Offset";
                //Negative Rail Gain
                negRailCalPassed &= GenericDlog::DLog(
                    /* testID   */ railGainOffsetDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ negRailGain,
                    /* expected */ vexpect,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_GAIN,
                    /* comment  */ gainDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                railGainOffsetDlogId += 10;
                limitName.str("");
                limitName << "rail_cal_offset_neg";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                //Negative Rail Offset
                negRailCalPassed &= GenericDlog::DLog(
                    /* testID   */ railGainOffsetDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ negRailOffset,
                    /* expected */ vexpect,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ offsetDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                posRailGain = -1 * fabs(posRailGain);//Gain must be stored into the FW as a negative value
                negRailGain = -1 * fabs(negRailGain);//Gain must be stored into the FW as a negative value
                //posRailOffset = -1 * posRailOffset;
                //negRailOffset = -1 * negRailOffset;
                
                std::vector<double> coeffs1D;
                coeffs1D.clear();
                coeffs1D.push_back(posRailOffset);
                coeffs1D.push_back(posRailGain);
                
                Cosmos::ConstArrayOfDouble posRailCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                //write gain and offset into register     
                if(posRailCalPassed)
                    calData.rail.railPos.accessElement()[(chan-1)/4].setDArray(posRailCoeffs);
                
                coeffs1D.clear();
                coeffs1D.push_back(negRailOffset);
                coeffs1D.push_back(negRailGain);
                
                Cosmos::ConstArrayOfDouble negRailCoeffs(&coeffs1D[0], coeffs1D.size(), false);
                if(negRailCalPassed)
                    calData.rail.railNeg.accessElement()[(chan-1)/4].setDArray(negRailCoeffs);
            }
        }
        else {
            for(int posNeg = 0; posNeg < 2; ++posNeg) {//0: pos min, max 1: neg min, max
                // Connect Channel in VM mode, but disconnect DUT connections
                VI.EnableAutomaticRails(msrPins);//This is for the clamp setting
                VI.SetMeasureVRange(msrPins, 5.0);
                VI.SetClampsV(msrPins, 5.0, -5.0);
                VI.Connect(msrPins, VI_TO_DUT, VI_MODE_VM);
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                
                int wData(0);
                if(posNeg == 0)
                    wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                else
                    wData =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4 + 24) << XADC_CSR_DBG_AMUX_OFFSET);
                for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    // Stick the xadc mux output to ground so there is no
                    // voltage when closing the Reed Relay
                    reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
                    Cosmos::MicroSecDelay::wait(150);

                    reg.write(RAIL_CSR, RAIL_CSR_RAIL_CAL_EN_WE | RAIL_CSR_RAIL_CAL_EN);
                    Cosmos::MicroSecDelay::wait(150);
                    reg.write(XADC_CSR, wData);
                }
                for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
                    double expectRailVal(0.0);
                    double expectMeasVal(0.0);
                    double posRailV(0.0);
                    double negRailV(0.0);
                    double vClampMax(0.0);
                    double vClampMin(0.0);
                    double multiplyValue(0.0);
                    stringstream limitName;
                    double railGainSpec(0.0);
                    double railOffsetSpec(0.0);
                    double dummyVar(0.0);
                    VI.EnableAutomaticRails(msrPins);//This is for the clamp setting.(line 424)
                    VI.SetMeasureVRange(msrPins, 5.0);
                    if(posNeg == 0) {// positive rail
                        expectRailVal = vrfPoints[0] + testPoint * ((vrfPoints[1] - vrfPoints[0]) / (numTestPoints - 1));
                        posRailV = expectRailVal;
                        negRailV = -5.0;
                        //wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                        multiplyValue = 26.5;
                        vClampMax = expectRailVal;
                        if(vClampMax > 5.0)
                            vClampMax = 5.0;
                        vClampMin = negRailV;
                        limitName.str("");
                        limitName << "Rail_Pos_GainSpec";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, railGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "Rail_Pos_OffsetSpec";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, railOffsetSpec, 0.0, 0.0, 0.0);
                        expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadPos;
                    }
                    else {// negative rail
                        expectRailVal = vrfPoints[3] - testPoint * ((vrfPoints[3] - vrfPoints[2]) / (numTestPoints - 1));
                        posRailV = 5.0;
                        negRailV = expectRailVal;
                        //wData =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((pin / 4 + 24) << XADC_CSR_DBG_AMUX_OFFSET);
                        multiplyValue = -25.5;
                        vClampMax = posRailV;
                        vClampMin = expectRailVal;
                        if(vClampMin < -5.0)
                            vClampMin = -5.0;
                        limitName.str("");
                        limitName << "Rail_Neg_GainSpec";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, railGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "Rail_Neg_OffsetSpec";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, railOffsetSpec, 0.0, 0.0, 0.0);
                        expectMeasVal = expectRailVal + VI100_DcvUtil::railOverheadNeg;
                    }
                    //spec
                    int min = 0;
                    int typ = 1;
                    int max = 2;
                    double vREF_0V15[3] = {0.152835371, 0.15283843, 0.152841485};
                    double DAC_Gain[3] = {-0.005, 0, 0.005};
                    double DAC_Offset[3] = {-0.0015, 0, 0.0015};
                    double DAC_OPA_U68_0p5x[3] = {-0.025, 0, 0.025};
                    double DAC_OPA_U68_2x[3] = {-0.025, 0, 0.025};
                    
                    double vfbPos[3] = {0.799, 0.8, 0.801};
                    double r6[3] = {52286.925, 52300.0, 52313.075};
                    double r7[3] = {1819.545, 1820, 1820.455};
                    double r8[3] = {1959.51, 1960, 1960.49};
                    double railDivider[3] = {0.99975, 0, 1.00025};
                    double vOutSet(expectMeasVal);
                    double dacTyp(0.0);
                    double dacMin(0.0);
                    double dacMax(0.0);
                    double loLim(0.0);
                    double hiLim(0.0);
                    
                    if(posNeg == 0) {
                        dacTyp = -(vOutSet-((1+r6[typ]/r7[typ]+r6[typ]/r8[typ])*vfbPos[typ]+r6[typ]/r8[typ]*vREF_0V15[typ]))/(r6[typ]/r8[typ]);
                        dacMin = (dacTyp*(1+DAC_Gain[min]/100)+DAC_Offset[min])*(1+DAC_OPA_U68_0p5x[min]/100)/((1+DAC_OPA_U68_0p5x[min]/100)+(1-DAC_OPA_U68_0p5x[min]/100))*2*(1+DAC_OPA_U68_2x[min]/100)/(1+DAC_OPA_U68_2x[max]/100);
                        dacMax = (dacTyp*(1+DAC_Gain[max]/100)+DAC_Offset[max])*(1+DAC_OPA_U68_0p5x[max]/100)/((1+DAC_OPA_U68_0p5x[max]/100)+(1-DAC_OPA_U68_0p5x[max]/100))*2*(1+DAC_OPA_U68_2x[max]/100)/(1+DAC_OPA_U68_2x[min]/100);
                        double vsPosMin = (r6[min]/r7[max]+r6[min]/r8[max]+1)*vfbPos[min]-r6[max]/r8[min]*dacMin+r6[min]/r8[max]*vREF_0V15[min];
                        double vsPosMax = (r6[max]/r7[min]+r6[max]/r8[min]+1)*vfbPos[max]-r6[min]/r8[max]*dacMax+r6[max]/r8[min]*vREF_0V15[max];
                        vsPosMin = vsPosMin * railDivider[min] / railDivider[max];
                        vsPosMax = vsPosMax * railDivider[max] / railDivider[min];
                        //double vbstPosMin = vsPosMin+10.8;
                        //double vbstPosMax = vsPosMax+13.2;
                        
                        loLim = vsPosMin;
                        hiLim = vsPosMax;
                    }
                    
                    double vfbNeg[3] = {0.799, 0.8, 0.801};
                    double r21[3] = {8657.835, 8660, 8662.165};
                    double r22[3] = {522869.25, 523000, 523130.75};
                    double r652[3] = {9997.5, 10000, 10002.5};
                    double r505[3] = {30092.475, 30100, 30107.525};
                    double r518[3] = {4997.75025, 4999, 5000.24975};
                    if(posNeg == 1) {
                        dacTyp = (vOutSet+((r22[typ]/r21[typ]+1)*vfbNeg[typ]))/((r22[typ]*r518[typ])/(r652[typ]*r505[typ])+r22[typ]/r505[typ]);
                        dacMin = dacTyp*(1+DAC_Gain[min]/100)+DAC_Offset[min];
                        dacMax = dacTyp*(1+DAC_Gain[max]/100)+DAC_Offset[max];
                        double vsNegMin = (-r22[max]/r21[min]-1)*vfbNeg[max]+(((r22[min]*r518[min])/(r652[max]*r505[max]))+(r22[min]/r505[max]))*dacMin;
                        double vsNegMax = (-r22[min]/r21[max]-1)*vfbNeg[min]+(((r22[max]*r518[max])/(r652[min]*r505[min]))+(r22[max]/r505[min]))*dacMax;
                        vsNegMin = vsNegMin * railDivider[max] / railDivider[min];
                        vsNegMax = vsNegMax * railDivider[min] / railDivider[max];
                        //double vbstNegMin = vsNegMin-13.2;
                        //double vbstNegMax = vsNegMax-10.8;
                        
                        loLim = vsNegMin;
                        hiLim = vsNegMax;
                    }
                    VI.SetClampsV(msrPins, vClampMax, vClampMin);
                    VI.SetRailsV(msrPins, posRailV, negRailV);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    VI.MeasureVAverage(msrPins, measureV, simM);
                    measureV[SITE_1] *= multiplyValue;
                    if(VI100_DcvUtil::isSim())
                        measureV[SITE_1] = expectMeasVal;
                    for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); ++pinIdx) {
                        measureVCalaulation[pinIdx][posNeg * 2] = measureV[SITE_1][pinIdx];
                    }
        
                    std::stringstream DlogMsg;
                    DlogMsg << "Rail Value: "  << expectMeasVal << "V ADC MV";

                    if (doPlots) {
                        if(posNeg == 0) {
                            railPosErrorPlot[1][testPoint] = expectMeasVal - loLim;
                            railPosErrorPlot[2][testPoint] = expectMeasVal - hiLim;
                            int dataIdx(0);
                            for(utl_IPinMLIter pinIter = msriPins.Begin(); !pinIter.End(); ++pinIter, ++dataIdx) {
                                int slot = (*pinIter).GetBoardSlot();
                                int chan = (*pinIter).GetBoardChannel() + 1;
                                railPosErrorPlot[pinCountPos+dataIdx+3][testPoint] = expectMeasVal - measureV[SITE_1][dataIdx];
                                if(testPoint == (numTestPoints-1)) {
                                    recordRailPosSlot[pinCountPos+dataIdx] = slot;
                                    recordRailPosChan[pinCountPos+dataIdx] = chan;
                                }
                            }
                            // Program X-Axis
                            railPosErrorPlot[0][testPoint] = expectMeasVal;
                            if(testPoint == (numTestPoints-1))
                                pinCountPos += msriPins.GetNumPins();
                        }
                        else {
                            railNegErrorPlot[1][testPoint] = expectMeasVal - loLim;
                            railNegErrorPlot[2][testPoint] = expectMeasVal - hiLim;
                            int dataIdx(0);
                            for(utl_IPinMLIter pinIter = msriPins.Begin(); !pinIter.End(); ++pinIter, ++dataIdx) {
                                int slot = (*pinIter).GetBoardSlot();
                                int chan = (*pinIter).GetBoardChannel() + 1;
                                railNegErrorPlot[pinCountNeg+dataIdx+3][testPoint] = expectMeasVal - measureV[SITE_1][dataIdx];
                                if(testPoint == (numTestPoints-1)) {
                                    recordRailNegSlot[pinCountNeg+dataIdx] = slot;
                                    recordRailNegChan[pinCountNeg+dataIdx] = chan;
                                }
                            }
                            // Program X-Axis
                            railNegErrorPlot[0][testPoint] = expectMeasVal;
                            if(testPoint == (numTestPoints-1))
                                pinCountNeg += msriPins.GetNumPins();
                        }
                    } //doPlots
                    
                    if(expectMeasVal > 0) {
                        loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.002 + 0.05);
                        hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.002 + 0.05);
                    }
                    else {
                        loLim = expectMeasVal - (MATH.Abs(expectMeasVal) * 0.002 + 0.07);
                        hiLim = expectMeasVal + (MATH.Abs(expectMeasVal) * 0.002 + 0.07);
                    }
                    int measureIDlogId(posNeg * 1000 + 1000 + 10 + testPoint);
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureIDlogId,
                        /* utl_IPinML*/ msriPins,
                        /* FloatS1D  */ measureV[SITE_1],
                        /* expected  */ expectMeasVal,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
                    
                    //VI.SetClampsV(msrPins, 0.0, 0.0);
                    //VI.SetRailsV(msrPins, 1.5, -1.5);
                    //for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    //    reg.setResource(*segItr);
                    //    wData = RAIL_CSR_RAIL_CAL_EN_WE;
                    //    reg.write(RAIL_CSR, wData);
                    //    // Reset Mux override
                    //    wData = XADC_CSR_DBG_AMUX_WE;
                    //    reg.write(XADC_CSR, wData);
                    //}
                    //VI.Disconnect(msrPins);
                }
                VI.SetClampsV(msrPins, 0.0, 0.0);
                VI.SetRailsV(msrPins, 1.5, -1.5);
                for (Core::SegmentRsrcIter segItr(msriPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    // Stick the xadc mux output to ground so there is no
                    // voltage when opening the Reed Relay
                    reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
                    Cosmos::MicroSecDelay::wait(150);

                    wData = RAIL_CSR_RAIL_CAL_EN_WE;
                    reg.write(RAIL_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);
                    // Reset Mux override
                    wData = XADC_CSR_DBG_AMUX_WE;
                    reg.write(XADC_CSR, wData);
                }
                VI.Disconnect(msrPins);
            }
            VI100_DcvUtil::SafeMode(msrPins);                                            
            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
        }
        VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
    }
    if (doPlots) {
        // Actually plot the data
#if 0
        const Core::Resource gRsrc(viAiPins.GetFilteredTesterBusResource());
        int slot = gRsrc.getFirstResourceItem().getSlotId();
        // Get VI100 SN
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            if (verbose) std::cout << "VI100 Info: " << (*instr) << std::endl;
        }
        else {
            std::cout << "Error: VI100 Not Found on slot " << slot 
            << ". The correct SN will not be appended to the filenames" << std::endl;
        }
#endif
        std::string chanNum;
        StringS1D headers(numOfPins+3);
        headers[0] = "Rail (V)";
        headers[1] = "LoLim";
        headers[2] = "HiLim";

        //int chanOffset(3);
        for(int posNeg = 0; posNeg < 2; posNeg++) {
            int chanOffset(3);
            std::stringstream outFileName;
            if(posNeg == 0) {
                for (int pinIdx = 0; pinIdx < recordRailPosSlot.GetSize(); ++pinIdx, ++chanOffset) {
                    int slot = recordRailPosSlot[pinIdx];
                    int chan = recordRailPosChan[pinIdx];
                    chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
                    headers[chanOffset] = chanNum.c_str();
                }
                outFileName << "/tmp/" << "/Rail_Positive_Error";
        
                // Plot Clamp Error
                VI100_DcvUtil::WriteSVArray(railPosErrorPlot, headers, outFileName.str(), "\t");                
                std::string cmd = VI100_DcvUtil::composePlotCmd(railPosErrorPlot, outFileName.str(), 0 /*lines*/, headers);
                std::ostringstream buff;
                buff << "Rail Positive Error";
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "Rail (V)",          // x-axis label
                    "Rail - ADC (V)",          // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,      // X-min
                    0,      // X-max
                    0,      // Y-min
                    0,      // Y-Max
                    "",            // Y2 label
                    false,         // noPersist
                    0,             // Y2-min
                    0,             // Y2-max
                    true,          // Autoscale X
                    true);         // Autoscale Y
            }
            else {
                for (int pinIdx = 0; pinIdx < recordRailNegSlot.GetSize(); ++pinIdx, ++chanOffset) {
                    int slot = recordRailNegSlot[pinIdx];
                    int chan = recordRailNegChan[pinIdx];
                    chanNum = "Slot"+std::to_string(slot)+"_Ch"+std::to_string(chan);                    
                    headers[chanOffset] = chanNum.c_str();
                }
                outFileName << "/tmp/" << "/Rail_Negative_Error";
        
                // Plot Clamp Error
                VI100_DcvUtil::WriteSVArray(railNegErrorPlot, headers, outFileName.str(), "\t");                
                std::string cmd = VI100_DcvUtil::composePlotCmd(railNegErrorPlot, outFileName.str(), 0 /*lines*/, headers);
                std::ostringstream buff;
                buff << "Rail Negative Error";
                VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "Rail (V)",          // x-axis label
                    "Rail - ADC (V)",          // y-axis label
                    buff.str().c_str(),  // title
                    false,               // logarithmic scale for X
                    false,               // logarithmic scale for Y
                    0,      // X-min
                    0,      // X-max
                    0,      // Y-min
                    0,      // Y-Max
                    "",            // Y2 label
                    false,         // noPersist
                    0,             // Y2-min
                    0,             // Y2-max
                    true,          // Autoscale X
                    true);         // Autoscale Y
            }
        }
    } // if doPlots

    // Write calData to Hw
    if (dcvMode == DCV::calibrate) {
        for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            int const slot = sItr.getSlotId();
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if (instr) {
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.rail.railPos.writeDataToHw(hwc);
                calData.rail.railNeg.writeDataToHw(hwc);
            }
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_Rail::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
