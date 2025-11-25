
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
// Module: VI100_AbsoluteMaxRatingsHFtoHS.cpp
//
// Purpose:
//
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_AbsoluteMaxRatingsHFtoHS.h"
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
#include "dev/PinGroupFilter.h"
#include <string.h>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace std;

//=============================================================================
// 1.  Run FVMV/DUT I/O checker and verify FVMV to confirm VI100 status with 20 loops.
// 2.  Connect VI100 Channel under test (CH1) HF_CAL, HS_CAL, HF_LF_CAL, BHF_SHF, and LS_GND
// 3.  Connect THCtl BHF_BLF and BLF_GND
// 4.  Channel Drive VI100 channel (Ch2) HS_CAL, HS_LCL and LS_GND
// 5.  Program Channel 1 as FI=0 with 5uA range/8V voltage clamp, 10V measure range. Program Channel 2 as FV mode with 5mA range and 2mA current clamp.
// 6.  Program Channel 2 FV=+10V with Auto power rails.
// 7.  Spot measure voltage across R3_CHx which is voltage between x_HS and x_HF to make sure it is 10V. (HW only)
// 8.  Spot measure voltage at pin 1 of U37_Chx to verify it is ~+4.8Vand pin 3 of U37_Chx to verify it is +5.6V. (HW only)
// 9.  Datalog Channel under test voltage and current at ADC. (expect 5V and 0A)
// 10. Datalog Drive Channel voltage and current at ADC. (expect 10V and 320uA)
// 11. Program channel 2 FV=-10V with Auto power rails. Channel 1 remains at FI=0.
// 12. Spot measure voltage across R3_CHx which is voltage between x_HS and x_HF to make sure it is -10V. (HW only)
// 13. Spot measure voltage at pin 1 of U37_Chx to verify it is ~-4.8Vand pin 3 of U37_Chx to verify it is -5.6V. (HW only)
// 14. Datalog Channel under test voltage and current at ADC. (expect -5V and 0A)
// 15. Datalog Drive Channel voltage and current at ADC. (expect -10V and -320uA)
// 16. Repeat steps 2-15 for setting channel 2 as the channel under test and channel 1 as the drive channel (steps 7, 8, 12, 13 can be skipped)
// 17. Repeat steps 2-16 for remaining channel pairs. (steps 7, 8, 12, 13 can be skipped)
// 18. Run checker and verify to confirm VI100 status.
//=============================================================================

LTXC::DCVAPI::DiagStatus VI100_AbsoluteMaxRatingsHFtoHS::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    bool testPassed  (true);

    int    verbose       (0);
    int    samples       (2048);
    double measTolerance (0.1);
    DiagSupportLib::GetCharParameter("Verbose",  verbose);
    DiagSupportLib::GetCharParameter("Samples",  samples);
    DiagSupportLib::GetCharParameter("MeasTolerance", measTolerance);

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

    struct chSetUpStruct {
        // test-ch mode : FIMV
        double chTestFiVal;
        double chTestFiRng;
        double chTestMvRng;
        double chTestMiRng;
        double chTestClampV;
        // drive-ch mode: FVMI
        double chDrvFvVal;
        double chDrvFvRng;
        double chDrvMiRng;
        double chDrvMvRng;
        double chDrvClampI;
        double thirdMvRng;
        double thirdClampV;
        double chTestMvVal;
        double chTestMiVal;
        double chDrvMvVal;
        double chDrvMiVal;
        double thirdMvVal;
        double thirdManualError;

        chSetUpStruct (
                double chTestFiVal,
                double chTestFiRng,
                double chTestMvRng,
                double chTestMiRng,
                double chTestClampV,
                double chDrvFvVal,
                double chDrvFvRng,
                double chDrvMiRng,
                double chDrvMvRng,
                double chDrvClampI,
                double thirdMvRng,
                double thirdClampV,
                double chTestMvVal,
                double chTestMiVal,
                double chDrvMvVal,
                double chDrvMiVal,
                double thirdMvVal,
                double thirdManualError) :
            chTestFiVal (chTestFiVal ),
            chTestFiRng (chTestFiRng ),
            chTestMvRng (chTestMvRng ),
            chTestMiRng (chTestMiRng ),
            chTestClampV(chTestClampV),
            chDrvFvVal  (chDrvFvVal  ),
            chDrvFvRng  (chDrvFvRng  ),
            chDrvMiRng  (chDrvMiRng  ),
            chDrvMvRng  (chDrvMvRng  ),
            chDrvClampI (chDrvClampI ),
            thirdMvRng  (thirdMvRng  ),
            thirdClampV (thirdClampV ),
            chTestMvVal (chTestMvVal ),
            chTestMiVal (chTestMiVal ),
            chDrvMvVal  (chDrvMvVal  ),
            chDrvMiVal  (chDrvMiVal  ),
            thirdMvVal  (thirdMvVal  ),
            thirdManualError (thirdManualError)  {}
    }; //struct chSetUpStruct

    std::vector <chSetUpStruct> tp = {
        // chTestFiVal chTestFiRng chTestMvRng chTestMiRng chTestClampV chDrvFvVal chDrvFvRng chDrvMiRng chDrvMvRng chDrvClampI thirdMvRng thirdClampV chTestMvVal chTestMiVal chDrvMvVal chDrvMiVal thirdMvVal thirdManualError 
        // ----------- ----------- ----------- ----------- ------------ ---------- ---------- ---------- ---------- ----------- ---------- ----------- ----------- ----------- ---------- ---------- ---------- ---------------- 
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,      -2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,       -2.0,          0.0,      -2.0,     0.0,      -2.0,            0.005 },
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,       2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,        2.0,          0.0,       2.0,     0.0,       2.0,            0.005 },
        {         0.0,      50e-6,       1.25,       5e-3,        1.25,       0.0,       2.5,      5e-3,      1.25,       2e-3,      1.25,       1.25,        0.0,          0.0,       0.0,     0.0,       0.0,            0.002 },
        {         0.0,      50e-6,        5.0,       5e-3,         5.0,      14.5,      25.0,      5e-3,      25.0,       2e-3,      10.0,       10.0,        5.0,          0.0,      14.5,  233e-6,      10.0,              0.1 },
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,      -2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,       -2.0,          0.0,      -2.0,     0.0,      -2.0,            0.005 },
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,       2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,        2.0,          0.0,       2.0,     0.0,       2.0,            0.005 },
        {         0.0,      50e-6,       1.25,       5e-3,        1.25,       0.0,       2.5,      5e-3,      1.25,       2e-3,      1.25,       1.25,        0.0,          0.0,       0.0,     0.0,       0.0,            0.002 },
        {         0.0,      50e-6,        5.0,       5e-3,         5.0,     -14.5,      25.0,      5e-3,      25.0,       2e-3,      10.0,       10.0,       -5.0,          0.0,     -14.5, -233e-6,     -10.0,              0.1 },
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,      -2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,       -2.0,          0.0,      -2.0,     0.0,      -2.0,            0.005 },
        {         0.0,      50e-6,        2.5,       5e-3,         2.5,       2.0,       2.5,      5e-3,       2.5,       2e-3,       2.5,        2.5,        2.0,          0.0,       2.0,     0.0,       2.0,            0.005 },
        {         0.0,      50e-6,       1.25,       5e-3,        1.25,       0.0,       2.5,      5e-3,      1.25,       2e-3,      1.25,       1.25,        0.0,          0.0,       0.0,     0.0,       0.0,            0.002 },        
    };

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Initialize the VI100
    VI.Initialize(viAPins);
    //VI.EnableAutomaticRails(viAPins);
    VI.SetRailsV(viAPins, 23, -23);
    VI.SetBandwidth(viAPins, 5e3);
    VI100_DcvUtil::SafeMode(viAiPins);

    VI.SetMeasureSamples(viAPins, samples);
    // Kelvin relay (HS_LCL and LS_GND): Default are closed

    PinGroupFilter filtGrpBy1(viAiPins, 1);
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage

        // Get the slotID of THCTL
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // Connect THCtl BHF_BLF and BLF_GND (step3)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", true); // K23
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLF_GND", true); // K27

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins of this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            VI100_DcvUtil::ConnectCalBusToBackplane (iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Test pair channel: Driver and Test ch
            UTL::PinML oddPinML;
            UTL::PinML evenPinML;
            utl_IPinML oddIPinML;
            utl_IPinML evenIPinML;
            //VI100_DcvUtil::GetPairPins(iPinsPerSlot, oddPinML, evenPinML, oddIPinML, evenIPinML);
            VI100_DcvUtil::GetOddAPins(iPinsPerSlot, oddPinML, oddIPinML);
            VI100_DcvUtil::GetEvenAPins(iPinsPerSlot, evenPinML, evenIPinML);
            if(verbose == 2) {
                std::cout << "All Odd Pins: " << oddPinML << std::endl;
                std::cout << "All Even Pins: " << evenPinML << std::endl;
            }
            // Repeat steps 2-16 for remaining channel pairs. (steps 7, 8, 12, 13 can be skipped) (step17)
            for (int pin = 0; pin < MAX_CHANNELS_PER_BOARD_32; ++pin) {

                UTL::PinML prePinMLChOdd;
                UTL::PinML prePinMLChEven;
                utl_IPinML preIPinsChOdd;
                utl_IPinML preIPinsChEven;
                
                VI100_DcvUtil::GetOnePinPerSlot(oddIPinML, prePinMLChOdd, preIPinsChOdd, pin);
                if (prePinMLChOdd.GetNumPins() == 0)
                  continue;
                VI100_DcvUtil::GetOnePinPerSlot(evenIPinML, prePinMLChEven, preIPinsChEven, pin+1);
                UTL::PinML thirdPinML;
                utl_IPinML thirdIPinML;
                
                // Cannot tie Ch 15/16/17 together, so use Ch14 instead
                // No Ch33, so use Ch 31/32/30 instead
                IntM chan = prePinMLChOdd[0].GetSlotChannel();                
                if (chan[SITE_1] == 15 || chan[SITE_1] == 31)
                  VI100_DcvUtil::GetOnePinPerSlot(evenIPinML, thirdPinML, thirdIPinML, pin-1);
                else
                  VI100_DcvUtil::GetOnePinPerSlot(oddIPinML, thirdPinML, thirdIPinML, pin+2);

                if  (prePinMLChEven.GetNumPins() == 0 || thirdPinML.GetNumPins() == 0)
                    continue;
                    
                if(verbose == 2) {
                    std::cout << " chan: " << std::dec << chan[SITE_1] << std::endl;
                    std::cout << " Odd Pins: " << prePinMLChOdd << std::endl;
                    std::cout << " Even Pins: " << prePinMLChEven << std::endl;
                    std::cout << " Third Pin: " << thirdPinML << std::endl;
                }
                // Swap DrvCh and TestCh (step16)
                constexpr int chOddTest_chEvenDrv (0);
                constexpr int chOddDrv_chEvenTest (1);
                for (int swapCnt = 0; swapCnt < 2; ++swapCnt) {

                    UTL::PinML pinMLChDrv;
                    UTL::PinML pinMLChTest;
                    UTL::PinML pinMLPairCh;

                    utl_IPinML iPinsChDrv;
                    utl_IPinML iPinsChTest;
                    utl_IPinML iPinsPairCh;

                    if (swapCnt == chOddTest_chEvenDrv) { // ChOdd test, ChEven drive
                        pinMLChDrv  = prePinMLChEven;
                        pinMLChTest = prePinMLChOdd;
                    }
                    else if (swapCnt == chOddDrv_chEvenTest){ // ChOdd drive,ChEven test
                        pinMLChDrv = prePinMLChOdd;
                        pinMLChTest = prePinMLChEven;
                    }

                    if(verbose == 2) {
                        std::cout << "pinMLChDrv: "  << pinMLChDrv  << std::endl;
                        std::cout << "pinMLChTest: " << pinMLChTest << std::endl;
                    }

                    pinMLPairCh += pinMLChDrv;
                    pinMLPairCh += pinMLChTest;

                    iPinsChDrv  = UTL_GetInternalPinML(pinMLChDrv);
                    iPinsChTest = UTL_GetInternalPinML(pinMLChTest);
                    iPinsPairCh = UTL_GetInternalPinML(pinMLPairCh);

                    //check pin
                    for (utl_IPinMLIter ChTestPinItr = iPinsChTest.Begin(), ChDrvPinItr = iPinsChDrv.Begin(); !ChTestPinItr.End(), !ChDrvPinItr.End(); ++ChTestPinItr, ++ChDrvPinItr) {
                        int ChTestSlot = (*ChTestPinItr).GetBoardSlot();
                        int ChTestChan = (*ChTestPinItr).GetBoardChannel() + 1;
                        int ChDrvSlot = (*ChDrvPinItr).GetBoardSlot();
                        int ChDrvChan = (*ChDrvPinItr).GetBoardChannel() + 1;

                        if(ChTestSlot != ChDrvSlot) {
                            std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                            continue;
                        }
                        if(swapCnt == chOddTest_chEvenDrv && ((ChTestChan >= ChDrvChan) || (abs(ChDrvChan - ChTestChan) != 1))) {
                            std::cout << "swapCnt" << swapCnt << std::endl;
                            std::cout << "ChTestChan" << ChTestChan << std::endl;
                            std::cout << "ChDrvChan" << ChDrvChan << std::endl;
                            std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                            continue;
                        }
                        if(swapCnt == chOddDrv_chEvenTest && ((ChTestChan <= ChDrvChan) || (abs(ChDrvChan - ChTestChan) != 1))) {
                            std::cout << "swapCnt" << swapCnt << std::endl;
                            std::cout << "ChTestChan" << ChTestChan << std::endl;
                            std::cout << "ChDrvChan" << ChDrvChan << std::endl;
                            std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
                            continue;
                        }
                    }

                    VI100_DcvUtil::SafeMode(pinMLPairCh);

                    // Connect VI100 Channel under test (CH1) HF_CAL, HS_CAL, HF_LF_CAL, BHF_SHF, and LS_GND (step2)
                    VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsChTest, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChTest, VI100_DcvUtil::HS_CAL  | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsChTest, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);

                    // Channel Drive VI100 channel (Ch2) HS_CAL, HS_LCL and LS_GND (step4)
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChDrv, VI100_DcvUtil::HS_CAL  | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsChDrv, VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsChDrv, VI100_DcvUtil::HS_LCL , VI100_DcvUtil::CONNECT);

                    // Third Channel to measure voltage
                    VI100_DcvUtil::ConnectChannelSwitches(thirdIPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(thirdIPinML, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LS , VI100_DcvUtil::DISCONNECT);

                    FloatS1D beforeOverrange(6); // -2V,2V,0V TPs x2
                    FloatS1D afterOverrange(6); // -2V,2V,0V TPs x2
                    for (unsigned int tpIndex = 0; tpIndex < tp.size(); ++tpIndex) {
                      if(tpIndex == 3 || tpIndex == 7)
                        VI100_DcvUtil::ConnectChannelSwitches(iPinsChTest, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
                      else
                        VI100_DcvUtil::ConnectChannelSwitches(iPinsChTest, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);

                        std::stringstream tpInfo;
                        tpInfo << "chDrive FV " << std::setprecision(4) << Cosmos::VoltageValue(tp[tpIndex].chDrvFvVal);

                        // Program Channel Test: FIMV,clampV,mvRng
                        VI.SetBandwidth(pinMLChTest, 20e3);
                        VI.SetMeasureVRange(pinMLChTest, tp[tpIndex].chTestMvRng);
                        VI.SetClampsV(pinMLChTest, tp[tpIndex].chTestClampV, -tp[tpIndex].chTestClampV);
                        //VI.SetMeasureVRange(pinMLChTest, tp[tpIndex].chTestMvRng);
                        VI.SetMeasureIRange(pinMLChTest, tp[tpIndex].chTestMiRng);
                        VI.ForceI(pinMLChTest, tp[tpIndex].chTestFiVal, tp[tpIndex].chTestFiRng);
                        VI.Gate(pinMLChTest, VI_GATE_ON);
                        // Program Channel Drive:FVMI,ClampI,miRng
                        VI.SetBandwidth(pinMLChDrv, 5e3);
                        VI.SetClampsI(pinMLChDrv, tp[tpIndex].chDrvClampI, -tp[tpIndex].chDrvClampI);
                        VI.SetMeasureIRange(pinMLChDrv, tp[tpIndex].chDrvMiRng);
                        VI.SetMeasureVRange(pinMLChDrv, tp[tpIndex].chDrvMvRng);
                        VI.ForceV(pinMLChDrv, tp[tpIndex].chDrvFvVal, tp[tpIndex].chDrvFvRng);
                        //VI.SetMeasureVRange(pinMLChDrv, tp[tpIndex].chDrvMvRng);
                        VI.Gate(pinMLChDrv, VI_GATE_ON);

                        // Program thid channel in volmeter mode
                        VI.SetBandwidth(thirdPinML, 20e3);
                        VI.SetMeasureVRange(thirdPinML, tp[tpIndex].thirdMvRng);
                        VI.SetClampsV(thirdPinML, tp[tpIndex].thirdClampV, -tp[tpIndex].thirdClampV);
                        //VI.SetMeasureVRange(thirdPinML, tp[tpIndex].chDrvFvVal);
                        VI.ForceI(thirdPinML, 0.0, tp[tpIndex].chTestFiRng);
                        VI.Gate(thirdPinML, VI_GATE_ON);
                        VI.Wait(pinMLPairCh);
                        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay*2); // 3ms delay

                        // Following will fix the failures on the drive
                        // channel after the overrange testpoint. However,
                        // need to root-cause the failure
                        //if ((tpIndex > 3 && tpIndex < 7) || (tpIndex > 10 && tpIndex < 14))
                        //  Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay*20); // 3ms delay

                        // Datalog Channel under test voltage and current at ADC and Drive Channel voltage and current at ADC.
                        double dummyVar(0.0);
                        double fvOffsetSpec = 0.0;
                        double fvGainSpec = 0.0;
                        double mvOffsetSpec = 0.0;
                        double mvGainSpec = 0.0;
                        double fiOffsetSpec(0.0);
                        double fiGainSpec(0.0);
                        double miOffsetSpec(0.0);
                        double miGainSpec(0.0);
                        stringstream limitName;
                        limitName << "FvOffsetSpec_" << tp[tpIndex].chDrvFvRng << "V" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("FvGainSpec_24hr_3458", dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                        
                        limitName.str("");
                        limitName << "MvOffsetSpec_" << tp[tpIndex].chTestMvRng << "V" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("MvGainSpec_24hr_3458", dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                        
                        FloatM1D mvChTest (0,0);
                        double   mvLoLimChTest = tp[tpIndex].chTestMvVal - (fabs(tp[tpIndex].chTestMvVal) * mvGainSpec + mvOffsetSpec) - (fabs(tp[tpIndex].chTestMvVal) * fvGainSpec + fvOffsetSpec);
                        double   mvHiLimChTest = tp[tpIndex].chTestMvVal + (fabs(tp[tpIndex].chTestMvVal) * mvGainSpec + mvOffsetSpec) + (fabs(tp[tpIndex].chTestMvVal) * fvGainSpec + fvOffsetSpec);
                        if (fabs(tp[tpIndex].chTestMvVal) == 0.0) {
                          mvLoLimChTest *= 1000;
                          mvHiLimChTest *= 1000;
                        }
                        else if (fabs(tp[tpIndex].chTestMvVal) == 5.0) {
                          mvLoLimChTest = tp[tpIndex].chTestMvVal - 0.2;
                          mvHiLimChTest = tp[tpIndex].chTestMvVal + 0.2;
                        }
                        
                        DiagSupportLib::GetTaskLimits("FIGainSpec_24hr_3458", dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp[tpIndex].chTestFiRng) << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("MIGainSpec_24hr_3458", dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(tp[tpIndex].chTestMiRng) << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
                        FloatM1D miChTest (0,0); // Note: chTestMiVal==0, set limit as Rng * measTolerance
                        double   miLoLimChTest = tp[tpIndex].chTestMiVal - (fabs(tp[tpIndex].chTestMiVal) * miGainSpec + miOffsetSpec) - (fabs(tp[tpIndex].chTestMiVal) * fiGainSpec + fiOffsetSpec);
                        double   miHiLimChTest = tp[tpIndex].chTestMiVal + (fabs(tp[tpIndex].chTestMiVal) * miGainSpec + miOffsetSpec) + (fabs(tp[tpIndex].chTestMiVal) * fiGainSpec + fiOffsetSpec);
                        
                        limitName.str("");
                        limitName << "MvOffsetSpec_" << tp[tpIndex].chDrvMvRng << "V" << limName;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
                        DiagSupportLib::GetTaskLimits("MvGainSpec_24hr_3458", dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
                        FloatM1D mvChDrv (0,0);
                        double   mvLoLimChDrv = tp[tpIndex].chDrvMvVal - (fabs(tp[tpIndex].chDrvMvVal) * mvGainSpec + mvOffsetSpec) - (fabs(tp[tpIndex].chDrvMvVal) * fvGainSpec + fvOffsetSpec);
                        double   mvHiLimChDrv = tp[tpIndex].chDrvMvVal + (fabs(tp[tpIndex].chDrvMvVal) * mvGainSpec + mvOffsetSpec) + (fabs(tp[tpIndex].chDrvMvVal) * fvGainSpec + fvOffsetSpec);
                        if (fabs(tp[tpIndex].chDrvMvVal) == 0.0) {
                          mvLoLimChDrv *= 1000;
                          mvHiLimChDrv *= 1000;
                        }

                        FloatM1D miChDrv (0,0);
                        double   miLoLimChDrv = tp[tpIndex].chDrvMiVal - (fabs(tp[tpIndex].chDrvMiVal) * miGainSpec + miOffsetSpec) - (fabs(tp[tpIndex].chDrvMiVal) * fiGainSpec + fiOffsetSpec);
                        double   miHiLimChDrv = tp[tpIndex].chDrvMiVal + (fabs(tp[tpIndex].chDrvMiVal) * miGainSpec + miOffsetSpec) + (fabs(tp[tpIndex].chDrvMiVal) * fiGainSpec + fiOffsetSpec);
                        if(tp[tpIndex].chDrvMiVal != 0.0) {
                          miLoLimChDrv = tp[tpIndex].chDrvMiVal - fabs(tp[tpIndex].chDrvMiVal) * 0.05;
                          miHiLimChDrv = tp[tpIndex].chDrvMiVal + fabs(tp[tpIndex].chDrvMiVal) * 0.05;
                        }

                        FloatM1D mvCh3 (0,0);
                        double   mvLoLimCh3 = tp[tpIndex].thirdMvVal - tp[tpIndex].thirdManualError;
                        double   mvHiLimCh3 = tp[tpIndex].thirdMvVal + tp[tpIndex].thirdManualError;
                        if (tp[tpIndex].thirdMvVal == 0.0) {
                          mvLoLimCh3 = -1000 * tp[tpIndex].thirdManualError;
                          mvHiLimCh3 = 1000 * tp[tpIndex].thirdManualError;
                        }

                        VI.MeasureVAverage(pinMLChTest, mvChTest, tp[tpIndex].chTestMvVal);
                        VI.MeasureIAverage(pinMLChTest, miChTest, tp[tpIndex].chTestMiVal);
                        VI.MeasureVAverage(pinMLChDrv,  mvChDrv,  tp[tpIndex].chDrvMvVal);
                        VI.MeasureIAverage(pinMLChDrv,  miChDrv,  tp[tpIndex].chDrvMiVal);
                        VI.MeasureVAverage(thirdPinML,  mvCh3,  tp[tpIndex].thirdMvVal);

                        // Store the same measurement before and after the
                        // overrange condition (tpIndex == 3)
                        if (tpIndex < 3)
                          beforeOverrange[tpIndex] = mvChTest[SITE_1][0];
                        else if (tpIndex > 3 && tpIndex < 7) {
                          afterOverrange[tpIndex-4] = mvChTest[SITE_1][0];
                          beforeOverrange[tpIndex-4] = mvChTest[SITE_1][0];
                        }
                        else if (tpIndex > 7 && tpIndex < 10)
                          afterOverrange[tpIndex-8] = mvChTest[SITE_1][0];

                        std::stringstream DlogMsg;
                        DlogMsg << "ChTest ADC MV " << tpInfo.str();
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ tpIndex*1000 + 10,
                            /* utl_IPinML*/ iPinsChTest,
                            /* FloatS1D  */ mvChTest[SITE_1],
                            /* expected  */ tp[tpIndex].chTestMvVal,
                            /* loLim     */ mvLoLimChTest,
                            /* hiLim     */ mvHiLimChTest,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ DlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);

                        DlogMsg.str ("");
                        DlogMsg << "ChTest ADC MI " << tpInfo.str();
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ tpIndex*1000 + 20,
                            /* utl_IPinML*/ iPinsChTest,
                            /* FloatS1D  */ miChTest[SITE_1],
                            /* expected  */ tp[tpIndex].chTestMiVal,
                            /* loLim     */ miLoLimChTest,
                            /* hiLim     */ miHiLimChTest,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_AMP,
                            /* comment   */ DlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);

                        DlogMsg.str ("");
                        DlogMsg << "ChDrive ADC MV " << tpInfo.str();
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ tpIndex*1000 + 30,
                            /* utl_IPinML*/ iPinsChDrv,
                            /* FloatS1D  */ mvChDrv[SITE_1],
                            /* expected  */ tp[tpIndex].chDrvMvVal,
                            /* loLim     */ mvLoLimChDrv,
                            /* hiLim     */ mvHiLimChDrv,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ DlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);

                        DlogMsg.str ("");
                        DlogMsg << "ChDrive ADC MI " << tpInfo.str();
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ tpIndex*1000 + 40,
                            /* utl_IPinML*/ iPinsChDrv,
                            /* FloatS1D  */ miChDrv[SITE_1],
                            /* expected  */ tp[tpIndex].chDrvMiVal,
                            /* loLim     */ miLoLimChDrv,
                            /* hiLim     */ miHiLimChDrv,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_AMP,
                            /* comment   */ DlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);
                        
                        DlogMsg.str ("");
                        DlogMsg << "ChMeasure ADC MV " << tpInfo.str();
                        testPassed &= VI100_DcvUtil::DLog(
                            /* testID    */ tpIndex*1000 + 50,
                            /* utl_IPinML*/ thirdIPinML,
                            /* FloatS1D  */ mvCh3[SITE_1],
                            /* expected  */ tp[tpIndex].thirdMvVal,
                            /* loLim     */ mvLoLimCh3,
                            /* hiLim     */ mvHiLimCh3,
                            /* scaling   */ DCV::DLOG_SCALE_AUTO,
                            /* units     */ DCV::DLOG_UNIT_VOLT,
                            /* comment   */ DlogMsg.str().c_str(),
                            /* numDigits */ DCV::DlogDefaultPrecision,
                            /*           */ DCV::STDF_RATIO_LINEAR);


                        // Stop channel output
                        VI.SetClampsV(thirdPinML, 1.25, -1.25);
                        VI.SetClampsV(pinMLChTest, 1.25, -1.25);
                        VI.ForceI(pinMLChTest, 0.0);
                        VI.Gate(pinMLChTest, VI_GATE_OFF_HIZ);
                        VI.ForceV(pinMLChDrv, 0.0);
                        VI.Gate(pinMLChDrv, VI_GATE_OFF_LOZ);
                        VI.Gate(thirdPinML, VI_GATE_OFF_HIZ);

                    } // for (tpIndex ..)
                    FloatS1D diffTP_0(1); // -2V
                    FloatS1D diffTP_1(1); //  2V
                    FloatS1D diffTP_2(1); //  0V

                    diffTP_0 = beforeOverrange[0] - afterOverrange[0];
                    diffTP_1 = beforeOverrange[1] - afterOverrange[1];
                    diffTP_2 = beforeOverrange[2] - afterOverrange[2];
                     
                    std::stringstream DlogMsg;
                    DlogMsg << "Pos ChTest ADC MV Difference FV -2V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 999,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_0,
                        /* expected  */ 0.0,
                        /* loLim     */ -1.0,
                        /* hiLim     */  1.0,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    DlogMsg.str ("");
                    DlogMsg << "Pos ChTest ADC MV Difference FV  2V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 998,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_1,
                        /* expected  */ 0.0,
                        /* loLim     */ -1.0,
                        /* hiLim     */  1.0,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    DlogMsg.str ("");
                    DlogMsg << "Pos ChTest ADC MV Difference FV 0V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 997,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_2,
                        /* expected  */ 0.0,
                        /* loLim     */ -0.5,
                        /* hiLim     */  0.5,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);

                    // Negative overranged tests
                    diffTP_0 = beforeOverrange[3] - afterOverrange[3];
                    diffTP_1 = beforeOverrange[4] - afterOverrange[4];
                    diffTP_2 = beforeOverrange[5] - afterOverrange[5];
                     
                    DlogMsg.str ("");
                    DlogMsg << "Neg ChTest ADC MV Difference FV -2V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 889,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_0,
                        /* expected  */ 0.0,
                        /* loLim     */ -1.0,
                        /* hiLim     */  1.0,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    DlogMsg.str ("");
                    DlogMsg << "Neg ChTest ADC MV Difference FV  2V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 888,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_1,
                        /* expected  */ 0.0,
                        /* loLim     */ -1.0,
                        /* hiLim     */  1.0,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);
                    
                    DlogMsg.str ("");
                    DlogMsg << "Neg ChTest ADC MV Difference FV 0V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ 887,
                        /* utl_IPinML*/ iPinsChTest,
                        /* FloatS1D  */ diffTP_2,
                        /* expected  */ 0.0,
                        /* loLim     */ -0.5,
                        /* hiLim     */  0.5,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ DlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR);


                    // Open closed relay
                    VI100_DcvUtil::ConnectSegmentCalSwitches(iPinsChTest, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);

                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChTest, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinsChDrv, VI100_DcvUtil::HS_CAL  | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(thirdIPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);

                    VI100_DcvUtil::ConnectKelvinSwitches(iPinsPairCh, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(thirdIPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

                } // for (rptCnt..)
                std::cout << std::endl;
            } //for (int pin = 0; pin < MAX_CHANNELS_PER_SEGMENT ..)

            // Open relay of CalBusToBackplane
            VI100_DcvUtil::ConnectCalBusToBackplane (iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);

        } // for (SlotIPinMLMap::iterator slotItr ..

        // Open THCtl closed relay
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", false); // K23
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLF_GND", false); // K27

    } // for (CageIPinMLMap::iterator cageItr ..

    // Rest
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_AbsoluteMaxRatingsHFtoHS::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
