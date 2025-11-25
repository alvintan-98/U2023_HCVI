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
// Module: VI100_IVChannelCornerTest.cpp
//
// Purpose: This test checks the channel's current-voltage characteristics.
//
// Description:
// Verify that across a number of voltage/current points in the programable rail, 
// that the programmable rail does not collapse in voltage,
// the PA164 does not exhibit an overtemperature event,
// and that the current clamps are not engaged due to an over-current event.
// This involves connecting two sequential channels (i.e. 1 & 2),
// and having one channel be the DUT, forcing voltage and the other channel be the load, forcing current.
//
// History:
//          06/18/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_IVChannelCornerTest.h"
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "DCVBase.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "math.h"                                    // for fabs()
#include <deque>
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "cosmlib/time/CpuTickTime.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "cosmlib/numeric/EngValue.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

namespace {

    struct testSetUp {
        double vForceVal;
        double iForceVal;
        double iClampPos;
        double iClampNeg;
        double vClampPos;
        double vClampNeg;
        double vRange;
        double iRange;
        double posRailSet;
        double negRailSet;
        bool autoRails;
        bool useCalbus;
    };

    const std::vector<testSetUp> setUpVec = {
        // vForce   iForce  iClampPos  iClampNeg  vClampPos  vClampNeg          vRange               iRange         posRailSet  negRailSet autoRails useCalbus
        //-------  -------  ---------  ---------  ---------  ---------  --------------------   -------------------  ----------  ---------- --------- ---------
        {  100,    -20e-3,     20e-3,    -20e-3,      100,       0,      VI100_DcvUtil::r100V,  VI100_DcvUtil::r50mA,     100,       -1.5,  true,     false },
        {  100,     20e-3,     20e-3,    -20e-3,      100,       0,      VI100_DcvUtil::r100V,  VI100_DcvUtil::r50mA,     100,       -1.5,  true,     false },
        {   45,    -60e-3,     60e-3,    -60e-3,       45,       0,      VI100_DcvUtil::r50V,   VI100_DcvUtil::r500mA,     45,       -1.5,  true,     false },
        {   45,     60e-3,     60e-3,    -60e-3,       45,       0,      VI100_DcvUtil::r50V,   VI100_DcvUtil::r500mA,     45,       -1.5,  true,     false },
        {  2.9,   -500e-3,    500e-3,   -500e-3,      2.9,       0,      VI100_DcvUtil::r5V,    VI100_DcvUtil::r500mA,    1.5,       -1.5,  true,     true },
        {  2.9,    500e-3,    500e-3,   -500e-3,      2.9,       0,      VI100_DcvUtil::r5V,    VI100_DcvUtil::r500mA,    1.5,       -1.5,  true,     true },
        { -2.9,   -500e-3,    500e-3,   -500e-3,        0,    -2.9,      VI100_DcvUtil::r5V,    VI100_DcvUtil::r500mA,    1.5,       -1.5,  true,     true },
        { -2.9,    500e-3,    500e-3,   -500e-3,        0,    -2.9,      VI100_DcvUtil::r5V,    VI100_DcvUtil::r500mA,    1.5,       -1.5,  true,     true },
        {  -45,    -60e-3,     60e-3,    -60e-3,        0,     -45,      VI100_DcvUtil::r50V,   VI100_DcvUtil::r500mA,    1.5,        -45,  true,     false },
        {  -45,     60e-3,     60e-3,    -60e-3,        0,     -45,      VI100_DcvUtil::r50V,   VI100_DcvUtil::r500mA,    1.5,        -45,  true,     false },
        {   12,    200e-3,    200e-3,   -200e-3,       12,       0,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     15,         -3,  true,     false },
        {   12,   -200e-3,    200e-3,   -200e-3,       12,       0,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     15,         -3,  true,     false },
        {  -12,    200e-3,    200e-3,   -200e-3,        0,     -12,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     15,         -3,  true,     false },
        {  -12,   -200e-3,    200e-3,   -200e-3,        0,     -12,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     15,         -3,  true,     false },
        {   25,   -104e-3,    104e-3,    -40e-3,       25,       0,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     25,        -25, false,     false },
        {  -25,    104e-3,     40e-3,   -104e-3,        0,     -25,      VI100_DcvUtil::r25V,   VI100_DcvUtil::r500mA,     25,        -25, false,     false }
    };

    const int TESTID_SETUP_POSRAIL           = 10000;
    const int TESTID_SETUP_NEGRAIL           = 20000;
    const int TESTID_MEASURE_CHA_POSRAIL     = 30000;
    const int TESTID_MEASURE_CHB_POSRAIL     = 40000;
    const int TESTID_MEASURE_CHA_NEGRAIL     = 50000;
    const int TESTID_MEASURE_CHB_NEGRAIL     = 60000;
    const int TESTID_MEASURE_TEMPERATURE_CHA = 70000;
    const int TESTID_MEASURE_TEMPERATURE_CHB = 80000;
    const int TESTID_MEASURE_CURRENT_CHA     = 90000;
    const int TESTID_MEASURE_CURRENT_CHB     = 100000;
    const int TESTID_MEASURE_VOLTAGE_CHA     = 110000;
    const int TESTID_MEASURE_VOLTAGE_CHB     = 120000;
};

// ============================================================================
// Algorithm:
// 1) Setup the instrument.
//
// 3) If IForceVal is negative, measure positive rail value for CH_A, 
//    else measure negative rail value for CH_A, and vice-versa for CH_B.
//    a.Check against limits in excel sheet
// 4) Measure Both PA164 Temperature
//    a.Check against limits in excel sheet
// 5) Measure Current on chA (Both chA.ChB has the current)
//    a.Check against limits in excel sheet
// 6) Flip chA and chB (i.e. CH1 becomes chB and CH2 becomes chA).
// 7) Repeat for all setups.
// 8) Repeat for the rest of the sequential channels on the segment 
//   (i.e. 3 & 4, 5 & 6, .. 31 & 32).
// ============================================================================
// Instrument SetUp Flow:
//   1) chA = first sequential channel, chB = second sequential channel
//   2) SetRailsV(PinML(chA, chB), posRailSet, negRailSet)
//      VI.Wait(PinML(chA, chB))
//   3) MeasureRailValue(PinML(chA, chB), posRailMeas)
//      MeasureRailValue(PinML(chA, chB), negRailMeas)
//   4) if ((ABS(PosValMeas - PosRailSet) > (0.1*PosRailSet)) || (ABS(NegValMeas - NegRailSet) > (0.1*NegRailSet)))
//         Fail Test
//   5) Connect(PinML(chA, chB), CAL_BUS) // Use ConnectChannelSwitches and ConnectKelvinSwitches to implemented
//   6) Gate(PinML(chA, C_B), GATE_ON)
//   7) SetClamps(chA, iClampPos, iClampNeg)
//      SetClamps(chB, vClampPos, vClampNeg)
//   8) SetVRange(chA, vRange); // Combine setp (8) with step (10)
//      SetIRange(chB, iRange);
//   9) SetMeasureVRange(chA, vRange);
//      SetMeasureIRange(chB, iRange);
//   10)ForceV(chA, vForceVal)
//      ForceI(chB, iForceVal)
// ============================================================================

LTXC::DCVAPI::DiagStatus VI100_IVChannelCornerTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    bool skipSafetyCheck = false;
    DiagSupportLib::GetCharParameter("SkipSafetyCheck", skipSafetyCheck);

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getSafeAPins(iPins, viAPins, viAiPins, skipSafetyCheck);
    VI.SetTimeout(1.0);

    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    bool testPassed(true);
    int  testId(0);
    double delay1(1000);
    double delay2(5000);

    int verbose(0);
    bool getXmlDate = false;
    bool doEDVT = false;
    bool doAppend = false;
    auto dataPath = "/tmp";
    int  sampleSize(2048);
    double  pa164Offset(-111.0);
    double  fDacOffset(403.0);
    double posRailTwiddle(4.0);
    double negRailTwiddle(-3.3);
    // SW Driver initializes rails to +/-1.5V. The twiddle
    // factor puts the rails to -4.5/5.2V.
    double posRail(1.5+posRailTwiddle); //ForceV = 0 Rail Vs+
    double negRail(-1.5+negRailTwiddle); //ForceV = 0 Rail Vs-

    getXmlDate = DiagSupportLib::GetCharParameter("DoEDVT", doEDVT);//engineer mode
    if (getXmlDate == false) // Fail to get ".xml" data.
        doEDVT = false;

    if (doEDVT == true) {
        DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
        DiagSupportLib::GetCharParameter("DoAppend", doAppend);//engineer mode
    }
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", sampleSize);
    int setup(0);
    DiagSupportLib::GetCharParameter("Setup", setup);//for debug
    bool skipBalancedRailsTests(false);
    DiagSupportLib::GetCharParameter("SkipBalancedRailsTests", skipBalancedRailsTests);//for debug

    int meterType(1);
    int calInterval(0);
    std::string limName;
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

    double dummy(0.0);
    double railTolerance(0.0);
    double railToleranceOffset(0.5);
    double pa164TempExp(0.0);
    double pa164TempLoLim(0.0);
    double pa164TempHiLim(0.0);
    DiagSupportLib::GetTaskLimits("RailTolerance", railTolerance, dummy, dummy, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("PA164Temperature", pa164TempExp, pa164TempLoLim, pa164TempHiLim, 0.0, 0.0, 0.0); //TODO: expValue should update
    DiagSupportLib::GetTaskLimits("PA164Offset", pa164Offset, dummy, dummy, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("ForceDacOffset", fDacOffset, dummy, dummy, 0.0, 0.0, 0.0);
    
    std::stringstream filePath;
    filePath << dataPath << "/Continuous_High_Power_Dissipation.csv";

    UTL::PinML oddPinML;
    UTL::PinML evenPinML;
    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    utl_IPinML oddCorrespondIPinML;
    utl_IPinML evenCorrespondIPinML;
    if(doEDVT) {
        std::ofstream myFile;
        if (doAppend)
            myFile.open(filePath.str(), fstream::app);
        else
            myFile.open(filePath.str());

        myFile << "ElapsedTime(us),Setup,Slot,ChA,ChB,posRailMeas,negRailMeas,ChATempMeas,ChBTempMead,fdacTempMeas" << std::endl;
        myFile.close();
    }
    
    VI.Initialize(viAPins); // Initialization
    
    UTL::PinML pairPinML;
    utl_IPinML pairIPinML;
    VI100_DcvUtil::GetPairPins(viAiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
    pairPinML = oddPinML + evenPinML;
    pairIPinML = UTL_GetInternalPinML(pairPinML);

    // Iterate over pair channel
    for (int pairChIdx = 0; pairChIdx < MAX_CHANNELS_PER_SEGMENT/2; ++pairChIdx) {

        // Filter odd/even channal as chA/B. Segment execute in parallel
        std::vector<int> rsrcIdxOneOddPerSeg;
        std::vector<int> rsrcIdxOneEvenPerSeg;
        std::vector<int> rsrcIdxOddCorrespondPin;
        std::vector<int> rsrcIdxEvenCorrespondPin;

        for (int segIdx =0; segIdx < MAX_SEGMENTS_PER_BOARD_32; ++segIdx) {
            // e.g. segIdx=0/pairChIdx=1: oddIdx=0*16*2+1*2*2=4
            // e.g. segIdx=1/pairChIdx=1: oddIdx=1*16*2+1*2*2=36
            int oddIdx  = segIdx*MAX_CHANNELS_PER_BOARD_16*NUM_RESOURCES_PER_CHANNEL + pairChIdx*NUM_RESOURCES_PER_CHANNEL*2/*pair=2*Ch*/;
            int evenIdx = segIdx*MAX_CHANNELS_PER_BOARD_16*NUM_RESOURCES_PER_CHANNEL + pairChIdx*NUM_RESOURCES_PER_CHANNEL*2/*pair=2*Ch*/ + NUM_RESOURCES_PER_CHANNEL/*even Ch*/;
            int oddCorrespond(0);
            int evenCorrespond(0);
            if(oddIdx/8 == 0 || oddIdx/8 == 2 || oddIdx/8 == 4 || oddIdx/8 == 6) {
                oddCorrespond = oddIdx + 8;
                evenCorrespond = evenIdx + 8;
            }
            rsrcIdxOneOddPerSeg.push_back (oddIdx);
            rsrcIdxOneEvenPerSeg.push_back(evenIdx);
            if(oddIdx/8 == 0 || oddIdx/8 == 2 || oddIdx/8 == 4 || oddIdx/8 == 6) {
                rsrcIdxOddCorrespondPin.push_back(oddCorrespond);
                rsrcIdxEvenCorrespondPin.push_back(evenCorrespond);
            }
        }
        // If pairChIdx is empty for all segment, then continue with next loop
        //if (rsrcIdxOneOddPerSeg.size() == 0)
        //    continue;

        PinGroupFilter filtGrpOdd(pairIPinML, rsrcIdxOneOddPerSeg);
        PinGroupFilter filtGrpEven(pairIPinML, rsrcIdxOneEvenPerSeg);
        PinGroupFilter filtGrpOddCorrspond(pairIPinML, rsrcIdxOddCorrespondPin);
        PinGroupFilter filtGrpEvenCorrspond(pairIPinML, rsrcIdxEvenCorrespondPin);

        oddIPinML  = filtGrpOdd.PinMLGroup();
        evenIPinML = filtGrpEven.PinMLGroup();
        oddCorrespondIPinML  = filtGrpOddCorrspond.PinMLGroup();
        evenCorrespondIPinML  = filtGrpEvenCorrspond.PinMLGroup();

        int setUpCnt(0);
        // Instruments setup
        int msgFlag(0);
        for (const auto &setUpIdx : setUpVec) {
            ++setUpCnt;
            if(setup != 0 && setup != setUpCnt)
               continue;
            if(skipBalancedRailsTests == true && setUpIdx.autoRails == false)
                continue;
            if ((oddIPinML.GetNumPins() == 0 || evenIPinML.GetNumPins() == 0 || oddIPinML.GetNumPins() != evenIPinML.GetNumPins()) && setUpIdx.autoRails == true) {
                int slot(0);
                int chan(0);
                if (oddIPinML.GetNumPins() > evenIPinML.GetNumPins()) {
                    utl_IPinMLIter rIter = oddIPinML.Begin();
                    slot = (*rIter).GetBoardSlot();
                    chan = (*rIter).GetBoardChannel() + 1;
                }
                else if (evenIPinML.GetNumPins() > oddIPinML.GetNumPins()) {
                    utl_IPinMLIter rIter = evenIPinML.Begin();
                    slot = (*rIter).GetBoardSlot();
                    chan = (*rIter).GetBoardChannel() + 1;
                }
                if(msgFlag == 0 && slot != 0)
                    std::cout << "Non-Pair Channel(Slot=" << slot << ",Chan=" << chan << ") Have Been Detected And Skipped Test."  << std::endl;
                msgFlag += 1;
                continue;
            }
            // For ChA and ChB swap
            int swapCount(2);
            if(setUpIdx.autoRails == false)
                swapCount = 4;
            for(int i = 0; i < swapCount; ++i) {

                UTL::PinML pinMLSegChA;
                UTL::PinML pinMLSegChB;
                UTL::PinML pinMLSegPairCh;

                utl_IPinML iPinsSegChA;
                utl_IPinML iPinsSegChB;
                utl_IPinML iPinsSegPairCh;

                if (i == 0 && setUpIdx.autoRails == true) { // ChA=Odd Ch , ChB=Even Ch
                    pinMLSegChA = UTL_GetPinMLFromPgid(oddIPinML.GetPgid());
                    pinMLSegChB = UTL_GetPinMLFromPgid(evenIPinML.GetPgid());
                }
                else if (i == 1 && setUpIdx.autoRails == true) {        // ChA=Even Ch, ChB=Odd Ch
                    pinMLSegChA = UTL_GetPinMLFromPgid(evenIPinML.GetPgid());
                    pinMLSegChB = UTL_GetPinMLFromPgid(oddIPinML.GetPgid());
                }
                else if ((i == 0 || i == 1) && setUpIdx.autoRails == false) {
                    if (i == 0 && oddIPinML.GetNumPins() == oddCorrespondIPinML.GetNumPins() && oddIPinML.GetNumPins() != 0 && oddCorrespondIPinML.GetNumPins() != 0) {
                        pinMLSegChA = UTL_GetPinMLFromPgid(oddIPinML.GetPgid());
                        pinMLSegChB = UTL_GetPinMLFromPgid(oddCorrespondIPinML.GetPgid());
                    }
                    else if (i == 1 && oddIPinML.GetNumPins() == oddCorrespondIPinML.GetNumPins() && oddIPinML.GetNumPins() != 0 && oddCorrespondIPinML.GetNumPins() != 0) {
                        pinMLSegChA = UTL_GetPinMLFromPgid(oddCorrespondIPinML.GetPgid());
                        pinMLSegChB = UTL_GetPinMLFromPgid(oddIPinML.GetPgid());
                    }
                    else {
                        int slot(0);
                        int chan(0);
                        if (oddIPinML.GetNumPins() > oddCorrespondIPinML.GetNumPins()) {
                            utl_IPinMLIter rIter = oddIPinML.Begin();
                            slot = (*rIter).GetBoardSlot();
                            chan = (*rIter).GetBoardChannel() + 1;
                        }
                        else if (oddCorrespondIPinML.GetNumPins() > oddIPinML.GetNumPins()) {
                            utl_IPinMLIter rIter = oddCorrespondIPinML.Begin();
                            slot = (*rIter).GetBoardSlot();
                            chan = (*rIter).GetBoardChannel() + 1;
                        }
                        if(msgFlag == 0 && slot != 0 && ((chan-1)/4 == 0 || (chan-1)/4 == 2 || (chan-1)/4 == 4 || (chan-1)/4 == 6)) {
                            std::cout << "odd balance" << std::endl;
                            std::cout << "Non-Pair Channel. Have Been Detected And Skipped Test."  << std::endl;
                        }
                        msgFlag += 1;
                        continue;
                    }
                }
                else if ((i == 2 || i == 3) && setUpIdx.autoRails == false) {
                    if (i == 2 && evenIPinML.GetNumPins() == evenCorrespondIPinML.GetNumPins() && evenIPinML.GetNumPins() != 0 && evenCorrespondIPinML.GetNumPins() != 0) {
                        pinMLSegChA = UTL_GetPinMLFromPgid(evenIPinML.GetPgid());
                        pinMLSegChB = UTL_GetPinMLFromPgid(evenCorrespondIPinML.GetPgid());
                    }
                    else if (i == 3 && evenIPinML.GetNumPins() == evenCorrespondIPinML.GetNumPins() && evenIPinML.GetNumPins() != 0 && evenCorrespondIPinML.GetNumPins() != 0) {
                        pinMLSegChA = UTL_GetPinMLFromPgid(evenCorrespondIPinML.GetPgid());
                        pinMLSegChB = UTL_GetPinMLFromPgid(evenIPinML.GetPgid());
                    }
                    else {
                        int slot(0);
                        int chan(0);
                        if (evenIPinML.GetNumPins() > evenCorrespondIPinML.GetNumPins()) {
                            utl_IPinMLIter rIter = evenIPinML.Begin();
                            slot = (*rIter).GetBoardSlot();
                            chan = (*rIter).GetBoardChannel() + 1;
                        }
                        else if (evenCorrespondIPinML.GetNumPins() > evenIPinML.GetNumPins()) {
                            utl_IPinMLIter rIter = evenCorrespondIPinML.Begin();
                            slot = (*rIter).GetBoardSlot();
                            chan = (*rIter).GetBoardChannel() + 1;
                        }
                        if(msgFlag == 0 && slot != 0 && ((chan-1)/4 == 0 || (chan-1)/4 == 2 || (chan-1)/4 == 4 || (chan-1)/4 == 6)) {
                            std::cout << "even balance" << std::endl;
                            std::cout << "Non-Pair Channel. Have Been Detected And Skipped Test."  << std::endl;
                        }
                        msgFlag += 1;
                        continue;
                    }
                }
                
                if (setUpIdx.autoRails == false) {
                    //std::cout << "pinMLSegChA: " << pinMLSegChA << std::endl;
                    //std::cout << "pinMLSegChB: " << pinMLSegChB << std::endl;
                    VI.SetClampsI(pinMLSegPairCh, 0.005, -0.005);
                    //DCV::GenericDlog::DLogPassMessage(100, 0, 0, "test", "");
                    VI.SetRailsV(pinMLSegChA, 25, -25, VI_RAILS_BALANCED);
                    VI.EnableAutomaticRails(pinMLSegChB);
                    Cosmos::MicroSecDelay::wait(10000); // 10ms delay
                }
                else {
                  VI.EnableAutomaticRails(pinMLSegPairCh);
                  Cosmos::MicroSecDelay::wait(10000); // 10ms delay
                }

                pinMLSegPairCh += pinMLSegChA;
                pinMLSegPairCh += pinMLSegChB;

                iPinsSegChA = UTL_GetInternalPinML(pinMLSegChA);
                iPinsSegChB  = UTL_GetInternalPinML(pinMLSegChB);
                iPinsSegPairCh  = UTL_GetInternalPinML(pinMLSegPairCh);
                
                // To record chA/B channel Id
                int chIdSeg1ChA(-1);
                int chIdSeg2ChA(-1);
                int chIdSeg1ChB(-1);
                int chIdSeg2ChB(-1);
                for (utl_IPinMLIter rIter = iPinsSegChA.Begin(); !rIter.End(); ++rIter) {
                    int chan = (*rIter).GetBoardChannel() + 1;
                    if (chan < MAX_CHANNELS_PER_SEGMENT)
                        chIdSeg1ChA = chan;
                    else
                        chIdSeg2ChA = chan;
                }
                for (utl_IPinMLIter rIter = iPinsSegChB.Begin(); !rIter.End(); ++rIter) {
                    int chan = (*rIter).GetBoardChannel() + 1;
                    if (chan < MAX_CHANNELS_PER_SEGMENT)
                        chIdSeg1ChB = chan;
                    else
                        chIdSeg2ChB = chan;
                }
                VI.Force(pinMLSegPairCh, VI_FORCE_V, 0, setUpIdx.vRange, setUpIdx.iRange, setUpIdx.iClampPos, setUpIdx.iClampNeg, UTL_VOID);
                Cosmos::MicroSecDelay::wait(3000); // 3ms delay
                FloatM1D getRailVmax = VI.GetRailVmax(pinMLSegChA);
                FloatM1D getRailVmin = VI.GetRailVmin(pinMLSegChA);
                //VI.SetClampsV(viAPins, 0.0, 0.0);
                VI.SetMeasureSamples(pinMLSegPairCh, sampleSize);

                FloatM1D railMaxMeas(iPinsSegChA.GetNumPins(), 0.0);
                FloatM1D railMinMeas(iPinsSegChA.GetNumPins(), 0.0);

                const Core::Resource pairRsrc(iPinsSegChA.GetFilteredTesterBusResource());

                // Read Rail Value to check rail setting
                for (Core::SegmentRsrcIter segItr(pairRsrc); !segItr.atEnd(); ++segItr) {
                  
                    // Set Averages to 256
                    // TODO: Maybe better to handle this in FW
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(*segItr);
                    reg.write(XADC_CSR, XADC_CSR_AVG_WE | XADC_CSR_AVG);

                    int slot = (*segItr).getSlotId();
                    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {

                        int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                        int modChan = chan % 16;
                        if (modChan == 0)
                          modChan = 16;                        
                        //std::cout << "Chan: " << chan << std::endl;

                        std::stringstream setUpPosRailMsg;
                        std::stringstream setUpNegRailMsg;
                        //reg.setResource(*rItr);

                        double xdacPosRail(-1.0);
                        double xdacNegRail(-1.0);
                        int    chIdOffset(i); // To make a distinction of chA/chB

                        if (setUpIdx.autoRails == true) {
                          setUpPosRailMsg << "Positive Rail" << " (Setup" << setUpCnt << " AutoRails)";
                          setUpNegRailMsg << "Negative Rail" << " (Setup" << setUpCnt << " AutoRails)";
                        }
                        else {
                          setUpPosRailMsg << "Positive Rail" << " (Setup" << setUpCnt << " BalancedRails)";
                          setUpNegRailMsg << "Negative Rail" << " (Setup" << setUpCnt << " BalancedRails)";
                        }

                        if(getRailVmax[SITE_1][0] > 45)
                            posRail = 45.0 + posRailTwiddle;
                        else
                            posRail = getRailVmax[SITE_1][0] + posRailTwiddle;
                        negRail = getRailVmin[SITE_1][0] + negRailTwiddle;

                        int muxSel = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((modChan-1) / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                        //std::cout << "Chan: " << chan  << " modChan: " << modChan << " muxSel: " << std::hex << muxSel << std::dec << std::endl;
                        if (verbose > 1) std::cout << "Pos Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                        reg.write(XADC_CSR, muxSel); // Select Pos Rail Readback
                        Cosmos::MicroSecDelay::wait(delay1);

                        // Write XADC_READ_P to set the address pointer for the read location
                        int addr(((modChan-1) / 4) + 16 );
                        reg.write(SEG1::VIC::XADC_READ_P, addr); // Positive Rail
                        Cosmos::MicroSecDelay::wait(delay2); 
                        //std::cout << " Positive Rail: " << addr  << std::endl;
                        xdacPosRail = (reg.read(XADC_READ) & XADC_READ_VAL) * VI100_DcvUtil::posRailLsb + VI100_DcvUtil::posRailOffset;

                        if (VI100_DcvUtil::isSim())
                            xdacPosRail = posRail;

                        testPassed &= GenericDlog::DLog(
                            /* testID   */ setUpCnt * 100 + TESTID_SETUP_POSRAIL + chIdOffset,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ xdacPosRail,
                            /* expected */ posRail,
                            /* loLim    */ posRail * (1.0 - railTolerance) - railToleranceOffset,
                            /* hiLim    */ posRail * (1.0 + railTolerance) + railToleranceOffset,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ setUpPosRailMsg.str().c_str());

                        muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((((modChan-1) / 4 + 24)) << XADC_CSR_DBG_AMUX_OFFSET);
                        if (verbose > 1) std::cout << "Neg Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                        reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
                        Cosmos::MicroSecDelay::wait(delay1);

                        addr = ((modChan-1) / 4) + 24;
                        reg.write(SEG1::VIC::XADC_READ_P, addr); // Negtive Rail
                        Cosmos::MicroSecDelay::wait(delay2);
                        xdacNegRail = (reg.read(XADC_READ) & XADC_READ_VAL) * VI100_DcvUtil::negRailLsb + VI100_DcvUtil::negRailOffset;
                        //std::cout << " Negative Rail: " << addr  << std::endl;

                        if (VI100_DcvUtil::isSim())
                            xdacNegRail = negRail;

                        testPassed &= GenericDlog::DLog(
                            /* testID   */ setUpCnt * 100 + TESTID_SETUP_NEGRAIL + chIdOffset,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ xdacNegRail,
                            /* expected */ negRail,
                            /* loLim    */ negRail * (1.0 + railTolerance) - railToleranceOffset,
                            /* hiLim    */ negRail * (1.0 - railTolerance) + railToleranceOffset,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ setUpNegRailMsg.str().c_str());

                    } // RsrcItemIter
                } // SegmentRsrc
                
                double runTime = 0.05;//50ms
                double smpleDelay = 0.0001;//100us
                int samples = runTime / smpleDelay;

                FloatM1D chATempMeasArr(samples, 0.0);
                FloatM1D chBTempMeasArr(samples, 0.0);
                FloatM1D fdacTempMeasArr(samples, 0.0);
                FloatM1D posRailMeasArr(samples, 0.0);
                FloatM1D negRailMeasArr(samples, 0.0);
                deque <double> timeStamp;
                UnsignedM1D alarmMask, alarmUnmask;
                alarmMask = UnsignedM1D(pinMLSegPairCh.GetNumPins(), VI_ALARM_ALLBITS & (~VI_ALARM_GATE));
                alarmUnmask = UnsignedM1D(pinMLSegPairCh.GetNumPins(), UTL_VOID);
                VI.ManageAlarms(pinMLSegPairCh, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
                VI.ReadAlarms(pinMLSegPairCh);

                VI100_DcvUtil::SafeMode(pinMLSegPairCh);
                VI.SetClampsV(pinMLSegChB, 1.25, -1.25);
                VI.Gate(pinMLSegChA, VI_GATE_OFF_LOZ);
                VI.Gate(pinMLSegChB, VI_GATE_OFF_HIZ);
                // Need to make sure Busy is not active before writing
                // to Connect block! VI.Wait() is required
                BoolM1D timedOut = VI.Wait(pinMLSegPairCh);
                if (timedOut.AnyEqual(true)) {
                  if (verbose) std::cout << "****VI.Wait() Timed Out After GateOff****\n";
                  VI.ReadAlarms(pinMLSegPairCh);//clear alarm status 
                }

                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(pinMLSegPairCh, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(pinMLSegPairCh, VI100_DcvUtil::r500nA);

                if (setUpIdx.useCalbus) {
                  VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
                  VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                  VI100_DcvUtil::ConnectVI100CalResistor(iPinsSegPairCh, 1e6, VI100_DcvUtil::CONNECT);
                }
                else {
                  // Establish Kelvin point on FV pins
                  VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
                  VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                }

                VI.SetMeasureIRange(pinMLSegPairCh, setUpIdx.iRange);
                VI.SetMeasureVRange(pinMLSegPairCh, setUpIdx.vRange);

                VI.SetBandwidth(pinMLSegChA, 80e3);
                VI.SetBandwidth(pinMLSegChB, 80e3);
                
                VI.SetClampsI(pinMLSegChA, setUpIdx.iClampPos, setUpIdx.iClampNeg);
                VI.SetClampsV(pinMLSegChB, setUpIdx.vClampPos, setUpIdx.vClampNeg);
                
                VI.ForceV(pinMLSegChA, setUpIdx.vForceVal, setUpIdx.vRange);
                VI.ForceI(pinMLSegChB, setUpIdx.iForceVal, setUpIdx.iRange);
                
                bool fwDebug (false);
                VI.ClearMeasurements(pinMLSegPairCh);                
                if(fwDebug) {
                  for (Core::SegmentRsrcIter segItr(iPinsSegPairCh.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    Core::Register &reg(hwc.getRegister());    
                    reg.setResource(*segItr);
                    reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | SETTLE_CTL_CAPTURE_EN);
                  }
                }
                VI.ManageAlarms(pinMLSegPairCh, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
                VI.ReadAlarms(pinMLSegPairCh);

                VI.Gate(pinMLSegPairCh, VI_GATE_ON);
                timedOut = VI.Wait(pinMLSegPairCh);
                if (timedOut.AnyEqual(true)) {
                  if (verbose) std::cout << "****VI.Wait() Timed Out After GateOn!!****\n";
                  VI.ReadAlarms(pinMLSegPairCh);//clear alarm status 
                }
                if(fwDebug) {
                  DCV::GenericDlog::DLogPassMessage(0, 0, 0, "DoActiveSettleDumpHere", "AfterCapture");
                  for (Core::SegmentRsrcIter segItr(iPinsSegPairCh.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                    Core::Register &reg(hwc.getRegister());    
                    reg.setResource(*segItr);
                    reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE);
                  }
                }

#if 0 // To dump Measure Samples
                FloatM2D capVResult(pinMLSegPairCh.GetNumPins(),sampleSize); 
                const double simV = 0.25; // Simulation data
                VI.ClearMeasurements(pinMLSegPairCh);
                VI.StartMeasure(pinMLSegPairCh, VI_MEASURE_V, VI_MEASURE_SAMPLES, setUpIdx.vRange, sampleSize, UTL_VOID);
                VI.ReadMeasureSamples(pinMLSegPairCh, capVResult, simV);
                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "After Capture Samples", "After Samples Capture");
#endif
#if 0 // To Debug FW Vclamp and Gate issue
                for (Core::RsrcItemIter rItr(iPinsSegChB.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
                  int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                  int slott = (*rItr).getSlotId();                    
                  //std::cout << "Chan: " << chan << std::endl;                            
                  Core::Register &reg(hwc.getRegister());
                  reg.setResource(*rItr);
                  unsigned vclCor(0), vclRef(0), fvMode(0);
                  for (int i(0); i < 1; ++i) {
                    vclRef = reg.read(VCL_REF);
                    vclCor = reg.read(VCL_COR);
                    fvMode = reg.read(DBG_CHAN_SE);
                    if ((vclCor == 0) || (vclCor == 0x80000000)){
                      std::cout << "Slot: " << slott << " Chan: " << chan << " VCL_REF: 0x" << std::hex << vclRef << " VCL_COR: 0x" << vclCor << std::dec << std::endl;
                      std::cout << "**********HIT VCL_COR=0**********" << std::endl;
                    }
                    if (fvMode & DBG_CHAN_SE_FV) {
                      std::cout << "Slot: " << slott << " Chan: " << chan << " DBG_CHAN_SE: 0x" << std::hex << fvMode << std::dec << std::endl;
                      std::cout << "**********HIT FvMode = 1**********" << std::endl;
                    }
                  }
                }
#endif


                // Read what the API is programming for the Rails
                // Read ChB since it is the last channel that updates for this
                // bank (both channels will have same Rails, as it is 1 per bank)
                FloatM1D railVmax = VI.GetRailVmax(pinMLSegChB);
                FloatM1D railVmin = VI.GetRailVmin(pinMLSegChB);

                //std::cout << "railVmax: " << railVmax[SITE_1][0] << std::endl;
                //std::cout << "railVmin: " << railVmin[SITE_1][0] << std::endl;

                int endcount = 0;
                if(doEDVT)
                    endcount = samples;
                else
                    endcount = 1;
                int driveCh(0);
                int loadCh(0);

                for (Core::SlotRsrcIter slotItr(pairRsrc); !slotItr.atEnd(); ++slotItr) { // Dump data per slot

                    int slot = (*slotItr).getSlotId();
                    for(int count = 0; count < endcount; ++count) {
                        
                        LTXC::Cosmos::CpuTickTime startTime;

                        if(doEDVT) {
                          // Read rail value
                          for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {

                            int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                            //std::cout << "Chan: " << chan << std::endl;                            
                            int modChan = chan % 16;
                            if (modChan == 0)
                              modChan = 16;   
                            std::stringstream measTempMsg;
                            Core::Register &reg(hwc.getRegister());
                            reg.setResource(*rItr);

                            double valXdacRead(-1);
                            double expVal(0.0);
                            double loLim(0.0);
                            double hiLim(0.0);
                            bool   readPosRail(false);
                            std::stringstream measRailMsg;
                            measRailMsg.str("");
                            measRailMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A:";
                            // If IForceVal is negative, measure positive rail value for CH_A,
                            // else measure negative rail value for CH_A, and vice-versa for CH_B.
                            if (setUpIdx.iForceVal < 0) {
                              if (chan == chIdSeg1ChA || chan == chIdSeg2ChA) {
                                readPosRail = true;
                                measRailMsg << " ChA Positive Rail";
                                testId = setUpCnt * 100 + TESTID_MEASURE_CHA_POSRAIL;
                              }
                              else if (chan == chIdSeg1ChB || chan == chIdSeg2ChB) {
                                readPosRail = false;
                                measRailMsg << " ChB Negative Rail";
                                testId = setUpCnt * 100 + TESTID_MEASURE_CHB_NEGRAIL;
                              }
                            }
                            else {
                              if (chan == chIdSeg1ChA || chan == chIdSeg2ChA) {
                                readPosRail = false;
                                measRailMsg << " ChA Negative Rail";
                                testId = setUpCnt * 100 + TESTID_MEASURE_CHA_NEGRAIL;
                              }
                              else if (chan == chIdSeg1ChB || chan == chIdSeg2ChB) {
                                readPosRail = true;
                                measRailMsg << " ChB Positive Rail";
                                testId = setUpCnt * 100 + TESTID_MEASURE_CHB_POSRAIL;
                              }
                            }

                            if (readPosRail == true) {
                              int muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (((modChan-1) / 4) << XADC_CSR_DBG_AMUX_OFFSET);
                              if (verbose > 1) std::cout << "Pos Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                              reg.write(XADC_CSR, muxSel); // Select Pos Rail Readback
                              Cosmos::MicroSecDelay::wait(delay1);

                              int addr(((modChan-1) / 4) + 16 );
                              reg.write(SEG1::VIC::XADC_READ_P, addr); // XADC_READ_P address start from 16 (positive rail)
                              Cosmos::MicroSecDelay::wait(delay2);
                              valXdacRead = (reg.read(XADC_READ) & XADC_READ_VAL) * VI100_DcvUtil::posRailLsb + VI100_DcvUtil::posRailOffset;
                              //std::cout << " Positive Rail: " << addr  << std::endl;

                              double expectedRail =  railVmax[SITE_1][0] + posRailTwiddle;
                              // Positive programmable rail only goes up to ~48V FS.
                              if (railVmax[SITE_1][0] > 45)
                                expectedRail = 45 + posRailTwiddle;


                              if (VI100_DcvUtil::isSim())
                                valXdacRead = expectedRail;

                              posRailMeasArr[SITE_1][count] = valXdacRead;
                              expVal = expectedRail;
                              loLim  = expVal - (fabs(expVal) * railTolerance) - railToleranceOffset;
                              hiLim  = expVal + (fabs(expVal) * railTolerance) + railToleranceOffset;
                            }
                            else {
                              int muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((((modChan-1) / 4 + 24)) << XADC_CSR_DBG_AMUX_OFFSET);
                              if (verbose > 1) std::cout << "Neg Rail Select: " << std::hex << muxSel << std::dec << std::endl;
                              reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
                              Cosmos::MicroSecDelay::wait(delay1);

                              int addr(((modChan-1) / 4) + 24 );
                              reg.write(SEG1::VIC::XADC_READ_P, addr); // XADC_READ_P address start from 24 (negative rail)
                              Cosmos::MicroSecDelay::wait(delay2); 
                              valXdacRead = (reg.read(XADC_READ) & XADC_READ_VAL) * VI100_DcvUtil::negRailLsb + VI100_DcvUtil::negRailOffset;
                              //std::cout << " Negative Rail: " << addr  << std::endl;
                              
                              double expectedRail =  railVmin[SITE_1][0] + negRailTwiddle;

                              if (VI100_DcvUtil::isSim())
                                valXdacRead = expectedRail;

                              negRailMeasArr[SITE_1][count] = valXdacRead;
                              expVal = expectedRail;
                              loLim  = expVal - (fabs(expVal) * railTolerance) - railToleranceOffset;
                              hiLim  = expVal + (fabs(expVal) * railTolerance) + railToleranceOffset;
                            }

                            if(count == 0) {
                              testPassed &= GenericDlog::DLog(
                                  /* testID   */ testId,
                                  /* slot     */ slot,
                                  /* chan     */ chan,
                                  /* value    */ valXdacRead,
                                  /* expected */ expVal,
                                  /* loLim    */ loLim,
                                  /* hiLim    */ hiLim,
                                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                  /* units    */ DCV::DLOG_UNIT_VOLT,
                                  /* comment  */ measRailMsg.str().c_str());
                            }
                          } // RsrcItemIter
                        }
                        // Measure Both PA164 Temperature:
                        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
    
                            int chan = (rItr.getInstrRelativeId() / NUM_RESOURCES_PER_CHANNEL) + 1;
                            int modChan = chan % 16;
                            if (modChan == 0)
                              modChan = 16;   
                            std::stringstream measTempMsg;
                            measTempMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A:";
                            Core::Register &reg(hwc.getRegister());
                            reg.setResource(*rItr);

                            if (chan == chIdSeg1ChA || chan == chIdSeg2ChA) {
                                measTempMsg << " ChA Temperature";
                                testId = setUpCnt * 100 + TESTID_MEASURE_TEMPERATURE_CHA;
                                driveCh = chan;
                            }
                            else if (chan == chIdSeg1ChB || chan == chIdSeg2ChB) {
                                measTempMsg << " ChB Temperature";
                                testId = setUpCnt * 100 + TESTID_MEASURE_TEMPERATURE_CHB;
                                loadCh = chan;
                            }
    
                            double valXdacRead(-1);
    
                            int muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((modChan-1) << XADC_CSR_DBG_AMUX_OFFSET);
                            if (verbose > 1) std::cout << "PA164 Select: " << std::hex << muxSel << std::dec << std::endl;
                            reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
                            Cosmos::MicroSecDelay::wait(delay1); 

                            // Write XADC_READ_P to set the address pointer for the read location
                            reg.write(SEG1::VIC::XADC_READ_P, modChan - 1 ); // XADC_READ_P address start from 0
                            Cosmos::MicroSecDelay::wait(delay2); 
                            valXdacRead = (reg.read(XADC_READ) & XADC_READ_VAL) * XADC_READ_VAL_LSB_arr[0] + pa164Offset;
    
                            if (VI100_DcvUtil::isSim())
                                valXdacRead = pa164TempExp;
    
                            if(count == 0) {
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ testId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ valXdacRead,
                                    /* expected */ pa164TempExp,
                                    /* loLim    */ pa164TempLoLim,
                                    /* hiLim    */ pa164TempHiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                                    /* comment  */ measTempMsg.str().c_str());
                            }
                            if ((chan == chIdSeg1ChA) || (chan == chIdSeg2ChA))
                                chATempMeasArr[SITE_1][count] = valXdacRead;
                            else if ((chan == chIdSeg1ChB) || (chan == chIdSeg2ChB))
                                chBTempMeasArr[SITE_1][count] = valXdacRead;
                            if(doEDVT) {
                              int muxSel =  XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | ((12) << XADC_CSR_DBG_AMUX_OFFSET);
                              if (verbose > 1) std::cout << "PA164 Select: " << std::hex << muxSel << std::dec << std::endl;
                              reg.write(XADC_CSR, muxSel); // Select Neg Rail Readback
                              Cosmos::MicroSecDelay::wait(delay1); 

                              int addr = (modChan-1) / 4 + 28;
                              reg.write(SEG1::VIC::XADC_READ_P, addr); // XADC_READ_P address start from 28
                              Cosmos::MicroSecDelay::wait(delay2); 
                              valXdacRead = (reg.read(XADC_READ) & XADC_READ_VAL) * XADC_READ_VAL_LSB_arr[3] + fDacOffset;
                              if (VI100_DcvUtil::isSim())
                                fdacTempMeasArr[SITE_1][count] = pa164TempExp;
                              else
                                fdacTempMeasArr[SITE_1][count] = valXdacRead;
                            }
                        } // RsrcItemIter

                        LTXC::Cosmos::CpuTickTime endTime;
                        double elapsedTime((endTime.time(startTime)) * 1e+6);
                        // For count(0) is differ(because of datalog), therefore hard core "0" for count(0)
                        if (count == 0)
                            timeStamp.push_back(0);
                        else
                            timeStamp.push_back(elapsedTime);
                    } //count

                    if(doEDVT) {

                        std::ofstream myFile;
                        myFile.open(filePath.str(), fstream::app);
                    
                        for (int pdx(0); pdx < endcount; ++pdx) {
                            myFile << timeStamp.front() << "," << setUpCnt << "," << slot << "," << driveCh << "," << loadCh 
                            << "," << posRailMeasArr[SITE_1][pdx] << "," << negRailMeasArr[SITE_1][pdx]
                            << "," << chATempMeasArr[SITE_1][pdx] << "," << chBTempMeasArr[SITE_1][pdx]
                            << "," << fdacTempMeasArr[SITE_1][pdx] << std::endl;
                            timeStamp.pop_front();
                        }
                        myFile.close();
                    }
                } // SlotRsrcIter


#ifdef DEBUG_DELAY
                // 50mS needed to avoid clamp slew
                // TODO: FIXME
                //Cosmos::MicroSecDelay::wait(100000); // 50ms delay
#if 0
                int samplesToCapt(8192);
                int avgs(512);
                VI.SetMeasureSamples(pinMLSegChA, samplesToCapt);
                VI.SetSamplesAverageCount(pinMLSegChA, avgs);
                FloatM2D measureVData(pinMLSegChA.GetNumPins(),samplesToCapt, 0.0);
                FloatM2D simData(pinMLSegChA.GetNumPins(),samplesToCapt, 0.0);
                double acqTime = GetAcqTime(samplesToCapt, avgs, 1.5e-6, false);
                VI.SetTimeout(acqTime);
                VI.MeasureVSamples(pinMLSegChA, measureVData, simData);
                BoolM1D timedOut = VI.Wait(pinMLSegChA);
                if (timedOut[SITE_1][0])
                  std::cout << "Timed Out!!\n";
                std::stringstream dataPath;
                dataPath << "/tmp/Idata1.csv"; 
                VI100_DcvUtil::DumpCapture(measureVData[SITE_1][0], dataPath.str().c_str()); 
#endif
#endif
                double fvGainSpec(0.0);
                double fvOffsetSpec(0.0);
                double mvGainSpec(0.0);
                double mvOffsetSpec(0.0);
                std::stringstream limitName;
                double dummyVar(0);
                limitName << "FvOffsetSpec_" << setUpIdx.vRange << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FvGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MvOffsetSpec_" << setUpIdx.vRange << "V" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MvGainSpec" << limName; 
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                
                double fiGainSpec(0.0);
                double fiOffsetSpec(0.0);
                double miGainSpec(0.0);
                double miOffsetSpec(0.0);
                double miCmrrSpec(0.0);
                double fiCmrrSpec(0.0);

                limitName.str("");
                limitName << "FIGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(setUpIdx.iRange) << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MIGainSpec" << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(setUpIdx.iRange) << limName;
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "MI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(setUpIdx.iRange);
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrSpec, 0.0, 0.0, 0.0);
                limitName.str("");
                limitName << "FI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(setUpIdx.iRange);
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiCmrrSpec, 0.0, 0.0, 0.0);
                
                // Measure Current on chA
                std::stringstream measCurrentMsg;
                measCurrentMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A: ChA Current";
                double chAMiLoLim = -setUpIdx.iForceVal - (fabs(setUpIdx.iForceVal) * fiGainSpec + fiOffsetSpec) - (fabs(setUpIdx.iForceVal) * miGainSpec + miOffsetSpec) - (fabs(setUpIdx.vForceVal) * (miCmrrSpec + fiCmrrSpec));
                double chAMiHiLim = -setUpIdx.iForceVal + (fabs(setUpIdx.iForceVal) * fiGainSpec + fiOffsetSpec) + (fabs(setUpIdx.iForceVal) * miGainSpec + miOffsetSpec) + (fabs(setUpIdx.vForceVal) * (miCmrrSpec + fiCmrrSpec));
                double chBMiLoLim = setUpIdx.iForceVal - (fabs(setUpIdx.iForceVal) * fiGainSpec + fiOffsetSpec) - (fabs(setUpIdx.iForceVal) * miGainSpec + miOffsetSpec) - (fabs(setUpIdx.vForceVal) * (miCmrrSpec + fiCmrrSpec));
                double chBMiHiLim = setUpIdx.iForceVal + (fabs(setUpIdx.iForceVal) * fiGainSpec + fiOffsetSpec) + (fabs(setUpIdx.iForceVal) * miGainSpec + miOffsetSpec) + (fabs(setUpIdx.vForceVal) * (miCmrrSpec + fiCmrrSpec));

                FloatM1D measCurrentVal(iPinsSegChA.GetNumPins(), 0.0);                
                VI.MeasureIAverage(pinMLSegChA, measCurrentVal, setUpIdx.iForceVal);
                if (VI100_DcvUtil::isSim())
                    measCurrentVal = -setUpIdx.iForceVal;

                double chAExpectVal = -setUpIdx.iForceVal;
                double chBExpectVal = setUpIdx.iForceVal;
                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ setUpCnt * 100 + TESTID_MEASURE_CURRENT_CHA,
                    /* utl_IPinML*/ iPinsSegChA,
                    /* FloatS1D  */ measCurrentVal[SITE_1],
                    /* expected  */ chAExpectVal,
                    /* loLim     */ chAMiLoLim,
                    /* hiLim     */ chAMiHiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measCurrentMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR );
                
                // Measure Current on chB    
                measCurrentMsg.str("");
                measCurrentMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A: ChB Current";
                VI.MeasureIAverage(pinMLSegChB, measCurrentVal, setUpIdx.iForceVal);
                if (VI100_DcvUtil::isSim())
                    measCurrentVal = setUpIdx.iForceVal;

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ setUpCnt * 100 + TESTID_MEASURE_CURRENT_CHB,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measCurrentVal[SITE_1],
                    /* expected  */ chBExpectVal,
                    /* loLim     */ chBMiLoLim,
                    /* hiLim     */ chBMiHiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_AMP,
                    /* comment   */ measCurrentMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR );
                    
                // Measure Voltage on chA
                double loLim = setUpIdx.vForceVal - (fabs(setUpIdx.vForceVal) * fvGainSpec + fvOffsetSpec) - (fabs(setUpIdx.vForceVal) * mvGainSpec + mvOffsetSpec);
                double hiLim = setUpIdx.vForceVal + (fabs(setUpIdx.vForceVal) * fvGainSpec + fvOffsetSpec) + (fabs(setUpIdx.vForceVal) * mvGainSpec + mvOffsetSpec);
                
                FloatM1D measVoltageVal(iPinsSegChA.GetNumPins(), 0.0);
                measCurrentMsg.str("");
                measCurrentMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A: ChA Voltage";
                VI.MeasureVAverage(pinMLSegChA, measVoltageVal, setUpIdx.vForceVal);
                if (VI100_DcvUtil::isSim())
                    measVoltageVal = setUpIdx.vForceVal;

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ setUpCnt * 100 + TESTID_MEASURE_VOLTAGE_CHA,
                    /* utl_IPinML*/ iPinsSegChA,
                    /* FloatS1D  */ measVoltageVal[SITE_1],
                    /* expected  */ setUpIdx.vForceVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measCurrentMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR );
                    
                // Measure Voltage on chB
                measCurrentMsg.str("");
                measCurrentMsg << "ChA Force=" << setUpIdx.vForceVal << "V ChB Force=" << setUpIdx.iForceVal << "A: ChB Voltage";
                VI.MeasureVAverage(pinMLSegChB, measVoltageVal, setUpIdx.vForceVal);
                if (VI100_DcvUtil::isSim())
                    measVoltageVal = setUpIdx.vForceVal;

                testPassed &= VI100_DcvUtil::DLog(
                    /* testID    */ setUpCnt * 100 + TESTID_MEASURE_VOLTAGE_CHB,
                    /* utl_IPinML*/ iPinsSegChB,
                    /* FloatS1D  */ measVoltageVal[SITE_1],
                    /* expected  */ setUpIdx.vForceVal,
                    /* loLim     */ loLim,
                    /* hiLim     */ hiLim,
                    /* scaling   */ DCV::DLOG_SCALE_AUTO,
                    /* units     */ DCV::DLOG_UNIT_VOLT,
                    /* comment   */ measCurrentMsg.str().c_str(),
                    /* numDigits */ DCV::DlogDefaultPrecision,
                    /*           */ DCV::STDF_RATIO_LINEAR );

                // Must turn the BW down or else run into intermittent
                // problems where the active settle timesout and there is a
                // small oscillation in the MV for the previously FI channel
                VI.SetBandwidth(pinMLSegChA, 10e3);
                VI.SetBandwidth(pinMLSegChB, 10e3);
                VI.ManageAlarms(pinMLSegPairCh, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask);
                VI.ReadAlarms(pinMLSegPairCh);

                // Must Gate off in ForceV and ForceI so channels do not fight
                // against each other to ramp down
                VI.Gate(pinMLSegChA, VI_GATE_OFF_LOZ);
                VI.Gate(pinMLSegChB, VI_GATE_OFF_HIZ);
                BoolM1D timeOut = VI.Wait(pinMLSegPairCh);
                if (timeOut.AnyEqual(true)) {
                  if (verbose) std::cout << "VI.Wait() Timed Out After Gate Off LoZ/HiZ!!\n";
                  VI.ReadAlarms(pinMLSegPairCh);//clear alarm status 
                }
                
                if (setUpIdx.vForceVal >= 0)
                  VI.SetClampsV(pinMLSegChB, 0.7, 0);
                else
                  VI.SetClampsV(pinMLSegChB, 0, -0.7);

                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(pinMLSegPairCh, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(pinMLSegPairCh, VI100_DcvUtil::r500nA);

                VI100_DcvUtil::ConnectKelvinSwitches(iPinsSegPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(iPinsSegPairCh, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                if (setUpIdx.useCalbus) {
                  VI100_DcvUtil::ConnectVI100CalResistor(iPinsSegPairCh, 1e6, VI100_DcvUtil::DISCONNECT);
                }
                Cosmos::MicroSecDelay::wait(100);
                VI.Gate(pinMLSegChB, VI_GATE_OFF_LOZ);

                VI.ForceV(pinMLSegChA, 0, setUpIdx.vRange);
                VI.ForceI(pinMLSegChB, 0, setUpIdx.iRange);
                VI.SetMeasureIRange(pinMLSegChA, VI100_DcvUtil::r5mA);
                VI.SetClampsI(pinMLSegChA, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);

                if (setUpIdx.autoRails == false)
                    VI.EnableAutomaticRails(pinMLSegChB);
            } // chA, chB swap
        } // SetUp test
        VI.Initialize(viAPins);
    } // PairCh Per Segment
    return DCVAPI::DIAGSTATUS_PASS;
}

void VI100_IVChannelCornerTest::TaskCleanup(const utl_IPinML& iPins) {
  // Reset XADC Mux Override and re-enable Active Settle
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());    
  for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    int muxSel = XADC_CSR_DBG_AMUX_WE;
    reg.write(XADC_CSR, muxSel); 
    Cosmos::MicroSecDelay::wait(1000); // 1ms delay
  }
}
