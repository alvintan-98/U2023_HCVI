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
// Module: VI100_ProgrammableRailBringUp.cpp
//
// Purpose:
// Programmable Rail Bring Up
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ProgrammableRailBringUp.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/UTLPropertyManager.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
using namespace Core;
using LTXC::VI100_SUP_LIB::ClampsI;


// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ProgrammableRailBringUp::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct railStruct
    {
        int testIdx;
        double posRailV;
        double negRailV;
        
        // Constructor
        railStruct(
            int testIdx,
            double posRailV,
            double negRailV) :
        testIdx(testIdx),
        posRailV(posRailV),
        negRailV(negRailV)
        {} 
    };
    
    std::vector<railStruct> railStructs = {
        // testIdx   posRailV   negRailV
        //--------  ---------  ---------
        {       1,       0.5,      -2.5 },
        {       2,       6.0,       0.0 },
        {       3,      20.0,       0.0 },
        {       4,      31.0,       0.0 },
        {       5,      44.0,       0.0 },
        {       6,       1.8,      -1.2 },
        {       7,       0.0,      -6.7 },
        {       8,       0.0,     -20.7 },
        {       9,       0.0,     -31.7 },
        {      10,       0.0,     -44.7 },
    };

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int verbose(0);
    int seg1MeasPin(0);
    int seg2MeasPin(0);
    int seg1FilterMeasPin(0);
    int seg2FilterMeasPin(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Seg1MeasPin", seg1MeasPin);
    DiagSupportLib::GetCharParameter("Seg2MeasPin", seg2MeasPin);
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int targetSlotIdx; // Identify the slot ID of the qualifed channels

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    for (SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) {
        targetSlotIdx = (*slotItr).getSlotId();
        int maxBank(0);
        if(VI100ConfigSupport::getBoardTypeBySlotId(targetSlotIdx) == BoardType::VI100_16_BOARD)
            maxBank = 4;
        else if(VI100ConfigSupport::getBoardTypeBySlotId(targetSlotIdx) == BoardType::VI100_32_BOARD)
            maxBank = 8;
        
        for (int bankCnt = 0; bankCnt < maxBank; ++bankCnt) { //BankCnt
            PinML srcPins; // Only reserve the qualified channels.
            PinML measPins;
            utl_IPinML srcIPins;
            utl_IPinML measIPins;
            PinML srcBankPins; // Selected channels of the bank
            PinML measBankPins;// Selected measure channel of bank

            std::vector <int> bankRsrcIdxVec; // Combine all channels's resource ID of the bank.
            for (int i = 0; i < VI100_DcvUtil::channelPerBank; ++i)
                bankRsrcIdxVec.push_back((bankCnt * VI100_DcvUtil::channelPerBank + i) * NUM_RESOURCES_PER_CHANNEL);

            // Filter qualified pin:
            // Input resource(viAiPins) might include differrent slot and segment. Therefore, it need specify slot ID.
            PinGroupFilter filtGrpSrc(viAiPins, bankRsrcIdxVec);
            utl_IPinML iPinsGrpAllSrc = filtGrpSrc.PinMLGroup();

            for(utl_IPinMLIter iPinItr = iPinsGrpAllSrc.Begin(); !iPinItr.End(); ++iPinItr) {
                int slotIdx = (*iPinItr).GetBoardSlot();

                if (slotIdx == targetSlotIdx)
                    srcBankPins += UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
            }
            int measChan[8] = { 8, 12, 16, 4, 24, 28, 32, 20};
            PinGroupFilter filtGrpMeas(viAiPins, (measChan[bankCnt] - 1) * 2);
            utl_IPinML iPinsGrpAllMeas = filtGrpMeas.PinMLGroup();
            for(utl_IPinMLIter iPinItr = iPinsGrpAllMeas.Begin(); !iPinItr.End(); ++iPinItr) {
                int slotIdx = (*iPinItr).GetBoardSlot();
                int chanIdx = (*iPinItr).GetBoardChannel() + 1;
                if (slotIdx == targetSlotIdx && chanIdx == measChan[bankCnt])
                    measBankPins += UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
            }

            if (srcBankPins.GetNumPins() == VI100_DcvUtil::channelPerBank) // Four channels of bank are all selected.
                srcPins += srcBankPins;
            else {                                                     // Some channels of bank are not selected. Skip the bank test
                utl_IPinML srcBankIPins = UTL_GetInternalPinML(srcBankPins);
                for (utl_IPinMLIter iPinItr = srcBankIPins.Begin(); !iPinItr.End(); ++iPinItr)
                    std::cout << "All channels of a bank must be selected to run this test. Skipping tests for: Slot=" << targetSlotIdx
                    << ",Chan=" << ((*iPinItr).GetBoardChannel() + 1) << std::endl;
            }
            int measCh(-1);
            if(seg1MeasPin / 4 == (bankCnt + 1))
                seg1FilterMeasPin = seg1MeasPin + 4;
            else
                seg1FilterMeasPin = seg1MeasPin;
            if(seg1FilterMeasPin > 16)
                seg1FilterMeasPin -= 16;
            if(seg2MeasPin / 4 == (bankCnt + 1))
                seg2FilterMeasPin = seg2MeasPin + 4;
            else
                seg2FilterMeasPin = seg2MeasPin;
            if(seg2FilterMeasPin > 32)
                seg2FilterMeasPin -= 16;
            if(seg1MeasPin != 0 && bankCnt < 4) {
                PinGroupFilter filtGrpSeg1Meas(viAiPins, (seg1FilterMeasPin - 1) * 2);
                utl_IPinML iPinsGrpAllMeas = filtGrpSeg1Meas.PinMLGroup();
                for(utl_IPinMLIter iPinItr = iPinsGrpAllMeas.Begin(); !iPinItr.End(); ++iPinItr) {
                    int slotIdx = (*iPinItr).GetBoardSlot();
                    int chanIdx = (*iPinItr).GetBoardChannel() + 1;
                    if (slotIdx == targetSlotIdx && chanIdx == seg1FilterMeasPin) {
                        measCh = chanIdx - 1;
                        measBankPins = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                    }
                }
            }
            if(seg2MeasPin != 0 && bankCnt > 3) {
                PinGroupFilter filtGrpSeg2Meas(viAiPins, (seg2FilterMeasPin - 1) * 2);
                utl_IPinML iPinsGrpAllMeas = filtGrpSeg2Meas.PinMLGroup();
                for(utl_IPinMLIter iPinItr = iPinsGrpAllMeas.Begin(); !iPinItr.End(); ++iPinItr) {
                    int slotIdx = (*iPinItr).GetBoardSlot();
                    int chanIdx = (*iPinItr).GetBoardChannel() + 1;
                    if (slotIdx == targetSlotIdx && chanIdx == seg2FilterMeasPin) {
                        measCh = chanIdx - 1;
                        measBankPins = UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                    }
                }
            }
            //std::cout << "measCh: " << measCh << std::endl;
            //std::cout << "bankCnt: " << bankCnt << std::endl;
            //if(measCh / 4 == bankCnt)
            //    continue;
            if(measBankPins.GetNumPins() == 1)
                measPins = measBankPins;
            else {
                utl_IPinML measBankIPins = UTL_GetInternalPinML(measBankPins);
                for (utl_IPinMLIter iPinItr = measBankIPins.Begin(); !iPinItr.End(); ++iPinItr)
                    std::cout << "Measure channel of a bank must be selected to run this test. Skipping tests for: Slot=" << targetSlotIdx
                    << ",Chan=" << ((*iPinItr).GetBoardChannel() + 1) << std::endl;
            }
            srcIPins = UTL_GetInternalPinML(srcPins);
            measIPins = UTL_GetInternalPinML(measPins);
            if(verbose > 0) {
               std::cout << "srcPins: " << srcPins << std::endl;
               std::cout << "measPins: " << measPins << std::endl;
            }
            if(srcIPins.GetNumPins() == 0 || measIPins.GetNumPins() == 0)
                continue;
            int chIdx = (measCh != -1) ? (measCh + 1) : measChan[bankCnt];
            //source bank
            VI.SetMeasureVRange(srcPins, VI100_DcvUtil::r2p5V);
            VI.SetClampsI(srcPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
            VI.SetMeasureIRange(srcPins, VI100_DcvUtil::r5uA);
            VI.SetClampsV(srcPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
            VI.SetBandwidth(srcPins, VI100_DcvUtil::BW5k);
            VI.ForceV(srcPins, 0.0, VI100_DcvUtil::r2p5V);
            
            //measure bank
            VI.SetSamplesAverageCount(measPins, 2048);
            VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
            VI.SetClampsI(measPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
            VI.SetMeasureIRange(measPins, VI100_DcvUtil::r5uA);
            
            VI100_DcvUtil::SafeMode(srcPins);
            VI100_DcvUtil::SafeMode(measPins);
            //VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::CONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(srcIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
            for(auto tp : railStructs) {
                std::stringstream measureDlogMsg;
                double railValue(0.0);
                double expectedValue(0.0);
                FloatM simM = 0.0;
                FloatM1D measV(1);
                int wData(0);
                double multiplyValue(0.0);
                for (Core::SegmentRsrcIter segItr(srcIPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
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
                if(tp.testIdx < 6) {
                    railValue = tp.posRailV + 4.0;
                    if(bankCnt < 4)
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (bankCnt << XADC_CSR_DBG_AMUX_OFFSET);
                    else
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((bankCnt - 4) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = 26.5;
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Programmble Rail Pos (Pre-diode Vs+)";
                }
                else {
                    railValue = tp.negRailV - 3.3;
                    if(bankCnt < 4)
                        wData =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((bankCnt + 24) << XADC_CSR_DBG_AMUX_OFFSET);
                    else
                        wData =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((bankCnt - 4) + 24) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = -25.5;
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Programmble Rail Neg (Vs-)";
                }
                // Connect analog mux used for Xadc measurements to the cal bus
                for (Core::SegmentRsrcIter segItr(srcIPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(XADC_CSR, wData);
                    Cosmos::MicroSecDelay::wait(150);
                }
                VI.SetRailsV(srcPins, tp.posRailV, tp.negRailV);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                VI.SetClampsV(measPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                VI.ForceI(measPins, 0.0, VI100_DcvUtil::r500nA);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW320k);
                VI.Gate(measPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                VI.MeasureVAverage(measPins, measV, simM);
                measV = measV * multiplyValue;
                    
                //spec
                double loLim(0.0);
                double hiLim(0.0);
                
                if(tp.testIdx < 6) {
                    expectedValue = railValue;
                    loLim = expectedValue - (MATH.Abs(expectedValue) * 0.01 + 0.5);
                    hiLim = expectedValue + (MATH.Abs(expectedValue) * 0.01 + 0.5);
                }if(tp.testIdx > 5) {
                    expectedValue = railValue;
                    loLim = expectedValue - (MATH.Abs(expectedValue) * 0.01 + 1.0);
                    hiLim = expectedValue + (MATH.Abs(expectedValue) * 0.01 + 1.0);
                }
                int measureDlogId = 1000 * tp.testIdx;
                if(VI100_DcvUtil::isSim())
                    measV = expectedValue;
    
                int slot(0);
                int chan(0);
                int pinCount(0);
                for(utl_IPinMLIter pinItr = srcIPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    if(pinCount == 0) {
                        slot = (*pinItr).GetBoardSlot();
                        chan = (*pinItr).GetBoardChannel() + 1;
                    }
                }
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ measV[SITE_1][0],
                    /* expected */ expectedValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                VI.SetRailsV(srcPins, 1.5, -1.5);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.Gate(measPins, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW160k);
                for (Core::SegmentRsrcIter segItr(srcIPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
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
            } // tp
            // Disconnect analog mix from the calbus
            VI100_DcvUtil::SafeMode(srcPins);
            VI100_DcvUtil::SafeMode(measPins);
            //VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::DISCONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
        } // BankCnt
    } // SlotRsrcIter
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ProgrammableRailBringUp::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------