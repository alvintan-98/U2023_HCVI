/*************************************************************************\
 * (c) Copyright 2021-2025, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_GangingChk.cpp
//
// Purpose: This test checks the channel's current-voltage characteristics.
//
// Description:
//
// History:
//          07/30/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_GangingChk.h"
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "DCVBase.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// =======================================================================
// Ganging Chk Proposed (Based on PMVIx):
// 1. Set Config to gang x1
//    a. MaxV and MaxI are set according to spreadsheet vForce and iRange/Channel
// 2. FV
// 3. MI
//    a. Check the MI against spec
//    b. Is it the Accuracy spec of chan multiplied by the number of ganged chans?
// 5. If Check:
//    a. Check MI of each individual chan
//    b. Make sure the current load is evenly distributed across all channels
// 6. Repeat steps 1 to 4 for gang x2, x3, x4 for all channel banks.
// =======================================================================

namespace {
    struct tpSetUp {
        /*Index*/         int idx;
        /*Rload*/         double rLoad;
        /*MaxV*/          double vMax;
        /*MaxI,1Ch Gang*/ double iMaxGang1Ch;
        /*MaxI,2Ch Gang*/ double iMaxGang2Ch;
        /*MaxI,3Ch Gang*/ double iMaxGang3Ch;
        /*MaxI,4Ch Gang*/ double iMaxGang4Ch;
        /*vForce*/        double vForce;
        /*iClamp*/        double iClamp;
        /*iRange*/        int iRange;
        /*AveI,1Ch Gang*/ double iAveGang1Ch;
        /*AveI,2Ch Gang*/ double iAveGang2Ch;
        /*AveI,3Ch Gang*/ double iAveGang3Ch;
        /*AveI,4Ch Gang*/ double iAveGang4Ch;
    };

    std::vector <tpSetUp> tpSetUpVec = {
        // idx               Rload   MaxV  MaxIGang1  MaxIGang2  MaxIGang3  MaxIGang4  vForce     iClamp    iRange   AveIGang1  AveIGang2  AveIGang3  AveIGang4
        //{    0, VI100_DcvUtil::r1Mohm,     3,   500e-3,          1,       1.5,         2,    0.5,    500e-9,        0,      1e-6,     500e-9,    333e-9,    250e-9 },
        {    1, VI100_DcvUtil::r1Kohm,     3,   500e-3,          1,       1.5,         2,    0.5,    500e-6,        3,      1e-6,     500e-9,    333e-9,    250e-9 },
#if 0   // These testpoints are for debug only
        {    2,  VI100_DcvUtil::rP5ohm,  0.25,   500e-3,          1,       1.5,         2,   0.25,    500e-3,        6,    500e-3,     250e-3,    167e-3,    125e-3 },
        {    3,   VI100_DcvUtil::r1ohm,   0.5,   500e-3,          1,       1.5,         2,    0.5,    500e-3,        6,    500e-3,     250e-3,    167e-3,    125e-3 },
        // TODO: The following vMax*iMax might over the power range specify in idriver
        {    4,  VI100_DcvUtil::r10ohm,     4,   450e-3,     900e-3,      1.35,       1.8,      4,    400e-3,        6,    400e-3,     200e-3,    133e-3,    100e-3 }
        {    5, VI100_DcvUtil::r100ohm,    13,   195e-3,     390e-3,    585e-3,    780e-3,     13,    130e-3,        6,    130e-3,      65e-3,   43.3e-3,   32.5e-3 },
        {    6,  VI100_DcvUtil::r1Kohm,    40,    50e-3,     100e-3,    150e-3,    200e-3,     40,     40e-3,        5,     40e-3,      20e-3,  13.33e-3,     10e-3 },
        {    7, VI100_DcvUtil::r10Kohm,   100,    20e-3,      40e-3,     60e-3,     80e-3,    100,     10e-3,        5,     10e-3,       5e-3,   3.33e-3,    2.5e-3 },
        {    8,VI100_DcvUtil::r100Kohm,   100,    20e-3,      40e-3,     60e-3,     80e-3,    100,      1e-3,        4,      1e-3,     0.5e-3,   0.33e-3,   0.25e-3 },
        {    9,  VI100_DcvUtil::r1Mohm,   100,    20e-3,      40e-3,     60e-3,     80e-3,    100,    0.1e-3,        3,    0.1e-3,    0.05e-3,  0.033e-3,  0.025e-3 }
#endif
    };
}

LTXC::DCVAPI::DiagStatus VI100_GangingTest::Execute(const utl_IPinML& iPins)
{
    int dcvMode(1); // default=1(checker)
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default:checker*/);

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    double dummy(0.0);
    int    samples(2048); // Measure total current by "MeasureIAverage".
    DiagSupportLib::GetCharParameter("Samples", samples);

    int    verbose(0);
    double miAveLimit(0.0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskLimits("MIAverageLimit", miAveLimit, dummy, dummy, 0.0, 0.0, 0.0);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    PinML      measPins; // Only reserve the qualified channels.
    utl_IPinML measIPins;
    VI100_DcvUtil::GetAPinsOfAllBanks(viAiPins, measPins, measIPins);
    bool   testPassed(false);
    int    slot(0);
    double iMax(0.0);
    double expValAve(0.0);
    double expValToltal(0.0);
    double tolerance(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    double lsbIrange(0.0); // Differ I Range with differ lsb
    double lsbM500mA = DIG_MI_DATA_DATA_LSB_arr[6];
    double lsbM50mA  = DIG_MI_DATA_DATA_LSB_arr[5];
    double lsbM5mA   = DIG_MI_DATA_DATA_LSB_arr[4];
    double lsbM500uA = DIG_MI_DATA_DATA_LSB_arr[3];
    double lsbM50uA  = DIG_MI_DATA_DATA_LSB_arr[2];
    double lsbM5uA   = DIG_MI_DATA_DATA_LSB_arr[1];
    double lsbM500nA = DIG_MI_DATA_DATA_LSB_arr[0];
    stringstream dLogMsg;

    // Initialize set up
    VI.Initialize(measPins);
    VI.SetMeasureSamples(measPins, samples);
    VI.SetBandwidth(measPins, 5e3);
    for (const auto& tp : tpSetUpVec) { // Go through every rload
        // Connect Cal rload relay
        VI100_DcvUtil::ConnectVI100CalResistor(measIPins, tp.rLoad, VI100_DcvUtil::CONNECT);
        VI.SetClampsI(measPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        double iRange(VI100_DcvUtil::r500nA);
        // Set SetMeasureIRange and get lsbIrange by MI Range
        switch (tp.iRange) {
            case 6: // 500mA
                lsbIrange = lsbM500mA;
                iRange = VI100_DcvUtil::r500mA;
                break;
            case 5: // 50mA
                lsbIrange = lsbM50mA;
                iRange = VI100_DcvUtil::r50mA;
                break;
            case 4: // 5mA
                lsbIrange = lsbM5mA;
                iRange = VI100_DcvUtil::r5mA;
                break;
            case 3: // 500uA
                lsbIrange = lsbM500uA;
                iRange = VI100_DcvUtil::r500uA;
                break;
            case 2: // 50uA
                lsbIrange = lsbM50uA;
                iRange = VI100_DcvUtil::r50uA;
                break;
            case 1: // 5uA
                lsbIrange = lsbM5uA;
                iRange = VI100_DcvUtil::r5uA;
                break;
            case 0: //500nA
                lsbIrange = lsbM500nA;
                iRange = VI100_DcvUtil::r500nA;
                break;
        }
        
        VI.SetMeasureIRange(measPins, iRange);
        VI.SetClampsI(measPins, tp.iClamp, -tp.iClamp);
        int gangSize(0);
        for (gangSize = 1; gangSize <= VI100_DcvUtil::channelPerBank; ++gangSize) { // Gang ch1~4
            VI.SetClampsI(measPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);                    
            VI.SetMeasureIRange(measPins, iRange);          
            VI.SetClampsI(measPins, tp.iClamp, -tp.iClamp);
            // Get iMax and expValAve
            switch (gangSize) {
                case 1:
                    iMax = tp.iMaxGang1Ch;
                    break;
                case 2:
                    iMax = tp.iMaxGang2Ch;
                    break;
                case 3:
                    iMax = tp.iMaxGang3Ch;
                    break;
                case 4:
                    iMax = tp.iMaxGang4Ch;
                    break;
            }

            // Parallel execute: one master channel per segment
            for (int bankCnt = 0; bankCnt < VI100_DcvUtil::BankPerSegment; ++bankCnt) {
                // SetMeasureVRange for accurate MI
                double vMeasRange(0.0);
                expValAve = tp.vForce / tp.rLoad;
                vMeasRange = expValAve * tp.rLoad;
                VI.SetMeasureVRange(measPins, vMeasRange);
                // Group master channel
                std::vector<int> masterChVec;
                //segment 1 master pin
                int masterChIdx = (bankCnt * VI100_DcvUtil::channelPerBank) * NUM_RESOURCES_PER_CHANNEL;
                masterChVec.push_back(masterChIdx);
                //segment 2 master pin
                masterChIdx = (MAX_RESOURCES_PER_SEGMENT + (bankCnt * VI100_DcvUtil::channelPerBank) * NUM_RESOURCES_PER_CHANNEL);
                masterChVec.push_back(masterChIdx);
                PinGroupFilter filtGrpMaster(measIPins, masterChVec);
                utl_IPinML masterIPins = filtGrpMaster.PinMLGroup();
                PinML      masterPins = UTL_GetPinMLFromPgid(masterIPins.GetPgid());
                // Group Ganging channel
                std::vector<int> gangChVec;
                for (int gangCnt = 0; gangCnt < gangSize; ++gangCnt) {
                    //segment 1 pins
                    int gangChIdx = (bankCnt * VI100_DcvUtil::channelPerBank + gangCnt) * NUM_RESOURCES_PER_CHANNEL;
                    // Gang x3 uses Channels 1,2,4
                    if (gangCnt == 2) // Chan 3
                        gangChIdx += 2;
                    else if (gangCnt == 3) // Chan 4
                        gangChIdx -= 2;
                    gangChVec.push_back(gangChIdx);
                    //segment 2 pins
                    gangChIdx = MAX_RESOURCES_PER_SEGMENT + (bankCnt * VI100_DcvUtil::channelPerBank + gangCnt) * NUM_RESOURCES_PER_CHANNEL;
                    // Gang x3 uses Channels 1,2,4
                    if (gangCnt == 2) // Chan 3
                        gangChIdx += 2;
                    else if (gangCnt == 3) // Chan 4
                        gangChIdx -= 2;
                    gangChVec.push_back(gangChIdx);
                }
                PinGroupFilter filtGrpGang(measIPins, gangChVec);
                utl_IPinML gangChIPins = filtGrpGang.PinMLGroup();
                PinML gangChPins = UTL_GetPinMLFromPgid(gangChIPins.GetPgid());
                PinML slavePins = gangChPins;
                if (gangSize > 1)
                    slavePins = gangChPins - masterPins;                
                if (verbose > 1) {
                    std::cout << "gangChPin: " << gangChPins << std::endl;
                    std::cout << "slavePins: " << slavePins << std::endl;
                }

                if (gangChIPins.GetNumPins() == 0) // If without qualified ganging channels, skip test.
                    continue;

                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                // Connect channel relay              
                VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                // 1. SetConfig
                VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, iMax, tp.vMax);
                VI.SetMeasureIRange(masterPins, iRange*gangSize);          
                VI.SetClampsI(masterPins, tp.iClamp*gangSize, -tp.iClamp*gangSize);     
                
                // 2. FV
                VI.ForceV(masterPins, tp.vForce);
                VI.Gate(masterPins, VI_GATE_ON);

                // 3. MI
                //    a. Check the MI against spec
                //    b. The Accuracy spec of chan multiplied by the number of ganged chans

                dLogMsg.str("");
                dLogMsg<<"ForceV:"<<tp.vForce<<"V Resistor:"<< tp.rLoad<<"ohms Gang x"<<gangSize<<". Total Channel Current."<<std::endl;

                expValToltal = expValAve;
                double expV = vMeasRange;

                #ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(3000); // 3ms delay
                #endif
                FloatM1D iMeasTotal(masterPins.GetNumPins(), 0.0);
                FloatM1D vMeasTotal(masterPins.GetNumPins(), 0.0);                
                VI.MeasureVAverage(masterPins, vMeasTotal, expV);                
                VI.MeasureIAverage(masterPins, iMeasTotal, expValToltal);
                if (VI100_DcvUtil::isSim())
                    iMeasTotal = expValToltal;

                tolerance = expValToltal * miAveLimit;
                hiLim     = expValToltal + tolerance;
                loLim     = expValToltal - tolerance;

                int testId = tp.idx * 10000 + gangSize * 100;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ testId,
                    /* utl_IPinML*/ masterIPins,
                    /* FloatS1D  */ iMeasTotal[SITE_1],
                    /* expected  */ expValToltal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ dLogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR
                    );

                if (verbose) {
                    dLogMsg.str("");
                    dLogMsg<<"ForceV:"<<tp.vForce<<"V Resistor:"<< tp.rLoad<<"ohms Gang x"<<gangSize<<". Measure Voltage."<<std::endl;

                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ testId + 1,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ vMeasTotal[SITE_1],
                        /* expected  */ expV,
                        /* loLim     */ expV - .100,
                        /* hiLim     */ expV + .100,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
                }

                // 5. If Check:
                //    a. Check MI of each individual chan
                //    b. Make sure the current load is evenly distributed across all channels
                // MI by read DIG_MI_DATA reg
                int    iMeasReg(0);
                double iMeasAve(0.0);
                const Core::Resource gangChRsrc(gangChIPins.GetFilteredTesterBusResource());
                expValAve /= gangSize;
                testId += 10;
                for (RsrcItemIter rIter(gangChRsrc); !rIter.atEnd(); ++rIter) {
                    reg.setResource(*rIter);
                    int chan = (rIter.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                    slot = rIter.getSlotId();
                    iMeasReg = reg.read(DIG_MI_DATA) & DIG_MI_DATA_DATA;
                    if (verbose > 1) // Print out reg value
                        std::cout << "DBG: DIG_MI_DATA = " << std::hex << iMeasReg << std::dec << std::endl;
                    iMeasReg = iMeasReg & DIG_MI_DATA_DATA;
                        
                    dLogMsg.str("");
                    dLogMsg<<"ForceV:"<<tp.vForce<<"V Resistor:"<< tp.rLoad<<"ohms Gang x"<< gangSize<<". Individual Channel Current."<<std::endl;

                    iMeasAve = (iMeasReg * lsbIrange) / samples; // Binary to double type
                    if (VI100_DcvUtil::isSim())
                        iMeasAve = expValAve;

                    tolerance = expValAve * miAveLimit;
                    hiLim = expValAve + tolerance;
                    loLim = expValAve - tolerance;
                    testPassed = GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ iMeasAve,
                        /* expected */ expValAve,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dLogMsg.str().c_str());
                } // RsrcItemIter
                VI.ForceV(masterPins, 0.0);
                VI.SetClampsV(masterPins, 0.5, -0.5);
                VI.Gate(masterPins, VI_GATE_OFF_HIZ);
                VI.SetConfigIndependent(masterPins);
                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                VI100_DcvUtil::IsZeroVolts(measPins);                                
                VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
            } // bankCnt
        } // for loop of gang channel numer
        VI100_DcvUtil::SafeMode(measIPins);        
        VI100_DcvUtil::ConnectVI100CalResistor(measIPins, tp.rLoad, VI100_DcvUtil::DISCONNECT); // Initialize
    } // for loop of test point

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

