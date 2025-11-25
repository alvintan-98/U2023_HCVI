/*************************************************************************\
* (c) Copyright 2024-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_Leakage.cpp
//
// Purpose:
// Ammeter Leakage for EDVT.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_Leakage.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using LTXC::VI100_SUP_LIB::ClampsI;

LTXC::DCVAPI::DiagStatus VI100_Leakage::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    Core::Register &reg(hwc.getRegister());
#endif
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int relaySetupIdx = 0;
    int fvIdx = 0;
    int samples = 0;
    double selectBWRange = 5000;
    double iRange = 500e-9;
    bool plotRiseTime(false);
    const char* dataPath = "";
    bool plotNoPersist   (true);
    double delay1(2000);
    double delay2(5000);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    bool disableActiveSettle = true;
#endif
    bool dumpData = false;
    int meterType(1);
    int calInterval(0);
    std::string limName;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("RelaySetupIdx", relaySetupIdx);
    DiagSupportLib::GetCharParameter("FvIdx", fvIdx);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("IRange", iRange);
    DiagSupportLib::GetCharParameter("PlotRiseTime", plotRiseTime);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotNoPersist", plotNoPersist);
    DiagSupportLib::GetCharParameter("Delay1_uS", delay1);
    DiagSupportLib::GetCharParameter("Delay2_uS", delay2);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    DiagSupportLib::GetCharParameter("DisableActiveSettle", disableActiveSettle);
#endif
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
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

    double miOffsetSpec500nA = 0.0;
    double miOffsetSpec5mA = 0.0;
    double miCmrrOffsetSpec500nA = 0.0;
    double miCmrrOffsetSpec5mA = 0.0;
    double dummyVar(0.0);
    stringstream limitName;
    limitName.str("");
    limitName << "MIOffsetSpec_500nA" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec500nA, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MIOffsetSpec_5mA" << limName;
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec5mA, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MI_Cmrr_500nA";
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrOffsetSpec500nA, 0.0, 0.0, 0.0);
    limitName.str("");
    limitName << "MI_Cmrr_5mA";
    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrOffsetSpec5mA, 0.0, 0.0, 0.0);
    
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    double forceV[4] = { -45.0, 0.0, 50.0, 100.0 };
    int fvRangeIdx[4] = { 4, 0, 4, 5 };
    int mvRangeIdx[4] = { 5, 0, 5, 6 };
    string relayName[3] = { "Disconnect", "Connect_A_FS", "Connect_B_FS"};

    //Initialize the VI100
    VI.Initialize(viAPins);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, 2048);

    FloatS3D riseTimePlotData(12, viAPins.GetNumPins()+1, samples, 0.0);
    FloatS3D fallTimePlotData(12, viAPins.GetNumPins()+1, samples, 0.0);
    int count(0);
    std::vector<int> slotVec, chanVec;
    VI.SetTimeout(samples * 5e-6 * 1.25);//slowest sampling rate and 25% headroom

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    if(disableActiveSettle) {
        for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);            
        }
    }
#endif

    for(int pin = 1; pin <= MAX_CHANNELS_PER_BOARD_32; ++pin) {
        PinML msrPins;
        utl_IPinML msriPins;
        VI100_DcvUtil::GetOnePinPerSlot(viAiPins, msrPins, msriPins, pin);
        if(msrPins.GetNumPins() == 0)
            continue;
        for(utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            slotVec.push_back(slot);
            chanVec.push_back(chan);
        }
        for(int relayIdx = 0; relayIdx < 3; relayIdx++) { // Disconnect all relays, Connect A_HF A_HS A_LS, Connect B_HF B_HS A_LS
            VI100_DcvUtil::SafeMode(msriPins);
            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
            if(relayIdx == 0)
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::DISCONNECT);
            else if(relayIdx == 1)
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            else if(relayIdx == 2)
                VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            for(int fvPoint = 0; fvPoint < 4; fvPoint++) { // -45V, 0V, 50V, 100V
                if(relaySetupIdx != 0 && (relayIdx+1) != relaySetupIdx)
                    continue;
                if(fvIdx != 0 && (fvPoint+1) != fvIdx)
                    continue;
                FloatM2D measV(msrPins.GetNumPins(), samples, 0.0);
                FloatM2D measVIData(msrPins.GetNumPins(), 2 * samples, 0.0);

                FloatM2D vMeasSampleAdc(msriPins.GetNumPins(), samples, 0.0);
                FloatM2D iMeasSampleAdc(msriPins.GetNumPins(), samples, 0.0);
                FloatM simM = (float) 0.0;
                FloatM1D measureI(msriPins.GetNumPins());
                FloatM1D measureV(msriPins.GetNumPins());
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r5mA);
                VI.SetClampsI(msrPins, 0.005, -0.005);
    
                if(plotRiseTime) {
                    VI.ClearMeasurements(msrPins);
                    VI.StartMeasure(msrPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
                }
                VI.ForceV(msrPins, forceV[fvPoint]);
                VI.Gate(msrPins, VI_GATE_ON);
                VI.Wait(msrPins);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(delay1);
#endif
                if(plotRiseTime){
                    VI.ReadMeasureSamples(msrPins, measV, simM);
                    VI100_DcvUtil::DumpCapture(measV[SITE_1][0], "/tmp/RampUp_SwitchesConnected.csv");
                    int pinIdx(0);
                    for (utl_IPinMLIter pinItr = msriPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                        riseTimePlotData[fvPoint+relayIdx*4][count+pinIdx+1] = measV[SITE_1][pinIdx];
                    }
                }
                VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
                Cosmos::MicroSecDelay::wait(delay2);

                VI.ClearMeasurements(msrPins);
                VI.StartMeasure(msrPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, forceV[fvPoint], samples, UTL_VOID, 1);
                VI.Wait(msrPins);
                VI.ReadMeasureSamples(msrPins, measVIData, simM);
                std::stringstream filePath;
                for(int pinIdx = 0; pinIdx < msrPins.GetNumPins(); pinIdx++) {
                    VP.Pick(measVIData[SITE_1][pinIdx], 0, 2, vMeasSampleAdc[SITE_1][pinIdx], 0, 1, samples);
                    VP.Pick(measVIData[SITE_1][pinIdx], 1, 2, iMeasSampleAdc[SITE_1][pinIdx], 0, 1, samples);
                    measureV[SITE_1][pinIdx] = MATH.Average(vMeasSampleAdc[SITE_1][pinIdx]);
                    measureI[SITE_1][pinIdx] = MATH.Average(iMeasSampleAdc[SITE_1][pinIdx]);
                    if(dumpData) {
                        filePath.str("");
                        filePath << dataPath << "/LeakageVrf_" << relayName[relayIdx] << "_FV" << forceV[fvPoint] << "V_Voltage_S" << slotVec[count+pinIdx] << "C" << chanVec[count+pinIdx] << ".csv";
                        VI100_DcvUtil::DumpCapture(vMeasSampleAdc[SITE_1][pinIdx], filePath.str().c_str());
                        filePath.str("");
                        filePath << dataPath << "/LeakageVrf_" << relayName[relayIdx] << "_FV" << forceV[fvPoint] << "V_Current_S" << slotVec[count+pinIdx] << "C" << chanVec[count+pinIdx] << ".csv";
                        VI100_DcvUtil::DumpCapture(iMeasSampleAdc[SITE_1][pinIdx], filePath.str().c_str());
                    }
                }
                double expected(0.0);
                double loLim(0.0);
                double hiLim(0.0);
                loLim = -miOffsetSpec500nA - miCmrrOffsetSpec500nA * fabs(forceV[fvPoint]);
                hiLim = miOffsetSpec500nA + miCmrrOffsetSpec500nA * fabs(forceV[fvPoint]);
                if (VI100_DcvUtil::isSim())
                    measureI[SITE_1] = expected;

                int measureDlogId = 10000 * relayIdx + 100 * fvPoint;
                std::stringstream measureDlogMsg;
                measureDlogMsg.str("");
                if(relayIdx == 0)
                    measureDlogMsg << "Measure Current / DUT Relays Open / FV = " << forceV[fvPoint];
                else if(relayIdx == 1)
                    measureDlogMsg << "Measure Current / DUT A Relays Closed / FV = " << forceV[fvPoint];
                else
                    measureDlogMsg << "Measure Current / DUT B Relays Closed / FV = " << forceV[fvPoint];

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureI[SITE_1],
                    /* expected  */ expected,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR);

                expected = forceV[fvPoint];
                double fvOffsetSpec = 0.0;
                double fvGainSpec = 0.0;
                double mvOffsetSpec = 0.0;
                double mvGainSpec = 0.0;
                limitName.str("");
                limitName << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[fvRangeIdx[fvPoint]] << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FvGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                
                limitName.str("");
                limitName << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[mvRangeIdx[fvPoint]] << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MvGainSpec" << limName; 
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);

                loLim = expected - (fabs(expected) * mvGainSpec + mvOffsetSpec) - (fabs(expected) * fvGainSpec + fvOffsetSpec);
                hiLim = expected + (fabs(expected) * mvGainSpec + mvOffsetSpec) + (fabs(expected) * fvGainSpec + fvOffsetSpec);
                if (VI100_DcvUtil::isSim())
                    measureV[SITE_1] = expected;
                measureDlogMsg.str("");
                if(relayIdx == 0)
                    measureDlogMsg << "Measure Voltage / DUT Relays Open / FV = " << forceV[fvPoint];
                else if(relayIdx == 1)
                    measureDlogMsg << "Measure Voltage / DUT A Relays Closed / FV = " << forceV[fvPoint];
                else
                    measureDlogMsg << "Measure Voltage / DUT B Relays Closed / FV = " << forceV[fvPoint];

                measureDlogId += 10;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ measureDlogId,
                    /* utl_IPinML*/ msriPins,
                    /* FloatS1D  */ measureV[SITE_1],
                    /* expected  */ expected,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measureDlogMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR);
            }
            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(delay1);
            VI100_DcvUtil::SafeMode(msriPins);
            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(msrPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(msrPins, VI100_DcvUtil::r500nA);
            VI100_DcvUtil::ConnectChannelSwitches(msriPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS | VI100_DcvUtil::B_HF | VI100_DcvUtil::B_HS, VI100_DcvUtil::DISCONNECT);
        }
        count += msrPins.GetNumPins();
    }
            
    int arraySize = samples;
    if(plotRiseTime) {
        for(int relayIdx = 0; relayIdx < 3; relayIdx++) { // Disconnect all relays, Connect A_HF A_HS A_LS, Connect B_HF B_HS A_LS
            for(int fvPoint = 0; fvPoint < 4; fvPoint++) { // -45V, 0V, 50V, 100V
                // plot rise time
                FloatS2D riseTimePlot(viAPins.GetNumPins()+1, samples, 0.0);
                int idx = relayIdx * 4 + fvPoint;
                riseTimePlot = riseTimePlotData[idx];
                std::stringstream outFileName;
                std::string chanNum;                
                outFileName << dataPath << "/RiseTime_SwitchesConnected_" << forceV[fvPoint] << "V_" << relayName[relayIdx];
                //std::cout << outFileName.str() << std::endl;
                StringS1D headers(viAPins.GetNumPins()+1);
                headers[0] = "Sample";
                int i(1);
                for (unsigned int index = 0; index < slotVec.size(); ++index, ++i) {
                    chanNum = "Slot"+std::to_string(slotVec[index])+"_Ch"+std::to_string(chanVec[index]);
                    headers[i] = chanNum.c_str();
                }
            
                for(int x(0); x < arraySize; ++x){
                    riseTimePlot[0][x] = x / 2e6;
                }
              
                VI100_DcvUtil::WriteSVArray(riseTimePlot, headers, outFileName.str(), "\t");

                std::string cmd = VI100_DcvUtil::composePlotCmd(riseTimePlot, outFileName.str(), 0 /*lines*/, headers);
                std::ostringstream buff;
                buff << "Rise Time Switches Connected FV " << forceV[fvPoint] << "V " << relayName[relayIdx];
                VI100_DcvUtil::xyPlot(
                    cmd.c_str(),              // cmd
                    outFileName.str().c_str(),// file name
                    "Time unit (s)",         // x-axis label
                    "Measure Voltage",        // y-axis label
                    buff.str().c_str(),       // title
                    false,                    // logarithmic scale for X
                    false,                    // logarithmic scale for Y
                    0.0,                      // xMin
                    samples, // xMax
                    0.0,                      // y1Min
                    0.0,                      // y1Max
                    "",                       // y2Label
                    plotNoPersist,            // nopersist
                    0,                        // y2Min
                    0,                        // y2Max
                    true,                     // autoScaleX
                    true,                     // autoscaleY1
                    false,                    // autoscaleY2
                    false                     // logY2
                    );
            }
        }
    }
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    if(disableActiveSettle) {
        for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | ACT_SETTLE_VAL_RESET);                  
        }
    }
#endif
    // Initialize the DMM
    VI.Initialize(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_Leakage::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | ACT_SETTLE_VAL_RESET);        
    }
#endif
}

// ---------------------------------------------------------------------------
