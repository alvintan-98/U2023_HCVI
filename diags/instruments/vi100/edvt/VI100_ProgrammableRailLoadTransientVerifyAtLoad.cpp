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
// Module: VI100_ProgrammableRailLoadTransientVerifyAtLoad.cpp
//
// Purpose:
// Programmable Rail Load Transient Verify At Load
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ProgrammableRailLoadTransientVerifyAtLoad.h"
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
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
using namespace Core;
using namespace VI100SHARKFIN;
using LTXC::VI100_SUP_LIB::ClampsI;


LTXC::DCVAPI::DiagStatus VI100_ProgrammableRailLoadTransientVerifyAtLoad::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    struct railStruct
    {
        int testIdx;
        double posRailV;
        double negRailV;
        double iClampVal;
        
        // Constructor
        railStruct(
            int testIdx,
            double posRailV,
            double negRailV,
            double iClampVal) :
        testIdx(testIdx),
        posRailV(posRailV),
        negRailV(negRailV),
        iClampVal(iClampVal)
        {} 
    };
    
    std::vector<railStruct> railStructs = {
        // testIdx  PosRailV  NegRailV  iClampVal
        //--------  --------  --------  ---------
        {       1,      3.0,      0.0,       0.25 },
        {       2,      2.9,     -0.1,        0.5 },
        {       3,     10.0,      0.0,       0.12 },
        {       4,     10.0,      0.0,      0.239 },
        {       5,     22.0,      0.0,       0.06 },
        {       6,     22.0,      0.0,       0.12 },
        {       7,     45.0,      0.0,       0.03 },
        {       8,     45.0,      0.0,       0.06 },
        {       9,      0.0,     -3.0,       0.25 },
        {      10,      0.1,     -2.9,        0.5 },
        {      11,      0.0,    -10.0,       0.12 },
        {      12,      0.0,    -10.0,      0.239 },
        {      13,      0.0,    -22.0,       0.06 },
        {      14,      0.0,    -22.0,       0.12 },
        {      15,      0.0,    -45.0,       0.03 },
        {      16,      0.0,    -45.0,       0.06 },
    };

    StringS dmmMiRelayName[8] = {
    "K21,K12,U7,U34,K10_1",
    "K23,K12,U7,U34,K10_1",
    "K25,K18,U11,U33,K10_2",
    "K7,K18,U11,U33,K10_2",
    "K11,K8,U15,U36,K10_3",
    "K17,K8,U15,U36,K10_3",
    "K37,K15,U19,U35,K10_4",
    "K39,K15,U19,U35,K10_4"};
    
    bool testPassed = true;
    int verbose(0);
    int samples(0);
    bool plotTimeDomain(false);
    bool plotFreqDomain(false);
    bool plotNoPersist(true);
    int testPointIdx(0);
    auto dataPath ("/tmp");
    int seg1MeasPin(0);
    int seg2MeasPin(0);
    int seg1FilterMeasPin(0);
    int seg2FilterMeasPin(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("NoiseVerificationPlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("NoiseVerificationPlotFreqDomain", plotFreqDomain);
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
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int targetSlotIdx; // Identify the slot ID of the qualifed channels

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 3e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly = 0;
    }

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        Core::Resource allPinsRsrc(thisCageiPinML.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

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
        
        VI100_DcvUtil::SafeMode(thisCageiPinML);
        VI100_DcvUtil::ConnectKelvinSwitches(thisCageiPinML, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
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
                // Input resource(thisCageiPinML) might include differrent slot and segment. Therefore, it need specify slot ID.
                PinGroupFilter filtGrpSrc(thisCageiPinML, bankRsrcIdxVec);
                utl_IPinML iPinsGrpAllSrc = filtGrpSrc.PinMLGroup();
    
                for(utl_IPinMLIter iPinItr = iPinsGrpAllSrc.Begin(); !iPinItr.End(); ++iPinItr) {
                    int slotIdx = (*iPinItr).GetBoardSlot();
    
                    if (slotIdx == targetSlotIdx)
                        srcBankPins += UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                }
                int measChan[8] = { 8, 12, 16, 4, 24, 28, 32, 20};
                PinGroupFilter filtGrpMeas(thisCageiPinML, (measChan[bankCnt] - 1) * 2);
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
                    PinGroupFilter filtGrpSeg1Meas(thisCageiPinML, (seg1FilterMeasPin - 1) * 2);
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
                    PinGroupFilter filtGrpSeg2Meas(thisCageiPinML, (seg2FilterMeasPin - 1) * 2);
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
                //VI.SetClampsI(srcPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
                //VI.SetMeasureIRange(srcPins, VI100_DcvUtil::r5uA);
                VI.SetClampsV(srcPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                VI.SetBandwidth(srcPins, VI100_DcvUtil::BW80k);
                VI.ForceV(srcPins, 0.0, VI100_DcvUtil::r2p5V);
                
                //measure bank
                VI.SetSamplesAverageCount(srcPins, 2048);
                VI.SetMeasureSamples(measPins, samples);
                VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                VI.SetClampsI(measPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
                VI.SetMeasureIRange(measPins, VI100_DcvUtil::r5uA);
                sharkfinObj.SharkfinRelayClearAll();
                StringS sharkfinChRly("VI100_Chan");
                sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                //sharkfinObj.SharkfinChannelSet(srcPins, RLY_CLOSE);
                sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[bankCnt], RLY_CLOSE);
                //sharkfinObj.SharkfinDMM(DMM_MI, (bankCnt)/2, RLY_CLOSE);
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if (verbose) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                }
                VI100_DcvUtil::SafeMode(srcPins);
                VI100_DcvUtil::SafeMode(measPins);
                VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(srcIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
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
                    if(tp.testIdx < 9) {
                        posRailV = tp.posRailV + 4.0;
                        negRailV = tp.negRailV - 3.3;
                        if(bankCnt < 4)
                            wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (bankCnt << XADC_CSR_DBG_AMUX_OFFSET);
                        else
                            wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((bankCnt - 4) << XADC_CSR_DBG_AMUX_OFFSET);
                        multiplyValue = 26.5;
                        measureDlogMsg << "Ch " << chIdx << " ADC MV / Programmble Rail Pos (Pre-diode Vs+)";
                    }
                    else {
                        posRailV = tp.posRailV + 4.0;
                        negRailV = tp.negRailV - 3.3;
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
                    for(int onOff = 0; onOff < 2; onOff++) {
                        VI.SetRailsV(srcPins, tp.posRailV, tp.negRailV);
                        VI.SetClampsI(srcPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                        VI.SetMeasureIRange(srcPins, VI100_DcvUtil::r500mA);
                        VI.SetClampsI(srcPins, tp.iClampVal, -tp.iClampVal);
                        VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                        VI.SetMeasureVRange(measPins, VI100_DcvUtil::r2p5V);
                        VI.SetClampsV(measPins, VI100_DcvUtil::r2p5V, -VI100_DcvUtil::r2p5V);
                        VI.ForceI(measPins, 0.0, VI100_DcvUtil::r5uA);
                        VI.SetBandwidth(measPins, VI100_DcvUtil::BW320k);
                        if(tp.testIdx < 9)
                            VI.ForceV(srcPins, 2.9);
                        else
                            VI.ForceV(srcPins, -2.9);
                        VI.ClearMeasurements(measPins);
                        VI.Gate(measPins, VI_GATE_ON);
                        Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                        VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r2p5V, samples, UTL_VOID, 1);
                        if(onOff == 0)
                            VI.Gate(srcPins, VI_GATE_ON);
                        else
                            VI.Gate(srcPins, VI_GATE_OFF_LOZ);
                        //Cosmos::MicroSecDelay::wait(10e3); // 10ms delay
                        //VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r2p5V, samples, UTL_VOID, 1);
                        Cosmos::MicroSecDelay::wait(3000);
                        VI.ReadMeasureSamples(measPins, measV, simM);
                        measV = measV * multiplyValue;
                        FloatM1D measureIM1D(srcPins.GetNumPins());
                        VI.MeasureIAverage(srcPins, measureIM1D, 0.0);
                        FloatM1D measureVM1D(measPins.GetNumPins());
                        VI.MeasureVAverage(measPins, measureVM1D, 0.0);
                        measureVM1D[SITE_1] = measureVM1D[SITE_1] * multiplyValue;
                    
                        double loLim(0.0);
                        double hiLim(0.0);
            
                        int measureDlogId = 1000 * tp.testIdx + onOff * 100;
                        double expected(0.0);
                        if(tp.testIdx < 9) {
                            expected = posRailV * 0.98;
                            loLim = expected - (MATH.Abs(expected) * 0.01 + 0.5);
                            hiLim = expected + (MATH.Abs(expected) * 0.01 + 0.5);
                        }
                        else {
                            expected = negRailV * 0.98;
                            loLim = expected - (MATH.Abs(expected) * 0.01 + 1.0);
                            hiLim = expected + (MATH.Abs(expected) * 0.01 + 1.0);
                        }
                        if(VI100_DcvUtil::isSim())
                            measureVM1D[SITE_1] = expected;
                        measureDlogMsg.str("");
                        if(tp.testIdx < 9)
                            measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << tp.posRailV + 4.0 << "V / Clamp = " << tp.iClampVal << "A / TP " << tp.testIdx;
                        else
                            measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << tp.negRailV - 3.3 << "V / Clamp = " << tp.iClampVal << "A / TP " << tp.testIdx;
        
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
                            if(tp.testIdx < 9)
                                measV[SITE_1][0] = posRailV;
                            else
                                measV[SITE_1][0] = negRailV;
                        }
            
                        if (plotTimeDomain)
                            railPlot[1] = measV[SITE_1][0];
        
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
                        int afterStartFlag(0);
        
                        int startVAvg(10);
                        for(int i = 0; i < startVAvg; i++) {
                            startV += measV[SITE_1][0][i];
                        }
                        int stopVAvg(100);
                        for(int i = 0; i < stopVAvg; i++) {
                            stopV += measV[SITE_1][0][samples - 1 - stopVAvg + i];
                        }
                        startV = startV / startVAvg;
                        stopV = stopV / stopVAvg;
                        vHigh = startV;
                        vLow = startV;
                        if(onOff == 0) {
                            if(tp.testIdx < 9) {
                                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                                    if(*meaItr < startV - 0.1) {
                                        startFlag += 1;
                                        if(startFlag == 5) {
                                            startVPosition = itrCount;
                                            afterStartFlag = 1;
                                            if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                                        }
                                    }
                                    if((*meaItr > vLow) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01))) && afterStartFlag == 1) {
                                        stopFlag += 1;
                                        if(stopFlag == 50) {
                                            stopVPosition = itrCount;
                                            if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                                        }
                                    }
                                    if(*meaItr < vLow) {
                                        vLow = *meaItr;
                                        vLowPosition = itrCount;
                                        //if (verbose) std::cout << "V High at sample: " << vHighPosition << " vHighPosition:" << measV[SITE_1][0][vHighPosition] << std::endl;
                                    }
                                }
                            }
                            else {
                                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                                    if(*meaItr > startV + 0.1) {
                                        startFlag += 1;
                                        if(startFlag == 5) {
                                            startVPosition = itrCount;
                                            afterStartFlag = 1;
                                            if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                                        }
                                    }
                                    if((*meaItr < vHigh) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01))) && afterStartFlag == 1) {
                                        stopFlag += 1;
                                        if(stopFlag == 50) {
                                            stopVPosition = itrCount;
                                            if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                                        }
                                    }
                                    if(*meaItr > vHigh) {
                                        vHigh = *meaItr;
                                        vHighPosition = itrCount;
                                        //if (verbose) std::cout << "V High at sample: " << vLowPosition << " vLowPosition:" << measV[SITE_1][0][vLowPosition] << std::endl;
                                    }
                                }
                            }
                        }
                        else {
                            if(tp.testIdx < 9) {
                                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                                    if(*meaItr > startV + 0.1) {
                                        startFlag += 1;
                                        if(startFlag == 5) {
                                            startVPosition = itrCount;
                                            afterStartFlag = 1;
                                            if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                                        }
                                    }
                                    if((*meaItr < vHigh) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01))) && afterStartFlag == 1) {
                                        stopFlag += 1;
                                        if(stopFlag == 50) {
                                            stopVPosition = itrCount;
                                            if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                                        }
                                    }
                                    if(*meaItr > vHigh) {
                                        vHigh = *meaItr;
                                        vHighPosition = itrCount;
                                        //if (verbose) std::cout << "V High at sample: " << vLowPosition << " vLowPosition:" << measV[SITE_1][0][vLowPosition] << std::endl;
                                    }
                                }
                            }
                            else {
                                for (; !meaItr.End(); ++meaItr, ++itrCount) {
                                    if(*meaItr < startV - 0.1) {
                                        startFlag += 1;
                                        if(startFlag == 5) {
                                            startVPosition = itrCount;
                                            afterStartFlag = 1;
                                            if (verbose) std::cout << "Start at sample: " << startVPosition << " startVPosition:" << measV[SITE_1][0][startVPosition] << std::endl;
                                        }
                                    }
                                    if((*meaItr > vLow) && ((*meaItr < (stopV + 0.01)) && (*meaItr > (stopV - 0.01))) && afterStartFlag == 1) {
                                        stopFlag += 1;
                                        if(stopFlag == 50) {
                                            stopVPosition = itrCount;
                                            if (verbose) std::cout << "Stop at sample: " << stopVPosition << " stopVPosition:" << measV[SITE_1][0][stopVPosition] << std::endl;
                                        }
                                    }
                                    if(*meaItr < vLow) {
                                        vLow = *meaItr;
                                        vLowPosition = itrCount;
                                        //if (verbose) std::cout << "V High at sample: " << vHighPosition << " vHighPosition:" << measV[SITE_1][0][vHighPosition] << std::endl;
                                    }
                                }
                            }
                        }
                        startVPosition = startVPosition - startVAvg;
                        double bump(vHigh - stopV);
                        double drop(vLow - stopV);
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
                        
                        double realVal(0.0);
                        if(onOff == 0) {
                            if(tp.testIdx < 9)
                                expected = tp.iClampVal;
                            else
                                expected = -tp.iClampVal;
                            loLim = expected - fabs(expected) * 0.1;
                            hiLim = expected + fabs(expected) * 0.1;
                        }
                        else {
                            expected = TR_NO_FLOAT;
                            loLim = TR_NO_FLOAT;
                            hiLim = TR_NO_FLOAT;
                        }
                        if(VI100_DcvUtil::isSim())
                            measureIM1D[SITE_1] = expected;
                        measureDlogMsg.str("");
                        if(tp.testIdx < 9)
                            measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << tp.posRailV + 4.0 << "V / Clamp = " << tp.iClampVal << "A / TP " << tp.testIdx;
                        else
                            measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << tp.negRailV - 3.3 << "V / Clamp = " << tp.iClampVal << "A / TP " << tp.testIdx;
                        //testPassed &= GenericDlog::DLog(
                        //    /* testID   */ measureDlogId,
                        //    /* slot     */ slot,
                        //    /* chan     */ chan,
                        //    /* value    */ measureIM1D[SITE_1][0],
                        //    /* expected */ expected,
                        //    /* loLim    */ loLim,
                        //    /* hiLim    */ hiLim,
                        //    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        //    /* units    */ DCV::DLOG_UNIT_AMP,
                        //    /* comment  */ measureDlogMsg.str().c_str(),
                        //    /* numDigits*/ DCV::DlogDefaultPrecision,
                        //    /*          */ DCV::STDF_RATIO_LINEAR);
    
                        measureDlogId += 10;
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ measureDlogId,
                            /* utl_IPinML*/ srcIPins,
                            /* FloatS1D  */ measureIM1D[SITE_1],
                            /* expected  */ expected,
                            /* loLim     */ loLim,
                            /* hiLim     */ hiLim,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_AMP,
                            /* comment   */ measureDlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);
    
                        measureDlogId += 10;
                        if(onOff == 0) {
                            measureDlogMsg.str("");
                            if(tp.testIdx < 9) {
                                measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << tp.posRailV + 4.0 << "V / drop / TP " << tp.testIdx;
                                expected = drop;
                                realVal = drop;
                            }
                            else {
                                measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << tp.negRailV - 3.3 << "V / bump / TP " << tp.testIdx;
                                expected = bump;
                                realVal = bump;
                            }
                            //expected = drop;
                            loLim = expected - 0.1;
                            hiLim = expected + 0.1;
                            if(VI100_DcvUtil::isSim())
                                realVal = expected;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ realVal,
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
                            if(tp.testIdx < 9) {
                                measureDlogMsg << "Ch " << chIdx << " ADC MV / Pos (Pre-diode Vs+) / Rail = " << tp.posRailV + 4.0 << "V / bump / TP " << tp.testIdx;
                                expected = bump;
                                realVal = bump;
                            }
                            else {
                                measureDlogMsg << "Ch " << chIdx << " ADC MV / Neg (Vs-) / Rail = " << tp.negRailV - 3.3 << "V / drop / TP " << tp.testIdx;
                                expected = drop;
                                realVal = drop;
                            }
                            //expected = bump;
                            loLim = expected - 0.1;
                            hiLim = expected + 0.1;
                            if(VI100_DcvUtil::isSim())
                                realVal = expected;
                            testPassed &= GenericDlog::DLog(
                                /* testID   */ measureDlogId,
                                /* slot     */ slot,
                                /* chan     */ chan,
                                /* value    */ realVal,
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
                        loLim = expected - expected * 0.1;
                        hiLim = expected + expected * 0.1;
        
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
                        
                        std::ostringstream buff;
                        std::stringstream outFileName;
                        std::stringstream tpInfo;
                        std::stringstream tpInfoFilePath;
                        std::stringstream testIdxId;
                        std::stringstream loadOnOff;
                        if(tp.testIdx < 10)
                            testIdxId << "0" << tp.testIdx;
                        else
                            testIdxId << tp.testIdx;
                        if(onOff == 0)
                            loadOnOff << "On";
                        else
                            loadOnOff << "Off";
                        //curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                        if(tp.testIdx < 9) {
                            tpInfo << " Load Transient Verify " << loadOnOff.str() << " At " << tp.posRailV + 4 << "V TP " << tp.testIdx;
                            tpInfoFilePath << "Load_Transient_Verify_" << loadOnOff.str() << "_At_" << tp.posRailV + 4 << "V_TP_" << testIdxId.str();
                        }
                        else {
                            tpInfo << " Load Transient Verify " << loadOnOff.str() << " At " << tp.negRailV -3.3 << "V TP " << tp.testIdx;
                            tpInfoFilePath << "Load_Transient_Verify_" << loadOnOff.str() << "_At_" << tp.negRailV -3.3 << "V_TP_" << testIdxId.str();
                        }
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
                            outFileName << dataPath << "/" << tpInfoFilePath.str() << "_Type_TimeDomain_Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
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
                            buff << "Programmable Rail Load Transient Verify At Load Slot " << slot << " Bank " << bankCnt + 1 << tpInfo.str();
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
                            plotNoPersist,         // noPersist
                            0,             // Y2-min
                            0,             // Y2-max
                            false,          // Autoscale X
                            true);         // Autoscale Y
                        } // if doPlots
                    } // onOff
                    VI.ForceV(srcPins, 0);
                    VI.SetRailsV(srcPins, 1.5, -1.5);
                    VI.SetRailsV(measPins, 28, -28, VI_RAILS_BALANCED);
                    VI.SetClampsI(srcPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(srcPins, VI100_DcvUtil::r5uA);
                    VI.SetClampsI(srcPins, VI100_DcvUtil::r5uA, -VI100_DcvUtil::r5uA);
                    VI.ForceV(srcPins, 0.0);
                    VI.Gate(srcPins, VI_GATE_OFF_LOZ);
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
                VI.SetSamplesAverageCount(srcPins, 1);
                VI.SetMeasureSamples(measPins, 1);
                // Disconnect analog mix from the calbus
                VI100_DcvUtil::SafeMode(srcPins);
                VI100_DcvUtil::SafeMode(measPins);
                VI100_DcvUtil::ConnectVI100CalResistor(srcIPins, VI100_DcvUtil::r1Mohm, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(measIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(srcIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
                // Reset rLoad relay (Set as open)
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            } // BankCnt
        } // SlotRsrcIter
        VI100_DcvUtil::ConnectKelvinSwitches(thisCageiPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    }
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ProgrammableRailLoadTransientVerifyAtLoad::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------