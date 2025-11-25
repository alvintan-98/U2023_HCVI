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
// Module: VI100_ProgrammableRailVoltageStepTransientAtNoLoad.cpp
//
// Purpose:
// Programmable Rail Voltage Step Transient At No Load
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ProgrammableRailVoltageStepTransientAtNoLoad.h"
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
#include <math.h>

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
bool VI100_ProgrammableRailVoltageStepTransientAtNoLoad::VoltageStepTransient(utl_IPinML iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct railStruct
    {
        int testIdx;
        double startPosRailV;
        double startNegRailV;
        double stopPosRailV;
        double stopNegRailV;
        
        // Constructor
        railStruct(
            int testIdx,
            double startPosRailV,
            double startNegRailV,
            double stopPosRailV,
            double stopNegRailV) :
        testIdx(testIdx),
        startPosRailV(startPosRailV),
        startNegRailV(startNegRailV),
        stopPosRailV(stopPosRailV),
        stopNegRailV(stopNegRailV)
        {} 
    };
    
    std::vector<railStruct> railStructs = {
        // testIdx  startPosRailV  startNegRailV  stopPosRailV  stopNegRailV
        //--------  -------------  -------------  ------------  ------------
        {       1,           0.0,          -3.0,          2.7,          -0.3 },
        {       2,           2.7,          -0.3,          0.0,          -3.0 },
        {       3,           0.0,          -3.0,         22.7,           0.0 },
        {       4,          22.7,           0.0,          0.0,          -3.0 },
        {       5,           0.0,          -3.0,         44.7,          -0.3 },
        {       6,          44.7,           0.0,          0.0,          -3.0 },
        {       7,           0.3,          -2.7,          3.0,           0.0 },
        {       8,           3.0,           0.0,          0.3,          -2.7 },
        {       9,           0.0,         -22.7,          3.0,           0.0 },
        {      10,           3.0,           0.0,          0.0,         -22.7 },
        {      11,           0.0,         -44.7,          3.0,           0.0 },
        {      12,           3.0,           0.0,          0.0,         -44.7 },
    };

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int verbose(0);
    int samples(0);
    bool plotData(false);
    bool plotNoPersist(true);
    int testPointIdx(0);
    auto dataPath ("/tmp");
    int seg1MeasPin(0);
    int seg2MeasPin(0);
    int seg1FilterMeasPin(0);
    int seg2FilterMeasPin(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("StepTransientPlotData", plotData);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", testPointIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("Seg1MeasPin", seg1MeasPin);
    DiagSupportLib::GetCharParameter("Seg2MeasPin", seg2MeasPin);

    std::stringstream folder;
    folder << dataPath;
    if(!opendir(folder.str().c_str())) {
        mkdir(folder.str().c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
        std::stringstream folderChmod;
        folderChmod << "chmod 775 " << folder.str();
        system(folderChmod.str().c_str());
    }
    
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
            //VI.SetSamplesAverageCount(measPins, 2048);
            VI.SetMeasureSamples(measPins, samples);
            VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
            VI.SetClampsI(measPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
            VI.SetMeasureIRange(measPins, VI100_DcvUtil::r5uA);
            
            VI100_DcvUtil::SafeMode(srcPins);
            VI100_DcvUtil::SafeMode(measPins);
            VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::CONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(srcIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            for(auto tp : railStructs) {
                if(testPointIdx != 0 && testPointIdx != tp.testIdx)
                    continue;
                std::stringstream measureDlogMsg;
                double expectedValue(0.0);
                double expectedEndValue(0.0);
                FloatM simM = 0.0;
                FloatM2D measV(measPins.GetNumPins(), samples);
                int wData(0);
                double multiplyValue(0.0);
                FloatS2D railPlot(measPins.GetNumPins()+1, samples);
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
                if(tp.testIdx < 7) {
                    expectedValue = tp.startPosRailV + 4.0;
                    expectedEndValue = tp.stopPosRailV + 4.0;
                    //std::cout << "expectedValue: " << expectedValue << std::endl;
                    //std::cout << "expectedEndValue: " << expectedEndValue << std::endl;
                    if(bankCnt < 4)
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (bankCnt << XADC_CSR_DBG_AMUX_OFFSET);
                    else
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((bankCnt - 4) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = 26.5;
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Programmble Rail Pos (Pre-diode Vs+)";
                }
                else {
                    expectedValue = tp.startNegRailV - 3.3;
                    expectedEndValue = tp.stopNegRailV - 3.3;
                    //std::cout << "expectedValue: " << expectedValue << std::endl;
                    //std::cout << "expectedEndValue: " << expectedEndValue << std::endl;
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
                VI.SetRailsV(srcPins, tp.startPosRailV, tp.startNegRailV);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                VI.SetClampsV(measPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                VI.ForceI(measPins, 0.0, VI100_DcvUtil::r5uA);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW320k);
                VI.ClearMeasurements(measPins);
                VI.Gate(measPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r2p5V, samples, UTL_VOID, 1);
                Cosmos::MicroSecDelay::wait(3000);
                VI.SetRailsV(srcPins, tp.stopPosRailV, tp.stopNegRailV);
                VI.ReadMeasureSamples(measPins, measV, simM);
                FloatM1D measureVM1D(measPins.GetNumPins());
                VI.MeasureVAverage(measPins, measureVM1D, 0.0);
                measureVM1D[SITE_1] = measureVM1D[SITE_1] * multiplyValue;

                
                //VI.MeasureVAverage(measPins, measV, simM);
                measV = measV * multiplyValue;
                
                double loLim(0.0);
                double hiLim(0.0);
                int measureDlogId = 1000 * tp.testIdx;
                double expected(0.0);

                if(tp.testIdx < 7) {
                    expected = expectedEndValue * 0.98;
                    loLim = expected - (MATH.Abs(expected) * 0.01 + 0.5);
                    hiLim = expected + (MATH.Abs(expected) * 0.01 + 0.5);
                }
                else {
                    expected = expectedEndValue * 0.98;
                    loLim = expected - (MATH.Abs(expected) * 0.01 + 1.0);
                    hiLim = expected + (MATH.Abs(expected) * 0.01 + 1.0);
                }
                if(VI100_DcvUtil::isSim())
                    measureVM1D[SITE_1] = expected;
                measureDlogMsg.str("");
                if(tp.testIdx < 7)
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << expectedEndValue << "V / TP " << tp.testIdx;
                else
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << expectedEndValue << "V / TP " << tp.testIdx;

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ measIPins,
                    /* FloatS1D  */ measureVM1D[SITE_1],
                    /* expected  */ expected,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR);

                if(VI100_DcvUtil::isSim()) {
                    if(tp.testIdx < 7) {
                        for(int i = 0; i < samples; i++) {
                            if(i < samples/2)
                                measV[SITE_1][0][i] = expectedValue;
                            else
                                measV[SITE_1][0][i] = expectedEndValue;
                        }
                    }
                    else {
                        for(int i = 0; i < samples; i++) {
                            if(i < samples/2)
                                measV[SITE_1][0][i] = expectedValue;
                            else
                                measV[SITE_1][0][i] = expectedEndValue;
                        }
                    }
                }

                if (plotData) {
                    railPlot[1] = measV[SITE_1][0];
                }

                RWFloatS1DIter meaItr = measV[SITE_1][0].Begin();

                double startV(0.0);
                double stopV(0.0);
                double vHigh(0.0);
                double vLow(0.0);
                int startVPosition(0);
                int stopVPosition(0);
                int vHighPosition(0);
                int vLowPosition(0);
                int startFlag(0);
                int stopFlag(0);
                int itrCount(1);

                int startVAvg(10);
                for(int i = 0; i < startVAvg; i++) {
                    startV += measV[SITE_1][0][i];
                }
                int stopVAvg(10);
                for(int i = 0; i < stopVAvg; i++) {
                    stopV += measV[SITE_1][0][samples - 1 - stopVAvg + i];
                }
                startV = startV / startVAvg;
                stopV = stopV / stopVAvg;
                vHigh = startV;
                vLow = startV;
                if(tp.testIdx % 2 == 1) {
                    for (; !meaItr.End(); ++meaItr, ++itrCount) {
                        if(*meaItr > startV + 0.1) {
                            startFlag += 1;
                            if(startFlag == 5) {
                                startVPosition = itrCount;
                                if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                            }
                        }
                        if((*meaItr < vHigh) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01)))) {
                            stopFlag += 1;
                            if(stopFlag == 5) {
                                stopVPosition = itrCount;
                                if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                            }
                        }
                        if(*meaItr > vHigh) {
                            vHigh = *meaItr;
                            vHighPosition = itrCount;
                            //if (verbose) std::cout << "V High at sample: " << vHighPosition << " vHighPosition:" << measV[SITE_1][0][vHighPosition] << std::endl;
                        }
                    }
                }
                else {
                    for (; !meaItr.End(); ++meaItr, ++itrCount) {
                        if(*meaItr < startV - 0.1) {
                            startFlag += 1;
                            if(startFlag == 5) {
                                startVPosition = itrCount;
                                if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                            }
                        }
                        if((*meaItr > vLow) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01)))) {
                            stopFlag += 1;
                            if(stopFlag == 5) {
                                stopVPosition = itrCount;
                                if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                            }
                        }
                        if(*meaItr < vLow) {
                            vLow = *meaItr;
                            vLowPosition = itrCount;
                            //if (verbose) std::cout << "V High at sample: " << vLowPosition << " vLowPosition:" << measV[SITE_1][0][vLowPosition] << std::endl;
                        }
                    }
                }
                startVPosition = startVPosition - startVAvg;
                double overShoot(vHigh - stopV);
                double underShoot(vLow - stopV);
                double settlingTime((stopVPosition - startVPosition)*0.0000005);
                if(verbose) {
                    std::cout << "startV: " << startV << std::endl;
                    std::cout << "stopV: " << stopV << std::endl;
                    std::cout << "vHigh: " << vHigh << std::endl;
                    std::cout << "vLow: " << vLow << std::endl;
                    std::cout << "startVPosition: " << startVPosition << std::endl;
                    std::cout << "stopVPosition: " << stopVPosition << std::endl;
                    std::cout << "vHighPosition: " << vHighPosition << std::endl;
                    std::cout << "vLowPosition: " << vLowPosition << std::endl;
                }

                int slot(0);
                int chan(0);
                int pinCount(0);
                for(utl_IPinMLIter pinItr = srcIPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    if(pinCount == 0) {
                        slot = (*pinItr).GetBoardSlot();
                        chan = (*pinItr).GetBoardChannel() + 1;
                    }
                }
                measureDlogId += 10;
                if(tp.testIdx % 2 == 1) {
                    measureDlogMsg.str("");
                    if(tp.testIdx < 7)
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / " << tp.startPosRailV + 4.0 << " -> " << tp.stopPosRailV + 4.0 << " / Overshoot / TP " << tp.testIdx;
                    else
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / " << tp.startNegRailV - 3.3 << " -> " << tp.stopNegRailV - 3.3 << " / Overshoot / TP " << tp.testIdx;
                    expected = overShoot;
                    loLim = expected - 0.1;
                    hiLim = expected + 0.1;
                    if(VI100_DcvUtil::isSim())
                        overShoot = expected;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ overShoot,
                        /* expected */ expected,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                }
                else {
                    measureDlogMsg.str("");
                    if(tp.testIdx < 7)
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / " << tp.startPosRailV + 4.0 << " -> " << tp.stopPosRailV + 4.0 << " / Undershoot / TP " << tp.testIdx;
                    else
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / " << tp.startNegRailV - 3.3 << " -> " << tp.stopNegRailV - 3.3 << " / Undershoot / TP " << tp.testIdx;
                    expected = underShoot;
                    loLim = expected - 0.1;
                    hiLim = expected + 0.1;
                    if(VI100_DcvUtil::isSim())
                        underShoot = expected;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ underShoot,
                        /* expected */ expected,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                }
                
                measureDlogMsg.str("");
                measureDlogMsg << "Ch " << chIdx << " ADC MV / settling time";
                expected = settlingTime;
                loLim = expected - fabs(expected) * 0.1;
                hiLim = expected + fabs(expected) * 0.1;

                if(VI100_DcvUtil::isSim())
                    settlingTime = expected;
                measureDlogId += 10;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ settlingTime,
                    /* expected */ expected,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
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
                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                std::stringstream testIdxId;
                if(tp.testIdx < 10)
                    testIdxId << "0" << tp.testIdx;
                else
                    testIdxId << tp.testIdx;
                if(tp.testIdx % 2 == 1) {
                    tpInfo << " TP " << tp.testIdx;
                    tpInfoFilePath << "Voltage_Step_Transient_TP_" << testIdxId.str();
                }
                else {
                    tpInfo << " TP " << tp.testIdx;
                    tpInfoFilePath << "Voltage_Step_Transient_TP_" << testIdxId.str();
                }
                if (plotData) {
#if 0
                    const Core::Resource gRsrc(srcIPins.GetFilteredTesterBusResource());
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
                    std::stringstream outFileName;
                    std::string chanNum;                
                    outFileName << dataPath << "/" << tpInfoFilePath.str() << "_Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    //std::cout << "outFileName: " << outFileName.str() << std::endl;
                    StringS1D headers(1+1);
                    headers[0] = "samples";
                    for(int i = 0; i < samples; i++)
                        railPlot[0][i] = i;
            
                    int chanOffset(1);
                    chanNum = "Bank"+std::to_string(bankCnt + 1);                    
                    headers[chanOffset] = chanNum.c_str();
            
                    double yMax(0.0);
                    double yMin(0.0);
                    if(expectedValue > expectedEndValue) {
                        yMax = expectedValue + fabs(expectedValue) * 0.1;
                        yMin = expectedEndValue - fabs(expectedEndValue) * 0.1;
                    }
                    else {
                        yMax = expectedEndValue + fabs(expectedEndValue) * 0.1;
                        yMin = expectedValue - fabs(expectedValue) * 0.1;
                    }
                    if(verbose) {
                        std::cout << "yMin: " << yMin << std::endl;
                        std::cout << "yMax: " << yMax << std::endl;
                    }
                    // Plot FV Error
                    VI100_DcvUtil::WriteSVArray(railPlot, headers, outFileName.str(), "\t");                
                    std::string cmd = VI100_DcvUtil::composePlotCmd(railPlot, outFileName.str(), 0 /*lines*/, headers);
                    std::ostringstream buff;
                    buff << "Programmable Rail Voltage Step Transient At No Load Slot " << slot << " Bank " << bankCnt + 1 << " " << tpInfo.str();
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "Sample",          // x-axis label
                    "Rail (ADC)",      // y-axis label
                    buff.str().c_str(),  // title
                    false,           // logarithmic scale for X
                    false,           // logarithmic scale for Y
                    0,      // X-min
                    samples,      // X-max
                    yMin,      // Y-min
                    yMax,      // Y-Max
                    "",            // Y2 label
                    plotNoPersist,         // noPersist
                    0,             // Y2-min
                    0,             // Y2-max
                    false,          // Autoscale X
                    true);         // Autoscale Y
                } // if doPlots
            } // tp
            // Disconnect analog mix from the calbus
            VI100_DcvUtil::SafeMode(srcPins);
            VI100_DcvUtil::SafeMode(measPins);
            VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        } // BankCnt
    } // SlotRsrcIter
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

    return testPassed;
}
bool VI100_ProgrammableRailVoltageStepTransientAtNoLoad::VoltageStepStability(utl_IPinML iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct railStruct
    {
        int testIdx;
        double startPosRailV;
        double startNegRailV;
        double stepV;
        
        // Constructor
        railStruct(
            int testIdx,
            double startPosRailV,
            double startNegRailV,
            double stepV) :
        testIdx(testIdx),
        startPosRailV(startPosRailV),
        startNegRailV(startNegRailV),
        stepV(stepV)
        {} 
    };
    
    std::vector<railStruct> railStructs = {
        // testIdx  startPosRailV  startNegRailV  stepV
        //--------  -------------  -------------  -----
        {       1,           0.0,          -3.0,   0.2 },
        {       2,           3.0,           0.0,  -0.2 },
        {       3,          21.7,           0.0,   0.2 },
        {       4,          24.7,           0.0,  -0.2 },
        {       5,          41.7,           0.0,   0.2 },
        {       6,          44.7,           0.0,  -0.2 },
        {       7,           0.0,          -3.0,   0.2 },
        {       8,           3.0,           0.0,  -0.2 },
        {       9,           0.0,         -23.7,   0.2 },
        {      10,           0.0,         -20.7,  -0.2 },
        {      11,           0.0,         -43.7,   0.2 },
        {      12,           0.0,         -40.7,  -0.2 },
    };

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int verbose(0);
    int samples(0);
    bool plotTimeDomain(false);
    bool plotFreqDomain(false);
    bool plotAllStep(false);
    bool plotNoPersist(true);
    int testPointIdx(0);
    auto dataPath ("/tmp");
    int seg1MeasPin(0);
    int seg2MeasPin(0);
    int seg1FilterMeasPin(0);
    int seg2FilterMeasPin(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("StabilityPlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("StabilityPlotFreqDomain", plotFreqDomain);
    DiagSupportLib::GetCharParameter("StabilityAllStep", plotAllStep);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", testPointIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("Seg1MeasPin", seg1MeasPin);
    DiagSupportLib::GetCharParameter("Seg2MeasPin", seg2MeasPin);
    
    //DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    //DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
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
            //VI.SetSamplesAverageCount(measPins, 2048);
            VI.SetMeasureSamples(measPins, samples);
            VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
            VI.SetClampsI(measPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
            VI.SetMeasureIRange(measPins, VI100_DcvUtil::r5uA);
            
            VI100_DcvUtil::SafeMode(srcPins);
            VI100_DcvUtil::SafeMode(measPins);
            VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
            for(auto tp : railStructs) {
                if(testPointIdx != 0 && testPointIdx != tp.testIdx)
                    continue;
                std::stringstream measureDlogMsg;
                double posRailV(0.0);
                double negRailV(0.0);
                FloatM simM = 0.0;
                FloatM2D measV(measPins.GetNumPins(), samples);
                int wData(0);
                double multiplyValue(0.0);
                FloatS2D railPlot(measPins.GetNumPins()+1, samples);
                int tpCount(0);
                if(tp.testIdx % 2 == 0)
                    tpCount = 15;
                else
                    tpCount = 16;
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
                if(tp.testIdx < 7) {
                    posRailV = tp.startPosRailV + 4.0;
                    negRailV = tp.startNegRailV - 3.3;
                    if(bankCnt < 4)
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (bankCnt << XADC_CSR_DBG_AMUX_OFFSET);
                    else
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((bankCnt - 4) << XADC_CSR_DBG_AMUX_OFFSET);
                    multiplyValue = 26.5;
                    measureDlogMsg << "Ch " << chIdx << " ADC MV / Programmble Rail Pos (Pre-diode Vs+)";
                }
                else {
                    posRailV = tp.startPosRailV + 4.0;
                    negRailV = tp.startNegRailV - 3.3;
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
                VI.SetRailsV(srcPins, tp.startPosRailV, tp.startNegRailV);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                VI.SetClampsV(measPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                VI.ForceI(measPins, 0.0, VI100_DcvUtil::r5uA);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW320k);
                for(int testPoint = 0; testPoint < tpCount; testPoint++) {
                    if(testPoint != 0)
                        VI.SetRailsV(srcPins, tp.startPosRailV + testPoint * tp.stepV, tp.startNegRailV + testPoint * tp.stepV);
                    //DCV::GenericDlog::DLogPassMessage(0, 0, 0, "after rail setting", "");
                    VI.ClearMeasurements(measPins);
                    VI.Gate(measPins, VI_GATE_ON);
                    Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                    VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r2p5V, samples, UTL_VOID, 1);
                    Cosmos::MicroSecDelay::wait(3000);
                    //VI.SetRailsV(srcPins, tp.stopPosRailV, tp.stopNegRailV);
                    VI.ReadMeasureSamples(measPins, measV, simM);

                
                    //VI.MeasureVAverage(measPins, measV, simM);
                    measV = measV * multiplyValue;

                    FloatM1D measureVM1D(measPins.GetNumPins());
                    VI.MeasureVAverage(measPins, measureVM1D, 0.0);
                    measureVM1D[SITE_1] = measureVM1D[SITE_1] * multiplyValue;

                    //std::cout << "measV[SITE_1][0][100]: " << measV[SITE_1][0][100] << std::endl;
                
                    double loLim(0.0);
                    double hiLim(0.0);
                    //double dummyVar(0.0);
    
                    int measureDlogId = 1000 * tp.testIdx;
                    double expected(0.0);
                    if(tp.testIdx < 7) {
                        expected = (tp.startPosRailV + testPoint * tp.stepV + 4.0) * 0.98;
                        loLim = expected - (MATH.Abs(expected) * 0.01 + 0.5);
                        hiLim = expected + (MATH.Abs(expected) * 0.01 + 0.5);
                    }
                    else {
                        expected = (tp.startNegRailV + testPoint * tp.stepV - 3.3) * 0.98;
                        loLim = expected - (MATH.Abs(expected) * 0.01 + 1.0);
                        hiLim = expected + (MATH.Abs(expected) * 0.01 + 1.0);
                    }
                    if(VI100_DcvUtil::isSim())
                        measureVM1D[SITE_1] = expected;
                    measureDlogMsg.str("");
                    if(tp.testIdx < 7)
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << tp.startPosRailV + 4.0 << "V / TP " << tp.testIdx;
                    else
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << tp.startNegRailV - 3.3 << "V / TP " << tp.testIdx;
    
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ measIPins,
                        /* FloatS1D  */ measureVM1D[SITE_1],
                        /* expected  */ expected,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ measureDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);

                    if(VI100_DcvUtil::isSim()) {
                        if(tp.testIdx < 7)
                            measV[SITE_1][0] = posRailV;
                        else
                            measV[SITE_1][0] = negRailV;
                    }
    
                    if (plotTimeDomain) {
                        railPlot[1] = measV[SITE_1][0];
                        //std::cout << "measV 20: " << measV[SITE_1][0][20] << std::endl;
                        //std::cout << "measV 2000: " << measV[SITE_1][0][2000] << std::endl;
                        //railPlot[0] = expectedValue;
                    }
                    double measAvg = MATH.Average(measV[SITE_1][0]);
                    // Remove the DC
                    measV[SITE_1][0] = measV[SITE_1][0] - measAvg;
                    int totalBins = samples / 2;
                    FloatM1D vFFT(totalBins + 1);
                    FloatS1D window(MATH.BlackmanHarrisWindow(samples));
                    vFFT[SITE_1] = MATH.PowerFFT(measV[SITE_1][0] * window);
                    vFFT[SITE_1] = MATH.Sqrt(vFFT[SITE_1]);
                    vFFT[SITE_1][0] = 0.0;

                    //vFFT[SITE_1] = MATH.PowerFFT(measV[SITE_1][0]);
                    double noise(0.0);
                    for(int binIdx = 1; binIdx <= ((samples / 2) - 1); ++binIdx)
                        noise += (vFFT[SITE_1][binIdx] * vFFT[SITE_1][binIdx]);
                    double noiseVrms = 20 * MATH.Log(MATH.Sqrt(noise) + 1e-27);
                    //vFFT = 20*MATH.Log(MATH.Sqrt(MATH.Pow(vFFT, y)) + 1e-27);
                    FloatM1D min_max(4);
                    min_max[SITE_1] = MATH.Xtrm(measV[SITE_1]);
                    double vMax = min_max[SITE_1][0];
                    double vMin = min_max[SITE_1][2];
                    double vPk = vMax - vMin;
                    
                    int slot(0);
                    int chan(0);
                    int pinCount(0);
                    for(utl_IPinMLIter pinItr = srcIPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                        if(pinCount == 0) {
                            slot = (*pinItr).GetBoardSlot();
                            chan = (*pinItr).GetBoardChannel() + 1;
                        }
                    }
                    measureDlogMsg.str("");
                    if(tp.testIdx < 7)
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Rail = " << tp.startPosRailV + testPoint * tp.stepV + 4 << "V Step = " << tp.stepV << "V / noise rms (dBV)";
                    else
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Rail = " << tp.startNegRailV + testPoint * tp.stepV - 3.3 << "V Step = " << tp.stepV << "V / noise rms (dBV)";
                    expected = noiseVrms;
                    loLim = -50;
                    hiLim = -30;
    
                    if(VI100_DcvUtil::isSim()) {
                        expected = -40;
                        noiseVrms = expected;
                    }
                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ noiseVrms,
                        /* expected */ expected,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_DBV,
                        /* comment  */ measureDlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    measureDlogMsg.str("");
                    if(tp.testIdx < 7)
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Rail = " << tp.startPosRailV + testPoint * tp.stepV + 4 << "V Step = " << tp.stepV << "V / noise Vpp (V)";
                    else
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Rail = " << tp.startNegRailV + testPoint * tp.stepV - 3.3 << "V Step = " << tp.stepV << "V / noise Vpp (V)";
                    expected = vPk;
                    if(tp.testIdx < 7) {
                        loLim = 0;
                        hiLim = 0.155;
                    }
                    else {
                        loLim = 0;
                        hiLim = 0.15;
                    }
    
                    if(VI100_DcvUtil::isSim())
                        noiseVrms = expected;
                    measureDlogId += 10;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureDlogId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ vPk,
                        /* expected */ expected,
                        /* loLim    */ TR_NO_FLOAT,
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
                    std::stringstream tpInfoFilePath;
                    //curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    if(tp.testIdx < 7) {
                        tpInfoFilePath << "MV_"         << tp.startPosRailV + testPoint * tp.stepV + 4.0
                                       << "_TP_"         << tp.testIdx;
                    }
                    else {
                        tpInfoFilePath << "MV_"         << tp.startNegRailV + testPoint * tp.stepV -3.3
                                       << "_TP_"         << tp.testIdx;
                    }
                    std::ostringstream buff;
                    std::stringstream outFileName;
                    if (plotTimeDomain) {
#if 0    
                        const Core::Resource gRsrc(srcIPins.GetFilteredTesterBusResource());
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
                       // std::stringstream outFileName;
                        std::string chanNum;                
                        //outFileName << "/tmp" << "/programmable_rail_voltage_step_stability_at_no_load_Slot_" << slot << "_bank_" << bankCnt + 1;
                        outFileName << dataPath 
                                 << "/" << tpInfoFilePath.str() << "_Type_TimeDomain_Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                        //std::cout << "outFileName: " << outFileName.str() << std::endl;
                        StringS1D headers(1+1);
                        headers[0] = "samples";
                        for(int i = 0; i < samples; i++)
                            railPlot[0][i] = i;
                
                        int chanOffset(1);
                        chanNum = "Bank"+std::to_string(bankCnt + 1);                    
                        headers[chanOffset] = chanNum.c_str();
                        
                        // Plot FV Error
                        VI100_DcvUtil::WriteSVArray(railPlot, headers, outFileName.str(), "\t");                
                        std::string cmd = VI100_DcvUtil::composePlotCmd(railPlot, outFileName.str(), 0 /*lines*/, headers);
                        //std::ostringstream buff;
                        buff << "Programmable Rail Voltage Step Stability At No Load Slot " << slot << " Bank " << bankCnt + 1;
                        VI100_DcvUtil::xyPlot(cmd.c_str(),
                        outFileName.str().c_str(),
                        "Sample",          // x-axis label
                        "Rail (ADC)",      // y-axis label
                        buff.str().c_str(),  // title
                        false,           // logarithmic scale for X
                        false,           // logarithmic scale for Y
                        0,      // X-min
                        samples,      // X-max
                        0,      // Y-min
                        0,      // Y-Max
                        "",            // Y2 label
                        plotNoPersist, // noPersist
                        0,             // Y2-min
                        0,             // Y2-max
                        false,          // Autoscale X
                        true);         // Autoscale Y
                    } // if doPlots

                    if(plotFreqDomain) {
                        StringS1D headers(2);
                        ostringstream buff;
                        std::stringstream outFileName;
                        //vFFT
                        //std::ostringstream buff;
                        //std::stringstream outFileName;
                        buff.str("");
                        outFileName.str("");
      
                        //buff << "Slot_" << slot << "_Chan_" << chan << "_item_" << item << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_" << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_BW_" << VI100_DcvUtil::BWRanges[bw] << "_vFFT";
                        buff << "Programmable Rail Voltage Step Stability At No Load Slot " << slot << " Bank " << bankCnt + 1;
                        headers[0] = "Frequency(Hz)";
                        headers[1] = "Frequency Domain (dBV)";
      
                        FloatS2D freqDomainVDataPlot(2, totalBins + 1, 0.0);
                        //vFFT = 10*MATH.Log(10*vFFT + 1e-27); // convert to dBm
                        FloatM1D y(totalBins + 1, 2);
                        //vFFT = 20*MATH.Log(MATH.Sqrt(MATH.Pow(vFFT, y)) + 1e-27);
                        vFFT = 20*MATH.Log(MATH.Sqrt(vFFT * vFFT) + 1e-27);
                        freqDomainVDataPlot[1] = vFFT[SITE_1];
                        // write data to text file
                        //outFileName << "/tmp/" << buff.str().c_str();
                        outFileName << dataPath 
                                 << "/" << tpInfoFilePath.str() << "_Type_FreqDomain_Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                        double binFreq = 2e6 / samples;
                        for (int f = 0; f < totalBins + 1; ++f) {
                            freqDomainVDataPlot[0][f] = f*binFreq;
                        }
                        VI100_DcvUtil::WriteSVArray(freqDomainVDataPlot, headers, outFileName.str(), "\t");
                        std::string cmd = VI100_DcvUtil::composePlotCmd(freqDomainVDataPlot, outFileName.str(), 0, headers);
                        VI100_DcvUtil::xyPlot(cmd.c_str(),
                            outFileName.str().c_str(),
                            "Frequency(Hz)",   // x-axis label
                            "dBV",             // y-axis label
                            buff.str().c_str(),  // title
                            true,             // logarithmic scale for X
                            false,             // logarithmic scale for Y
                            0,
                            totalBins + 1,
                            -120,
                            -20,
                            "", 
                            plotNoPersist, // persist
                            0,0, // Y2 min, Y2 max
                            true, // Autoscale X
                            false); // AutoScale Y
                    }
                }
                VI.SetRailsV(srcPins, tp.startPosRailV, tp.startNegRailV);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                VI.SetClampsV(measPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                VI.ForceI(measPins, 0.0, VI100_DcvUtil::r5uA);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW320k);

                VI.ClearMeasurements(measPins);
                VI.Gate(measPins, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r2p5V, samples, 0.000004, 1);
                Cosmos::MicroSecDelay::wait(300);
                for(int testPoint = 0; testPoint < tpCount; testPoint++) {
                    if(testPoint != 0)
                        VI.SetRailsV(srcPins, tp.startPosRailV + testPoint * tp.stepV, tp.startNegRailV + testPoint * tp.stepV);
                    Cosmos::MicroSecDelay::wait(3500);
                }
                VI.ReadMeasureSamples(measPins, measV, simM);
                measV = measV * multiplyValue;
    
                if (plotAllStep) {
                    railPlot[1] = measV[SITE_1][0];
                    //std::cout << "measV 20: " << measV[SITE_1][0][20] << std::endl;
                    //std::cout << "measV 2000: " << measV[SITE_1][0][2000] << std::endl;
                    //railPlot[0] = expectedValue;
                }
                    
                int slot(0);
                int chan(0);
                int pinCount(0);
                for(utl_IPinMLIter pinItr = srcIPins.Begin(); !pinItr.End(); ++pinItr, ++pinCount) {
                    if(pinCount == 0) {
                        slot = (*pinItr).GetBoardSlot();
                        chan = (*pinItr).GetBoardChannel() + 1;
                    }
                }
                    
                VI.SetRailsV(srcPins, 1.5, -1.5);
                VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                VI.Gate(measPins, VI_GATE_OFF_LOZ);
                VI.SetBandwidth(measPins, VI100_DcvUtil::BW160k);

                std::stringstream tpInfo;
                std::stringstream tpInfoFilePath;
                std::stringstream testIdxId;
                if(tp.testIdx < 10)
                    testIdxId << "0" << tp.testIdx;
                else
                    testIdxId << tp.testIdx;
                //tpInfoFilePath.str("");
                //curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                if(tp.testIdx < 7) {
                    tpInfo << "All Step Start " << tp.startPosRailV + 4 << "V Step " << tp.stepV << " TP " << tp.testIdx;
                    tpInfoFilePath << "All_Step_Start_" << tp.startPosRailV + 4 << "V_Step_" << tp.stepV << "_TP_" << testIdxId.str();
                }
                else {
                    tpInfo << "All Step Start " << tp.startNegRailV - 3.3 << "V Step " << tp.stepV << " TP " << tp.testIdx;
                    tpInfoFilePath << "All_Step_Start_" << tp.startNegRailV - 3.3 << "V_Step_" << tp.stepV << "_TP_" << testIdxId.str();
                }
                std::ostringstream buff;
                std::stringstream outFileName;
                if (plotAllStep) {
#if 0    
                    const Core::Resource gRsrc(srcIPins.GetFilteredTesterBusResource());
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
                   // std::stringstream outFileName;
                    std::string chanNum;                
                    //outFileName << "/tmp" << "/programmable_rail_voltage_step_stability_at_no_load_Slot_" << slot << "_bank_" << bankCnt + 1;
                    outFileName << dataPath 
                             << "/" << tpInfoFilePath.str() << "_Type_TimeDomain_Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    //std::cout << "outFileName: " << outFileName.str() << std::endl;
                    StringS1D headers(1+1);
                    headers[0] = "samples";
                    for(int i = 0; i < samples; i++)
                        railPlot[0][i] = i;
            
                    int chanOffset(1);
                    chanNum = "Bank"+std::to_string(bankCnt + 1);                    
                    headers[chanOffset] = chanNum.c_str();
                    
                    // Plot FV Error
                    VI100_DcvUtil::WriteSVArray(railPlot, headers, outFileName.str(), "\t");                
                    std::string cmd = VI100_DcvUtil::composePlotCmd(railPlot, outFileName.str(), 0 /*lines*/, headers);
                    //std::ostringstream buff;
                    buff << "PR Voltage Step Stability At No Load Slot " << slot << " Bank " << bankCnt + 1 << " " << tpInfo.str();
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                    outFileName.str().c_str(),
                    "Sample",          // x-axis label
                    "Rail (ADC)",      // y-axis label
                    buff.str().c_str(),  // title
                    false,           // logarithmic scale for X
                    false,           // logarithmic scale for Y
                    0,      // X-min
                    samples,      // X-max
                    0,      // Y-min
                    0,      // Y-Max
                    "",            // Y2 label
                    plotNoPersist, // noPersist
                    0,             // Y2-min
                    0,             // Y2-max
                    false,          // Autoscale X
                    true);         // Autoscale Y
                } // if doPlots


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
            VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            //VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
        } // BankCnt
    } // SlotRsrcIter
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

    return testPassed;
}

LTXC::DCVAPI::DiagStatus VI100_ProgrammableRailVoltageStepTransientAtNoLoad::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    
    bool voltageStepTransient = true;
    bool voltageStepStability = true;
    DiagSupportLib::GetCharParameter("VoltageStepTransient", voltageStepTransient);
    DiagSupportLib::GetCharParameter("VoltageStepStability", voltageStepStability);

    if (voltageStepTransient == true) {
        GenericDlog::DLogSubtitle("Programmable Rail Voltage Step Transient");
        VoltageStepTransient(iPins);
    }
    if (voltageStepStability == true) {
        GenericDlog::DLogSubtitle("Programmable Rail Voltage Step Stability");
        VoltageStepStability(iPins);
    }
    
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ProgrammableRailVoltageStepTransientAtNoLoad::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------