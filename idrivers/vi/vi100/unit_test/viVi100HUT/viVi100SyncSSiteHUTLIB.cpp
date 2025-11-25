/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100SyncSSiteHUTLIB.cpp
// The HUT is supposed to pass without calibration. All HUT Tests are intentionally bypassing cal.
// All cases in the HUT do not need to enable HV_AUTHZD.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// The PinTestFixture and PinTestFixture reference vector are used to keep the pin groups and their property defaults and constraints.
// Each PinTestFixture is for a specific pin group that has the same pin-type and ganging configuration.
// In this HUT, the channels were arranged that ch1 to ch4 are gangable pins without any constraints, and ch5 to ch8 are ganged by 4 statically.
// And, in general, ch3 and ch4 will be ganged dynamically in the test block, so that they should be treated as another group from ch1 and ch2.
// In this general case, the elements of the original PinTestFixture reference vector are as follows,
//     PinTestFixture reference vector[0] = ch1 + ch2
//     PinTestFixture reference vector[1] = ch5 (and ch6 to ch8 are slaves)
// After adding the dynamic ganging channels in the test block, there will be one more element,
//     PinTestFixture reference vector[2] = ch3 (and ch4 is slave)
// So that, the test running in the for loop over this vector will test each of the pin groups.
// But only one type of pin is tested at the same time for this general case.
//-----------------------------------------------------------------------------

#include "../viVi100UT.h" // code shared by EUT and HUT
#include "cosmlib/time/LoopTimer.h"  // for LoopTimer
#include "testerbus/manager/TesterItf.h"  // for SimTraceLogging
#include "cosmlib/autolog/AutoLog.h"
#include <sys/utsname.h>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_SUP_LIB;
using namespace VI100_VI_UT;

#define MIN_AVERAGE_SAMPLE_COUNT_CONVENTION 1 // FIXME: Had to set num averages > 100 to work around HW PA164 oscillation caused failing measurement values. Will disable this work-around when HW is fixed. See Issues & Bugs item #157.
#define XADC_AMUX_GND // FIXME: Workaround to ground Analog MUX, or some measurement would be far as expected.

namespace
{
#if GANGING_SUPPORT
    const bool    TEST_GANGING(true);
    constexpr int DYNAMIC_GANG_FACTOR(2);
    constexpr int STATIC_GANG_FACTOR (4);
#else
    const bool    TEST_GANGING(false);
    int constexpr DYNAMIC_GANG_FACTOR(1);
    int constexpr STATIC_GANG_FACTOR (1);
#endif

    // Constants
    double constexpr PRECISION(0.0);
    constexpr unsigned PHX_VI100_16_PN(1855);
    constexpr unsigned PHX_VI100_32_PN(1854);
    const std::string  TEST_BOARD_VI100_16("VI100_BOARD_16_CH");
    const std::string  TEST_BOARD_VI100_32("VI100_BOARD_32_CH");
    const std::string  TEST_BOARD_VI100_16_and_32("VI100_BOARD_16_CH+VI100_BOARD_32_CH");
    const std::string  TEST_BOARDS(stringVar("TestBoards", ""));
    constexpr double   STEP_TRIG_INTERVAL(300.0e-6);

    // Pins
    struct PinGroupNames
    {
        // All pins
        std::string pgAll  , pgAllA  , pgAllB  ;
        std::string pgBank1, pgBank1A, pgBank1B;
        std::string pgBank2, pgBank2A, pgBank2B;
        std::string pgBank3, pgBank3A, pgBank3B;
        std::string pgBank4, pgBank4A, pgBank4B;
        std::string pgBank5, pgBank5A, pgBank5B;
        std::string pgBank6, pgBank6A, pgBank6B;
        std::string pgBank7, pgBank7A, pgBank7B;
        std::string pgBank8, pgBank8A, pgBank8B;
        // Initial dyanmic ganging state
        std::string pgNonGanged      , pgNonGangedA      , pgNonGangedB      ;
        std::string pgGangable2Master, pgGangable2MasterA, pgGangable2MasterB;
        std::string pgGangable2Slave , pgGangable2SlaveA , pgGangable2SlaveB ;
        // For general tests by iterating the general PinTestFixture vector
        std::string pgNonGangedForGeneralTest      , pgNonGangedForGeneralTestA      , pgNonGangedForGeneralTestB;
        std::string pgGangable2MasterForGeneralTest, pgGangable2MasterForGeneralTestA, pgGangable2MasterForGeneralTestB;
        std::string pgGangable2SlaveForGeneralTest , pgGangable2SlaveForGeneralTestA , pgGangable2SlaveForGeneralTestB;
        std::string pgAllMasterPinsForGeneralTest  , pgAllMasterPinsForGeneralTestA  , pgAllMasterPinsForGeneralTestB;
        std::string pgGangBy2, pgGangBy2A, pgGangBy2B;
        std::string pgGangBy3, pgGangBy3A, pgGangBy3B;
        std::string pgGangBy4, pgGangBy4A, pgGangBy4B;
    };
    const PinGroupNames GetPinGroupNames()
    {
        if (TEST_GANGING) {
            return {
                "All_AB"  , "All_A"  , "All_B"  ,
                "Bank1_AB", "Bank1_A", "Bank1_B",
                "Bank2_AB", "Bank2_A", "Bank2_B",
                "Bank3_AB", "Bank3_A", "Bank3_B",
                "Bank4_AB", "Bank4_A", "Bank4_B",
                "Bank5_AB", "Bank5_A", "Bank5_B",
                "Bank6_AB", "Bank6_A", "Bank6_B",
                "Bank7_AB", "Bank7_A", "Bank7_B",
                "Bank8_AB", "Bank8_A", "Bank8_B",
                "NonGang_AB"        , "NonGang_A"        , "NonGang_B"        ,
                "Gangable2Master_AB", "Gangable2Master_A", "Gangable2Master_B",
                "Gangable2Slave_AB" , "Gangable2Slave_A" , "Gangable2Slave_B" ,
                "NonGangForGeneralTest_AB"        , "NonGangForGeneralTest_A"        , "NonGangForGeneralTest_B"        ,
                "Gangable2MasterForGeneralTest_AB", "Gangable2MasterForGeneralTest_A", "Gangable2MasterForGeneralTest_B",
                "Gangable2SlaveForGeneralTest_AB" , "Gangable2SlaveForGeneralTest_A" , "Gangable2SlaveForGeneralTest_B" ,
                "AllMasterPinsForGeneralTest_AB"  , "AllMasterPinsForGeneralTest_A"  , "AllMasterPinsForGeneralTest_B"  ,
                "GangBy2_AB", "GangBy2_A", "GangBy2_B",
                "GangBy3_AB", "GangBy3_A", "GangBy3_B",
                "GangBy4_AB", "GangBy4_A", "GangBy4_B",
            };
        }
        // No ganging
        else {
            if (TEST_BOARD_VI100_16 == TEST_BOARDS) {
                return {
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin1_B+pin2_B+pin3_B+pin4_B", "pin1_A+pin2_A+pin3_A+pin4_A", "pin1_B+pin2_B+pin3_B+pin4_B",
                    "pin5_A+pin6_A+pin7_A+pin8_A+pin5_B+pin6_B+pin7_B+pin8_B", "pin5_A+pin6_A+pin7_A+pin8_A", "pin5_B+pin6_B+pin7_B+pin8_B",
                    "pin9_A+pin10_A+pin11_A+pin12_A+pin9_B+pin10_B+pin11_B+pin12_B", "pin9_A+pin10_A+pin11_A+pin12_A", "pin9_B+pin10_B+pin11_B+pin12_B",
                    "pin13_A+pin14_A+pin15_A+pin16_A+pin13_B+pin14_B+pin15_B+pin16_B", "pin13_A+pin14_A+pin15_A+pin16_A", "pin13_B+pin14_B+pin15_B+pin16_B",
                    "Bank5_AB", "Bank5_A", "Bank5_B",
                    "Bank6_AB", "Bank6_A", "Bank6_B",
                    "Bank7_AB", "Bank7_A", "Bank7_B",
                    "Bank8_AB", "Bank8_A", "Bank8_B",
                    "NonGang_AB"        , "NonGang_A"        , "NonGang_B"        ,
                    "Gangable2Master_AB", "Gangable2Master_A", "Gangable2Master_B",
                    "Gangable2Slave_AB" , "Gangable2Slave_A" , "Gangable2Slave_B" ,
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B",
                    "pin7_A+pin7_B", "pin7_A", "pin7_B",
                    "pin8_A+pin8_B", "pin8_A", "pin8_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B", // "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B",
                    "", "", "",
                    "", "", "",
                    "", "", "",
                };
            }
            else if (TEST_BOARD_VI100_32 == TEST_BOARDS) {
                return {
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin1_B+pin2_B+pin3_B+pin4_B", "pin1_A+pin2_A+pin3_A+pin4_A", "pin1_B+pin2_B+pin3_B+pin4_B",
                    "pin5_A+pin6_A+pin7_A+pin8_A+pin5_B+pin6_B+pin7_B+pin8_B", "pin5_A+pin6_A+pin7_A+pin8_A", "pin5_B+pin6_B+pin7_B+pin8_B",
                    "pin9_A+pin10_A+pin11_A+pin12_A+pin9_B+pin10_B+pin11_B+pin12_B", "pin9_A+pin10_A+pin11_A+pin12_A", "pin9_B+pin10_B+pin11_B+pin12_B",
                    "pin13_A+pin14_A+pin15_A+pin16_A+pin13_B+pin14_B+pin15_B+pin16_B", "pin13_A+pin14_A+pin15_A+pin16_A", "pin13_B+pin14_B+pin15_B+pin16_B",
                    "pin17_A+pin18_A+pin19_A+pin20_A+pin17_B+pin18_B+pin19_B+pin20_B", "pin17_A+pin18_A+pin19_A+pin20_A", "pin17_B+pin18_B+pin19_B+pin20_B",
                    "pin21_A+pin22_A+pin23_A+pin24_A+pin21_B+pin22_B+pin23_B+pin24_B", "pin21_A+pin22_A+pin23_A+pin24_A", "pin21_B+pin22_B+pin23_B+pin24_B",
                    "pin25_A+pin26_A+pin27_A+pin28_A+pin25_B+pin26_B+pin27_B+pin28_B", "pin25_A+pin26_A+pin27_A+pin28_A", "pin25_B+pin26_B+pin27_B+pin28_B",
                    "pin29_A+pin30_A+pin31_A+pin32_A+pin29_B+pin30_B+pin31_B+pin32_B", "pin29_A+pin30_A+pin31_A+pin32_A", "pin29_B+pin30_B+pin31_B+pin32_B",
                    "NonGang_AB"        , "NonGang_A"        , "NonGang_B"        ,
                    "Gangable2Master_AB", "Gangable2Master_A", "Gangable2Master_B",
                    "Gangable2Slave_AB" , "Gangable2Slave_A" , "Gangable2Slave_B" ,
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B",
                    "pin19_A+pin19_B", "pin19_A", "pin19_B",
                    "pin20_A+pin20_B", "pin20_A", "pin20_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B", // "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B",
                    "", "", "",
                    "", "", "",
                    "", "", "",
                };
            }
            else if (TEST_BOARD_VI100_16_and_32 == TEST_BOARDS) {
                return {
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A+pin39_A+pin40_A+pin41_A+pin42_A+pin43_A+pin44_A+pin45_A+pin46_A+pin47_A+pin48_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B+pin39_B+pin40_B+pin41_B+pin42_B+pin43_B+pin44_B+pin45_B+pin46_B+pin47_B+pin48_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A+pin39_A+pin40_A+pin41_A+pin42_A+pin43_A+pin44_A+pin45_A+pin46_A+pin47_A+pin48_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B+pin39_B+pin40_B+pin41_B+pin42_B+pin43_B+pin44_B+pin45_B+pin46_B+pin47_B+pin48_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin33_A+pin34_A+pin35_A+pin36_A+pin1_B+pin2_B+pin3_B+pin4_B+pin33_B+pin34_B+pin35_B+pin36_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin33_A+pin34_A+pin35_A+pin36_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin33_B+pin34_B+pin35_B+pin36_B",
                    "pin5_A+pin6_A+pin7_A+pin8_A+pin37_A+pin38_A+pin39_A+pin40_A+pin5_B+pin6_B+pin7_B+pin8_B+pin37_B+pin38_B+pin39_B+pin40_B", "pin5_A+pin6_A+pin7_A+pin8_A+pin37_A+pin38_A+pin39_A+pin40_A", "pin5_B+pin6_B+pin7_B+pin8_B+pin37_B+pin38_B+pin39_B+pin40_B",
                    "pin9_A+pin10_A+pin11_A+pin12_A+pin41_A+pin42_A+pin43_A+pin44_A+pin9_B+pin10_B+pin11_B+pin12_B+pin41_B+pin42_B+pin43_B+pin44_B", "pin9_A+pin10_A+pin11_A+pin12_A+pin41_A+pin42_A+pin43_A+pin44_A", "pin9_B+pin10_B+pin11_B+pin12_B+pin41_B+pin42_B+pin43_B+pin44_B",
                    "pin13_A+pin14_A+pin15_A+pin16_A+pin45_A+pin46_A+pin47_A+pin48_A+pin13_B+pin14_B+pin15_B+pin16_B+pin45_B+pin46_B+pin47_B+pin48_B", "pin13_A+pin14_A+pin15_A+pin16_A+pin45_A+pin46_A+pin47_A+pin48_A", "pin13_B+pin14_B+pin15_B+pin16_B+pin45_B+pin46_B+pin47_B+pin48_B",
                    "pin17_A+pin18_A+pin19_A+pin20_A+pin17_B+pin18_B+pin19_B+pin20_B", "pin17_A+pin18_A+pin19_A+pin20_A", "pin17_B+pin18_B+pin19_B+pin20_B",
                    "pin21_A+pin22_A+pin23_A+pin24_A+pin21_B+pin22_B+pin23_B+pin24_B", "pin21_A+pin22_A+pin23_A+pin24_A", "pin21_B+pin22_B+pin23_B+pin24_B",
                    "pin25_A+pin26_A+pin27_A+pin28_A+pin25_B+pin26_B+pin27_B+pin28_B", "pin25_A+pin26_A+pin27_A+pin28_A", "pin25_B+pin26_B+pin27_B+pin28_B",
                    "pin29_A+pin30_A+pin31_A+pin32_A+pin29_B+pin30_B+pin31_B+pin32_B", "pin29_A+pin30_A+pin31_A+pin32_A", "pin29_B+pin30_B+pin31_B+pin32_B",
                    "NonGang_AB"        , "NonGang_A"        , "NonGang_B"        ,
                    "Gangable2Master_AB", "Gangable2Master_A", "Gangable2Master_B",
                    "Gangable2Slave_AB" , "Gangable2Slave_A" , "Gangable2Slave_B" ,
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B",
                    "pin19_A+pin39_A+pin19_B+pin39_B", "pin19_A+pin39_A", "pin19_B+pin39_B",
                    "pin20_A+pin40_A+pin20_B+pin40_B", "pin20_A+pin40_A", "pin20_B+pin40_B",
                    "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A+pin39_A+pin40_A+pin41_A+pin42_A+pin43_A+pin44_A+pin45_A+pin46_A+pin47_A+pin48_A+pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B+pin39_B+pin40_B+pin41_B+pin42_B+pin43_B+pin44_B+pin45_B+pin46_B+pin47_B+pin48_B", "pin1_A+pin2_A+pin3_A+pin4_A+pin5_A+pin6_A+pin7_A+pin8_A+pin9_A+pin10_A+pin11_A+pin12_A+pin13_A+pin14_A+pin15_A+pin16_A+pin17_A+pin18_A+pin19_A+pin20_A+pin21_A+pin22_A+pin23_A+pin24_A+pin25_A+pin26_A+pin27_A+pin28_A+pin29_A+pin30_A+pin31_A+pin32_A+pin33_A+pin34_A+pin35_A+pin36_A+pin37_A+pin38_A+pin39_A+pin40_A+pin41_A+pin42_A+pin43_A+pin44_A+pin45_A+pin46_A+pin47_A+pin48_A", "pin1_B+pin2_B+pin3_B+pin4_B+pin5_B+pin6_B+pin7_B+pin8_B+pin9_B+pin10_B+pin11_B+pin12_B+pin13_B+pin14_B+pin15_B+pin16_B+pin17_B+pin18_B+pin19_B+pin20_B+pin21_B+pin22_B+pin23_B+pin24_B+pin25_B+pin26_B+pin27_B+pin28_B+pin29_B+pin30_B+pin31_B+pin32_B+pin33_B+pin34_B+pin35_B+pin36_B+pin37_B+pin38_B+pin39_B+pin40_B+pin41_B+pin42_B+pin43_B+pin44_B+pin45_B+pin46_B+pin47_B+pin48_B",
                    "", "", "",
                    "", "", "",
                    "", "", "",
                };
            }
        }
        return PinGroupNames();
    }
    const PinGroupNames pgNames(GetPinGroupNames());

    // All pins
    PinGroupContainer pgAll  (pgNames.pgAll  , pgNames.pgAllA  , pgNames.pgAllB  );
    PinGroupContainer pgBank1(pgNames.pgBank1, pgNames.pgBank1A, pgNames.pgBank1B);
    PinGroupContainer pgBank2(pgNames.pgBank2, pgNames.pgBank2A, pgNames.pgBank2B);
    PinGroupContainer pgBank3(pgNames.pgBank3, pgNames.pgBank3A, pgNames.pgBank3B);
    PinGroupContainer pgBank4(pgNames.pgBank4, pgNames.pgBank4A, pgNames.pgBank4B);
    PinGroupContainer pgBank5(pgNames.pgBank5, pgNames.pgBank5A, pgNames.pgBank5B);
    PinGroupContainer pgBank6(pgNames.pgBank6, pgNames.pgBank6A, pgNames.pgBank6B);
    PinGroupContainer pgBank7(pgNames.pgBank7, pgNames.pgBank7A, pgNames.pgBank7B);
    PinGroupContainer pgBank8(pgNames.pgBank8, pgNames.pgBank8A, pgNames.pgBank8B);
    // Ganging state
    PinGroupContainer pgNonGanged      (pgNames.pgNonGanged      , pgNames.pgNonGangedA      , pgNames.pgNonGangedB      );
    PinGroupContainer pgGangable2Master(pgNames.pgGangable2Master, pgNames.pgGangable2MasterA, pgNames.pgGangable2MasterB);
    PinGroupContainer pgGangable2Slave (pgNames.pgGangable2Slave , pgNames.pgGangable2SlaveA , pgNames.pgGangable2SlaveB );
    // For PinTestFixtures
    PinGroupContainer pgNonGangedForGeneralTest      (pgNames.pgNonGangedForGeneralTest      , pgNames.pgNonGangedForGeneralTestA      , pgNames.pgNonGangedForGeneralTestB      );
    PinGroupContainer pgGangable2MasterForGeneralTest(pgNames.pgGangable2MasterForGeneralTest, pgNames.pgGangable2MasterForGeneralTestA, pgNames.pgGangable2MasterForGeneralTestB);
    PinGroupContainer pgGangable2SlaveForGeneralTest (pgNames.pgGangable2SlaveForGeneralTest , pgNames.pgGangable2SlaveForGeneralTestA , pgNames.pgGangable2SlaveForGeneralTestB );
    PinGroupContainer pgAllMasterPinsForGeneralTest  (pgNames.pgAllMasterPinsForGeneralTest  , pgNames.pgAllMasterPinsForGeneralTestA  , pgNames.pgAllMasterPinsForGeneralTestB  );
    PinGroupContainer pgGangBy2(pgNames.pgGangBy2, pgNames.pgGangBy2A, pgNames.pgGangBy2B);
    PinGroupContainer pgGangBy3(pgNames.pgGangBy3, pgNames.pgGangBy3A, pgNames.pgGangBy3B);
    PinGroupContainer pgGangBy4(pgNames.pgGangBy4, pgNames.pgGangBy4A, pgNames.pgGangBy4B);

    //----------------------------------------------------------------------------
    class PinTestFixtureConstructionHelper
    {
    public:
        PinTestFixtureConstructionHelper(bool testGanging, const std::string& testBoards)
        {
            if (testGanging) {
                ConstructForGanging();
            }
            else {
                if (TEST_BOARD_VI100_16 == testBoards) {
                    ConstructForNoGangingVI100_16();
                }
                else if (TEST_BOARD_VI100_32 == testBoards) {
                    ConstructForNoGangingVI100_32();
                }
                else if (TEST_BOARD_VI100_16_and_32 == testBoards) {
                    ConstructForNoGangingVI100_mix16And32();
                }
            }
        }
        const std::vector<PinTestFixture>& GetAllPinTestFixtureVector() const { return allPinTestFixtureVector; }
    private:
        std::vector<PinTestFixture> allPinTestFixtureVector;

        // FIXME: revisit the constraints of pin types once we get the formula
        void ConstructForGanging()
        {
            // allPinTestFixtureVector.emplace_back(
            //     pgNonGangedForGeneralTest, ...
            // );

            // dynamic ganging of pgGangable2MasterForGeneralTest

            // allPinTestFixtureVector.emplace_back(
            //     pgGangBy2, ...
            // );
            // allPinTestFixtureVector.emplace_back(
            //     pgGangBy3, ...
            // );
            // allPinTestFixtureVector.emplace_back(
            //     pgGangBy4, ...
            // );
        }

        void ConstructForNoGangingVI100_16()
        {
            // allPinTestFixtureVector.emplace_back(
            //     //pinGroup,                 gangFactor expectedNumPins,
            //     pgNonGangedForGeneralTest,   1,         6, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            // allPinTestFixtureVector.emplace_back(
            //     //pingroup    gangFacotr expectedNumPins
            //     pgBank3,      1,         4, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            // allPinTestFixtureVector.emplace_back(
            //     //pingroup    gangFacotr expectedNumPins
            //     pgBank4,      1,         4, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            allPinTestFixtureVector.emplace_back(
                //pinGroup,                 gangFactor expectedNumPins,
                pgAllMasterPinsForGeneralTest,   1,         16, (DefaultVector){
                //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
                100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
                //ForceIRange,                           MeasureIRange,                         CompensationVCload
                Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
                //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
                VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
                //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
                VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
                //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
                Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
                //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
                VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
                //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
                VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
                //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
                VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
                //CompensationVCloadMax,                 CompensationVCloadMin,
                Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
                //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
                VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
                }
            );
        }

        void ConstructForNoGangingVI100_32()
        {
            // allPinTestFixtureVector.emplace_back(
            //     //pinGroup,                 gangFactor expectedNumPins,
            //     pgNonGangedForGeneralTest,   1,         18, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            // allPinTestFixtureVector.emplace_back(
            //     //pingroup    gangFacotr expectedNumPins
            //     pgBank6,      1,         4, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            // allPinTestFixtureVector.emplace_back(
            //     //pingroup    gangFacotr expectedNumPins
            //     pgBank7,      1,         4, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            // allPinTestFixtureVector.emplace_back(
            //     //pingroup    gangFacotr expectedNumPins
            //     pgBank8,      1,         4, (DefaultVector){
            //     //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
            //     100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
            //     //ForceIRange,                           MeasureIRange,                         CompensationVCload
            //     Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
            //     //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
            //     VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
            //     //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
            //     VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
            //     //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
            //     Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
            //     //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
            //     VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
            //     //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
            //     VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
            //     //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
            //     VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
            //     //CompensationVCloadMax,                 CompensationVCloadMin,
            //     Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
            //     //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
            //     VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
            //     }
            // );
            allPinTestFixtureVector.emplace_back(
                //pinGroup,                 gangFactor expectedNumPins,
                pgAllMasterPinsForGeneralTest,   1,         32, (DefaultVector){
                //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
                100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
                //ForceIRange,                           MeasureIRange,                         CompensationVCload
                Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
                //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
                VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
                //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
                VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
                //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
                Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
                //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
                VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
                //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
                VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
                //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
                VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
                //CompensationVCloadMax,                 CompensationVCloadMin,
                Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
                //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
                VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
                }
            );
        }

        void ConstructForNoGangingVI100_mix16And32()
        {
            allPinTestFixtureVector.emplace_back(
                //pinGroup,                 gangFactor expectedNumPins,
                pgAllMasterPinsForGeneralTest,   1,         48, (DefaultVector){
                //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
                100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
                //ForceIRange,                           MeasureIRange,                         CompensationVCload
                Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
                //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
                VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
                //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
                VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
                //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
                Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
                //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
                VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
                //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
                VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
                //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
                VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
                //CompensationVCloadMax,                 CompensationVCloadMin,
                Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
                //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
                VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
                }
            );
            // std::cout << "ConstructForNoGangingVI100_mix16And32--------" << std::endl;
            // std::cout << "pgAll: " << pgAll.GetAll() << std::endl;
            // std::cout << "pgAllMasterPinsForGeneralTest: " << pgAllMasterPinsForGeneralTest.GetAll() << std::endl;
            // std::cout << pgBank1.GetAll() << std::endl;
            // std::cout << pgBank2.GetAll() << std::endl;
            // std::cout << pgBank3.GetAll() << std::endl;
            // std::cout << pgBank4.GetAll() << std::endl;
            // std::cout << pgBank5.GetAll() << std::endl;
            // std::cout << pgBank6.GetAll() << std::endl;
            // std::cout << pgBank7.GetAll() << std::endl;
            // std::cout << pgBank8.GetAll() << std::endl;

            // std::cout << pgNonGanged.GetAll() << std::endl;
            // std::cout << pgGangable2Master.GetAll() << std::endl;
            // std::cout << pgGangable2Slave.GetAll() << std::endl;

            // std::cout << pgNonGangedForGeneralTest.GetAll() << std::endl;
            // std::cout << pgGangable2MasterForGeneralTest.GetAll() << std::endl;
            // std::cout << pgGangable2SlaveForGeneralTest.GetAll() << std::endl;
        }
    };
    const PinTestFixtureConstructionHelper pinTestFixtureConstructionHelper(TEST_GANGING, TEST_BOARDS);
    PinTestFixtureReferenceVector generalPinTestFixtureRefVector(PinTestFixtureReferenceVectorFactory::GetReferenceVector(pinTestFixtureConstructionHelper.GetAllPinTestFixtureVector()));

    int loopNo(0); // shall be modified only in TEST(InitializeAdapterBoard) which cannot be skipped
    int  maxSites(0);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    int  ActSettleTime_us(0);
    uint32_t  ActSettleTimeVal(0);
#endif
    int  Fv_Meas_Delay_us(0);
    int  Fi_Meas_Delay_us(0);
    bool EnableDefaultValuesCheck(false);
    double Meas_Precision(0.0);

    //----------------------------------------------------------------------------
#define ENABLE_FCM_PAGE_ERR_CHK

    class ChkFcmPageErr {
        const std::string Cxt;
    public:
        bool check(const char* file, const int line, bool fromConstructor=false, bool fromDestructor=false) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            CHECK(false == ((fromConstructor == true) && (fromDestructor == true)));

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            bool detected(false);

            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                // Check each segment to determine if a FCM_PAGE_ERR occurred
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned int vicStat(reg.read(VIC_STAT)); // Read the raw status
                const unsigned int status(reg.read(VIC_FASTCLP_FCM_ERR)); // Read the raw status
                if ( (vicStat & VIC_STAT_FCM_PAGE_ERR) || (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) ) {
                    detected = true;
                    // Report the FCM_PAGE_ERR
                    std::cout << "Detected FCM_PAGE_ERR! VIC_STAT,0x" << std::hex << vicStat << ", VIC_FASTCLP_FCM_ERR,0x" << (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) << std::dec;
                    if ( fromDestructor ) {
                        std::cout << ", End of TEST(" << Cxt << ")" << std::endl;
                    } else {
                        std::cout << ", TEST(" << Cxt << "), File: " << file << ", Line: " << line << std::endl;
                    }

                    // Clear FCM_PAGE_ERR
                    reg.write(VIC_FASTCLP_FCM_ERR, status);

                    // Confirm it cleared the FCM_PAGE_ERR
                    const unsigned int chkVicStat(reg.read(VIC_STAT));
                    const unsigned int chkVicFastClpFcmErr(reg.read(VIC_FASTCLP_FCM_ERR));
                    CHECK(0 == (chkVicStat & VIC_STAT_FCM_PAGE_ERR));
                    CHECK(0 == (chkVicFastClpFcmErr & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR));
                }
                if ( fromConstructor ) {
                    // Enable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, (VIC_GCSR_FCM_PAGE_ERR_EN_WE | VIC_GCSR_FCM_PAGE_ERR_EN));
                } else if ( fromDestructor ) {
                    // Disable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, VIC_GCSR_FCM_PAGE_ERR_EN_WE);
                }
            }
            return(detected);
        }

        ChkFcmPageErr(std::string const& cxt, const char* file, const int line) : Cxt(cxt) {
            check(file, line, true, false);
        }

        ~ChkFcmPageErr() {
            check(NULL, -1, false, true);
        }
    };

    void CheckDefaultsByAPIs (const PinTestFixture& pinTestFixture, const StringS1D& waveforms)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (pinTestFixture.pinGroup           );
        PinML const& pinsA(pinTestFixture.pinGroup.GetPortA());
        PinML const& pinsB(pinTestFixture.pinGroup.GetPortB());
        DefaultVector const& defVector(pinTestFixture.defaultVector);

        //Ganging Configuration
        VERBOSE_CHECK(checkClose(pins, defVector.configI, VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS,  VI.GetConfigMode(pins)));
        VERBOSE_CHECK(checkClose(pins, defVector.configV, VI.GetConfigV(pins), PRECISION));

        //Connection
        VERBOSE_CHECK(checkEqual(pins , VI_MODE_LOCAL  , VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins , VI_MODE_LOCAL  , VI.GetConnectMode(pins)));
        VERBOSE_CHECK(checkEqual(pins , VI_DISCONNECTED, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins , CONNECT_OFF    , SYS.GetConnectState(pins)));
        VERBOSE_CHECK(checkEqual(pins , VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
        VERBOSE_CHECK(checkEqual(pins , VI_SWITCH_AUTO , VI.GetSwitchMode(pins)));

        //Trigger
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                    VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                    VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, "",                             VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                             VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                    VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                    VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));
        VERBOSE_CHECK(checkEqual(pins, "",                             VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                             VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP)));

        //Clamp
        VERBOSE_CHECK(checkClose(pins, defVector.clampImax, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampImin, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmax, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmin, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.forceIRange, VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,            VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        PinML measPins;
        PinML refPins;
        pinTestFixture.GetMostMeasureVdiffPinsPortA(measPins, refPins);
        if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
            FloatM1D actResultsVdiffM1D;
            const double defMeasureDiffDelay(VI100_DEF_MEASURE_DELAY_MVD * VI100_DEF_SAMPLES_AVG_COUNT);
            VI.MeasureVdiffAverage(measPins, refPins, actResultsVdiffM1D, static_cast<FloatM1D>(UTL_VOID));
            VERBOSE_CHECK(checkClose(measPins, defMeasureDiffDelay          , VI.GetMeasureDelay(measPins),  PRECISION));
            VERBOSE_CHECK(checkClose(measPins, VI100_DEF_MEASURE_DIFF_VRANGE, VI.GetMeasureVRange(measPins), PRECISION));
        }

        FloatM1D actResultsVM1D;
        VI.MeasureVAverage(pinsA, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
        VI.ClearMeasurements(pins);
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE,                     VI.GetInvalidMeasureValue(pins),    PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_DELAY,            VI.GetMeasureDelay(pins),           PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS,                   VI.GetMeasureFilterType(pins)));
        VERBOSE_CHECK(checkClose(pins, defVector.measureIRange,            VI.GetMeasureIRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(      MEASURE_PARALLEL,                   VI.GetMeasureMethod()));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_MODE,             VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_SAMPLES,          VI.GetMeasureSamples(pins),         PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_TYPE,             VI.GetMeasureType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,           VI.GetMeasureVRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT,        VI.GetSamplesAverageCount(pins)));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.compensationVCload,       VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT,              VI.GetCompensationVType(pins)));

        //Transient Detect
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));

        //Miscellaneous
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE,             VI.ReadAlarms(pins)));
    }

    // perform validation at end of individual test to make sure cached properties and
    // the associated FW registers are restored to defaults
    // to consider validation time, place object after PrintTestName object (see code below):
    // -----------------------
    //    PrintTestName();
    //    VI100StatusValidator Validator;
    // -----------------------
    class VI100StatusValidator {
        protected:
            // extensible vector to add extra PinTestFixture
            class CollectedPinTestFixtureReferenceVector: public PinTestFixtureReferenceVector {
                public:
                    CollectedPinTestFixtureReferenceVector(): PinTestFixtureReferenceVector() {}

                public:
                    void Add(const std::vector<std::reference_wrapper<const PinTestFixture>>& V) {
                        refVector.insert(refVector.end(), V.begin(), V.end());
                    }

                    void Add(const PinTestFixture& F) { refVector.push_back(F); }
            } pinTestFixtureRefVector;
            StringS1D Waveforms;

        public:
            VI100StatusValidator() {
                static const PinTestFixture pinTestFixtureExtra = MakePinTestFixture(pgGangable2MasterForGeneralTest, VI100_DEF_CONFIG_V, VI100_DEF_CONFIG_I, 1);

                if(EnableDefaultValuesCheck) {
                    fprintf(stdout, "-- Enabled default values validation\n");

                    pinTestFixtureRefVector.Add(generalPinTestFixtureRefVector.GetReferenceVector());
                    pinTestFixtureRefVector.Add(pinTestFixtureExtra);
                }
            }

            ~VI100StatusValidator() {
                for (PinTestFixture const& pinTestFixture : pinTestFixtureRefVector.GetReferenceVector()) {
                    CheckDefaultsByAPIs(pinTestFixture, Waveforms);
                }
            }

        public:
            void SetWaveforms(const StringS1D& V) { Waveforms = V; }
    };

    // General dynamic ganging configuration
    double GetGeneralDynamicGangingMaxV()
    {
        return 2.5;
        // return 1.5;
    }

    double GetGeneralDynamicGangingMaxI(double gangMultiplier)
    {
        return GetGangCurrent(VI100_MAX_CONFIG_I, gangMultiplier);
        // FIXME: revisit this value for dynamic ganging
        // return GetGangCurrent(0.3, gangMultiplier);
    }

    //----------------------------------------------------------------------------
    // Display a subset of /proc/meminfo entries
    // To see the description of each entry: > man proc
    void PrintMemInfo(bool printAll=false)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        // The set of /proc/meminfo entries that are normally displayed
        std::set<std::string> meminfoDisplay = { "MemTotal", "MemFree", "MemAvailable", "SwapCached", "SwapTotal", "SwapFree", "Shmem" };

        std::string line;
        const char *filename("/proc/meminfo");
        std::ifstream myfile (filename);
        if (myfile.is_open()) {
            VERBOSE_TEXT(std::cout << std::endl);
            VERBOSE_TEXT(std::cout << "Parsing file \"" << filename << "\"" << std::endl);
            while(getline (myfile,line)) {
                std::size_t endOfName = line.find(":");
                std::string name = line.substr(0, endOfName);
                if(printAll)
                    VERBOSE_TEXT(std::cout << line << std::endl);
                else {
                    if(meminfoDisplay.find(name) != meminfoDisplay.end()) {
                        VERBOSE_TEXT(std::cout << line << std::endl);
                    }
                }
            }
            myfile.close();
        }
        else {
            CHECK(false);
            VERBOSE_TEXT(std::cout << std::endl);
            VERBOSE_TEXT(std::cout << "PrintMemInfo was unable to open file \"" << filename << "\"" << std::endl);
        }
        VERBOSE_TEXT(std::cout << std::endl);
    }

    //----------------------------------------------------------------------------
    // This function is to do the work of GateOff
    //----------------------------------------------------------------------------
    void GateOff(const UTL::PinML& pinML, VI_GATE_STATE gateState, unsigned delay_us = ACTIVE_SETTLE_MAX_TIMEOUT_US) {
        IMPORT_UT_CONTEXT(); // to use CHECK

#ifndef USE_GATEOFF_WORK_AROUND
        FloatS prior_timeout = VI.GetTimeout();
        FloatS gate_timeout(delay_us * 1e-6);
        VI.SetTimeout(gate_timeout);
        VI.Gate(pinML, gateState);
        BoolM1D actWaitVal(VI.Wait(pinML));
        VERBOSE_CHECK(checkEqual(pinML, false, actWaitVal)); // no timeout should occur
        if ( actWaitVal.AnyEqual(true) && (delay_us < ACTIVE_SETTLE_MAX_TIMEOUT_US) ) {
            std::cout << "GateOff delay_us(" << delay_us << ") < ACTIVE_SETTLE_MAX_TIMEOUT_US("
                                             << ACTIVE_SETTLE_MAX_TIMEOUT_US << ") may be reason for VI.Wait() reporting timeout was detected." << std::endl;
        }
        VI.SetTimeout(prior_timeout);
#else
        if (VI_GATE_OFF_LOZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceVRange(pinML);
            FloatM1D measureRange = VI.GetMeasureVRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_LOZ);
            VI.ForceV(pinML, forceValue, forceRange);
            VI.SetMeasureVRange(pinML, measureRange);
        }
        else if (VI_GATE_OFF_HIZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceIRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_HIZ);
            VI.ForceI(pinML, forceValue, forceRange);
        }
        else {
            VERBOSE_TEXT(std::cout << "GateOff gateState: " << gateState << " should be VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ" << std::endl);
            CHECK(false);
        }
        usleep(delay_us); // Remove when FW takes care of delays.
#endif
    }

    struct WaveformTestCase {
        struct RampStruct {
            double startLv;
            double stopLv;
            RampStruct(double startLv, double stopLv):
                startLv(startLv), stopLv(stopLv) {}
        };

        struct TriangleStruct {
            double startLv;
            double peakLv;
            TriangleStruct(double startLv, double peakLv):
                startLv(startLv), peakLv(peakLv) {}
        };

        VIWaveformTypeS wfType; // defined by parameter type
        StringS wfName;
        VIForceTypeS forceType;
        double preForce;
        double measDly;
        unsigned numAvg;
        unsigned wfSampCnt;
        unsigned wfLoopCnt;
        double   wfSampRate;

        union {
            RampStruct ramp;
            TriangleStruct triangle;
        };

        WaveformTestCase(const StringS &wfName, const VIForceTypeS &forceType, double preForce, double measDly, unsigned numAvg, unsigned wfSampCnt, unsigned wfLoopCnt, double wfSampRate, const RampStruct &ramp): wfType(VI_WAVEFORM_RAMP), wfName(wfName), forceType(forceType), preForce(preForce), measDly(measDly), numAvg(numAvg), wfSampCnt(wfSampCnt), wfLoopCnt(wfLoopCnt), wfSampRate(wfSampRate), ramp(ramp) {}

        WaveformTestCase(const StringS &wfName, const VIForceTypeS &forceType, double preForce, double measDly, unsigned numAvg, unsigned wfSampCnt, unsigned wfLoopCnt, double wfSampRate, const TriangleStruct &triangle): wfType(VI_WAVEFORM_TRIANGLE), wfName(wfName), forceType(forceType), preForce(preForce), measDly(measDly), numAvg(numAvg), wfSampCnt(wfSampCnt), wfLoopCnt(wfLoopCnt), wfSampRate(wfSampRate), triangle(triangle) {}

        double getStartLv() const {
            switch (wfType) {
            case VI_WAVEFORM_RAMP:
                return ramp.startLv;
            case VI_WAVEFORM_TRIANGLE:
                return triangle.startLv;
            default:
                return 0.0;
            }
        }

        string print() const {
            static std::stringstream oss;
            oss.str(""); oss.clear();
            oss << ", wfName," << wfName << ", " << forceType << ", preForce," << preForce
                << ", measDly," << measDly << ", numAvg," << numAvg << ", wfSampCnt," << wfSampCnt
                << ", wfLoopCnt," << wfLoopCnt << ", wfSampRate," << wfSampRate;
            if (wfType == VI_WAVEFORM_RAMP) {
                oss << ", startLv, " << ramp.startLv << ", stopLv," << ramp.stopLv;
            }
            else if (wfType == VI_WAVEFORM_TRIANGLE) {
                oss << ", startLv, " << triangle.startLv << ", peakLv," << triangle.peakLv;
            }
            return oss.str();
        }
    };

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce  measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FvRamp1V"       , VI_FORCE_V, 5.0     , 2.0e-3  , 3     , 16       , 3        , 500.0     ,
        WaveformTestCase::RampStruct(1.0, 3.0)},
        {  "FiRamp30uA"     , VI_FORCE_I, 50e-6   , 100.0e-6, 9     , 32       , 4        , 10.0e3    ,
        WaveformTestCase::RampStruct(40.0e-6, 30.0e-6)},
        {  "FvTriangle1V"   , VI_FORCE_V, 4.0     , 200.0e-6, 20    , 16       , 3        , 5.0e3     ,
        WaveformTestCase::TriangleStruct(1.0, 3.0)},
        {  "FiTriangle0.3uA", VI_FORCE_I, 1.0e-6  , 100.0e-6, 9     , 32       , 3        , 10.0e3    ,
        WaveformTestCase::TriangleStruct(0.5e-6, 0.3e-6)},
    };

    // define and set properties, then select this waveform to specific pins
    void setupWaveform(const PinML &pins, const WaveformTestCase &wf, double wfRange, FloatM1D &dataM1D) {
        const StringS &wfName(wf.wfName);
        if (wf.wfType == VI_WAVEFORM_RAMP) {
            VERBOSE(VI.DefineRampWaveform(wfName, pins, wf.ramp.startLv, wf.ramp.stopLv, wf.wfSampCnt, wf.forceType));
            UTL_DSP_RAMP_WAVEFORM waveform(wfName, pins, wf.ramp.startLv, wf.ramp.stopLv, wf.wfSampCnt);
            dataM1D = waveform.GenerateData();
        }
        else if (wf.wfType == VI_WAVEFORM_TRIANGLE) {
            VERBOSE(VI.DefineTriangleWaveform(wfName, pins, wf.triangle.startLv, wf.triangle.peakLv, wf.wfSampCnt, wf.forceType));
            UTL_DSP_TRIANGLE_WAVEFORM waveform(wfName, pins, wf.triangle.startLv, wf.triangle.peakLv, wf.wfSampCnt);
            dataM1D = waveform.GenerateData();
        }
        VERBOSE(VI.SetWaveformRange(wfName, wfRange));
        VERBOSE(VI.SetWaveformSampleRate(wfName, wf.wfSampRate));
        VERBOSE(VI.SetWaveformLoopCount(wfName, wf.wfLoopCnt));
        VERBOSE(VI.LoadWaveform(wfName));
    }
}

//------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    // FIXME: at present, the HUT is not dependent on the loadboard fixture containing the VI100 version sharkfin.
    // CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // DMDxPpmu50ohmFixture (DMDx 50 Ohm Fixture), part number 650-6436

    UT_LoadBoardInfo(); // display load board info; no pass/fail needed

    // Initialize Global variables from opvars.
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    ActSettleTime_us                     = intVar ("ActSettleTime_us");
#endif
    Fv_Meas_Delay_us                     = intVar ("FV_Meas_Delay_us");
    Fi_Meas_Delay_us                     = intVar ("FI_Meas_Delay_us");
    EnableDefaultValuesCheck             = boolVar("EnableDefaultValuesCheck");
    Meas_Precision                       = floatVar("Meas_Precision");

    // Update the test bank list
    std::string testBanks;
    testBanks = stringVar("TestBanks", testBanks);
    PinGroupContainer::UpdateEnabledBanks(testBanks);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);  // Tell the class this is coming from an HUT (not to be used for FUT or PUT).
    constexpr uint32_t actSettleTimeLsb(4);
    ActSettleTimeVal = static_cast<uint32_t>((ActSettleTime_us + (actSettleTimeLsb - 1))/actSettleTimeLsb);
    bool result = ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleTime_us);
    if ( false == result ) {
        std::ostringstream stm;
        stm << "The value of OpVar ActSettleTime_us results in an invalid ACT_SETTLE.VAL=0x"
				    << std::setw(8) << std::setfill('0') << std::hex << ActSettleTimeVal << std::dec << ".\nSkipping modification of ACT_SETTLE!";
        VERBOSE_TEXT(std::cout << stm.str().c_str() << std::endl);
        CHECK(false);
    } else {
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        VERBOSE_CHECK(checkRegister(pgAll.GetAll(), "ACT_SETTLE", ACT_SETTLE, ACT_SETTLE_VAL, ACT_SETTLE_VAL_OFFSET, ActSettleTimeVal));
    }
#endif

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
    LTXC::VI100_SUP_LIB::enableCalBypass();

    // override LB_PRESENT because HUT doesn't test with a loadboard
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);

#ifdef DBG_BACKDOOR
    const char* latestBuildPath = std::getenv("LATEST_BUILD");
    if (latestBuildPath) {
        std::string vi100LibPath = latestBuildPath;
        vi100LibPath.append("/plugins/idrivers/optional/vi/vi100/1.0.0/libvi100_vi.so");
        dbgBackdoor.Initialize(vi100LibPath.c_str());
    }
#endif // DBG_BACKDOOR

    // Set the debug flag for Cal Relay Hot Switch debug. Default is false.
    const bool isCalRelayHotSwitchDebugging = boolVar("EnableCalRelayHotSwitchDebug", false);
    EnableCalRelayHotSwitchDebug(isCalRelayHotSwitchDebugging);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
        }
    }
#endif
}

//------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    loopNo += 1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    if (1 == loopNo) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName
                  << "\nSimulator     = " << ((isSimMode) ? "true" : "false") << std::endl;

        const int minSlot(0);
        int maxSlot(0);
        BoolS slot62Valid(false);
        SYS.TesterBoardInfo(TESTHEAD_CRATE, 62, slot62Valid);
        maxSlot = slot62Valid ? 61 : 29; // 1 bucket or 2 bucket max slots

        int vi100_16Count(0);
        int vi100_32Count(0);
        for ( int slot(minSlot); slot <= maxSlot; ++slot ) {
            BoolS slotValid(false);
            const BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
            if (slotValid) {
                if (isDMDx() || isDxV()) {
                    if (brdInfo.PartNumber == PHX_VI100_16_PN) {
                        ++vi100_16Count;
                    } else if (brdInfo.PartNumber == PHX_VI100_32_PN) {
                        ++vi100_32Count;
                    }
                }
            }
        }
        std::cout << "InitializeAdapterBoard, Number of VI100_16 boards: " << vi100_16Count << std::endl;
        std::cout << "InitializeAdapterBoard, Number of VI100_32 boards: " << vi100_32Count << std::endl;

        StringS adapterBoardS;
        if (isDMDx()) {
            adapterBoardS = (TEST_GANGING) ? "AdapterBoard_vi100" : "AdapterBoard_vi100_nongang";
            maxSites = 2;
        }
        else if (isDxV()) {
            // FIXME: the adapterboard and number of sites for testing on DxV
            adapterBoardS = (TEST_GANGING) ? "AdapterBoard_vi100" : "AdapterBoard_vi100_nongang";
            maxSites = 2;
        }

        Adapterboard adapterBoard(adapterBoardS);
        if (adapterBoard.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)adapterBoardS);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Adapterboard set to " << adapterBoardS << std::endl;
            } else {
                std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
                CHECK(symb != NULL);
            }
        } else {
            std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
            CHECK(adapterBoard.Valid());
        }
    }

    static int verboseLvl(-1);
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout << "Verbose Level = " << verboseLvl << std::endl;
    }
    PrintMemInfo(verboseLvl >= 5);
}

//------------------------------------------------------------------------------
// Display Cage/Slot/FPGA info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    // perform at first loop only
    if (1 < loopNo)
        return;

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_16 ("SEG1-VIC-1855-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    std::cout << "Minimum FPGA Revisions" << std::endl;
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_16.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    std::cout << std::endl;

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    std::cout << "Actual FPGA Revisions" << std::endl;
    const utl_IPinML iPinML = UTL_GetInternalPinML(pgAll.GetAll());
    Core::SitelessHwResource sitelessPinRsrc(iPinML.GetFilteredTesterBusResource()); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot)
    {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        bool isVI100_16(instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16); // true: VI100_16, false: VI100_32
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
        int instr_at_slot = brdInfo.PartNumber;
        CHECK_EQUAL(true, slotValid);

        // Display the board information similar to the way it appears in the cmiService log
        Core::InstrumentInfo const &iInfo(i_slot.getInstrInfo());
        std::cout << "  " << iInfo << ", PN# " << brdInfo.Prefix << "-" << brdInfo.PartNumber << ", SN# " << brdInfo.SerialNumber << ", VRev " << brdInfo.Variation << "." << brdInfo.Revision << std::endl;

        {
            using namespace SEG0::CPIN;
            Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName(SegmentInfo::CPIN_SEG_NAME));
            SegmentInfo::CacheCpinSegRegisterBus(slot, cpinRegBus);
            reg.setRegisterBus(cpinRegBus);
            const uint32_t cpinFpgaRev(reg.read(FPGA_REV));

            // Display and check the CPIn FPGA Rev info
            FpgaRev CPIn_FpgaRev("CPIn FPGA Revision",
                                 ((cpinFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            CPIn_FpgaRev.Display(slot);
            CHECK(CPIn_FpgaRev >= CPIn_FpgaRevMin);
        }

        {
            using namespace SEG1::VIC;
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG1_NAME));
            SegmentInfo::CacheVicSeg1RegisterBus(slot, vicRegBus);
            reg.setRegisterBus(vicRegBus);
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName(isVI100_16 ? "SEG1-VIC-1855-FPGA Revision" : "SEG1-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= (isVI100_16 ? VIC_FpgaRevMin_16 : VIC_FpgaRevMin_32_SEG1));
        }

        {
            // for VI100_32 Segment2
            if (!isVI100_16) {
                using namespace SEG1::VIC; // register FPGA_REV has the same name and address in segment1 and segment2
                Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG2_NAME));
                reg.setRegisterBus(vicRegBus);
                const uint32_t vicFpgaRev(reg.read(FPGA_REV));
                std::string vicFpgaRevName("SEG2-VIC-1854-FPGA Revision");

                // Display and check the VIC FPGA Rev info
                FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                    ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

                VIC_FpgaRev.Display(slot);
                CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2);
            }
        }
    }
}

TEST(FvMvTrigger)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool DebugScopeWaveform(boolVar("DebugScopeWaveform"));
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    const PinML& pinsA(pgAll.GetPortA());
    const PinML& pinsB(pgAll.GetPortB());
    const PinML& pinsAll(pgAll.GetAll());
    const VIMeasureTypeS testingMeasureType(VI_MEASURE_V);
    const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
    const VITriggerTypeS testingTrigTypes[] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    bool usingPortA(true); // should use portA and portB alternately.

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");
    constexpr double invalidMeasureValue(888.77e-3);

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce   measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FvRamp1V"       , VI_FORCE_V, 5.0     , 2.0e-3  , 3     , 16       , 3        , 500.0     ,
        WaveformTestCase::RampStruct(1.0, 3.0)},
        {  "FvTriangle1V"   , VI_FORCE_V, 4.0     , 400.0e-6, 20    , 16       , 3        , 2.5e3     ,
        WaveformTestCase::TriangleStruct(1.0, 3.0)},
    };

    std::stringstream ss;
    subTestHeader("FvMvTrigger test with VI_TRIGGER_START and VI_TRIGGER_STEP");
    {
        // Set invalid measure value for this entire test
        VERBOSE(VI.SetInvalidMeasureValue(pinsAll, invalidMeasureValue));

        int tdx(0), tMax(wfTestCases.size() * 2 /*TrigTypes*/);
        for (const auto& test : wfTestCases) {
            const unsigned numAvg(test.numAvg);
            const unsigned wfLoopCnt(test.wfLoopCnt);
            const unsigned wfSamples(test.wfSampCnt);
            if (wfLoopCnt == 0) {
                std::cout << "Skip this test because waveform loop count 0 is not allowed for this test structure\n"
                          << "Test parameters: " << test.print() << "\n";
                continue;
            }
            for (VITriggerTypeS const& trigType : testingTrigTypes) {
                const PinML& testPins(usingPortA ? pinsA : pinsB);
                const unsigned& numTestPins(testPins.GetNumPins());
                const unsigned numSamples(wfSamples * wfLoopCnt);

                ss.str(""); ss.clear();
                ss << "Subtest " << (++tdx) << " of " << tMax << ", " << trigType << ", " << testingMeasureType << ", " << testingMeasureMode
                << test.print() << ", pins," << testPins;
                subTestHeader(ss.str(), 3);

                usingPortA = !usingPortA;

                const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(test.preForce).GetRange());
                const double measRng(forceRng);

                VERBOSE(VI.SetBandwidth(testPins, 40.0e3));
                VERBOSE(VI.ForceV(testPins, test.preForce));

                FloatM1D expSamplesM1D;
                setupWaveform(testPins, test, forceRng, expSamplesM1D); // waveform range is the same with promoted FV/FI range

                unsigned measSamples(numSamples);
                double measDelay(test.measDly);
                unsigned sampleAvgCount(numAvg);
                if (DebugScopeWaveform) {
                    unsigned timesOfSamples(3); // Scope 3 times of sample count for covering all waveform data.
                    measDelay = ((trigType == VI_TRIGGER_STEP ? STEP_TRIG_INTERVAL : test.measDly) / 10); // 10X of waveform sample rate.
                    measSamples = numSamples * 10 * timesOfSamples;
                    sampleAvgCount = 1;
                }
                else {
                    VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                }
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                VERBOSE(VI.Wait(testPins)); // To avoid the act settle timeout of previous operations.
#else
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                VERBOSE(VI.ClearMeasurements(testPins));
                // VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, sampleAvgCount, measDelay, false)));
                VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, measSamples, measDelay, sampleAvgCount));

                VERBOSE(VI.ConnectSourceTrigger(testPins, trigType, syncRefSource));
                VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start
                VERBOSE(VI.StartWaveform(testPins));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                TriggerGenerator trigGen(trigPinMeasure, trigPinSource, wfSamples, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                // Check the measure count is increased by triggers.
                if (wfLoopCnt > 1 && trigType == VI_TRIGGER_STEP) {
                    unsigned awgCsrRun(isSimMode ? 0 : 1);
                    if (!DebugScopeWaveform) {
                        UnsignedM1D measCount;
                        VERBOSE(VI.ReadMeasureCount(pinsAll, measCount, isSimMode ? wfSamples : 0));
                        VERBOSE_CHECK(checkEqual(pinsAll, wfSamples, measCount));
                    }
                    VERBOSE_CHECK(checkRegister(pinsAll, AWG_CSR_REG_NAME, AWG_CSR, {
                        {AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1},
                        {AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, awgCsrRun}}));

                    TriggerGenerator trigStepGen(trigPinMeasure, trigPinSource, wfSamples * (wfLoopCnt - 1), STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                    trigStepGen.run(trigType, GenerateSystemTriggersUsingSEQ);
                }

                if (trigType == VI_TRIGGER_STEP) {
                    VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, sampleAvgCount, measDelay, false)));
                }
                else {
                    const double runningTime(max(1.0 / test.wfSampRate * numSamples, GetAcqTime(measSamples, sampleAvgCount, measDelay, false)));
                    VERBOSE(VI.SetTimeout(runningTime));
                }
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                // Check for the register setup of trigger lines
                if (!DebugScopeWaveform) {
                    IntM1D syncRefMeasureLineM1D(numTestPins, 0);
                    UTL_GetSyncRefDestinationLine(syncRefMeasure, testPins, syncRefMeasureLineM1D);
                    VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                }
                IntM1D syncRefSourceLineM1D(numTestPins, 0);
                UTL_GetSyncRefDestinationLine(syncRefSource , testPins, syncRefSourceLineM1D);
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                if (DebugScopeWaveform) {
                    FloatM2D resultM2D;
                    VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                    // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                    VERBOSE(dump(testPins, resultM2D));
                }
                else {
                    UnsignedM1D count;
                    VERBOSE(VI.ReadMeasureCount(pinsAll, count, isSimMode ? numSamples : 0));
                    VERBOSE_CHECK(checkEqual(pinsAll, numSamples, count));
                    VERBOSE_CHECK(checkRegister(pinsAll, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));
                    VERBOSE_CHECK(checkRegister(pinsAll, SAMPLE_CNT_REG_NAME, SAMPLE_CNT, SAMPLE_CNT_DIG_TR_ERR, SAMPLE_CNT_DIG_TR_ERR_OFFSET, 0));

                    FloatM1D expDataM1D(numSamples, invalidMeasureValue);
                    if (trigType == VI_TRIGGER_START) {
                        expDataM1D.SetValue(0, test.getStartLv());
                        for (unsigned i(1); i < numSamples; i++) {
                            unsigned index((i - 1) % wfSamples);
                            expDataM1D.SetValue(i, expSamplesM1D[index]);
                        }
                    }
                    else {
                        for (unsigned i(0); i < numSamples; i++) {
                            unsigned index((i) % wfSamples);
                            expDataM1D.SetValue(i, expSamplesM1D[index]);
                        }
                    }
                    FloatM2D expResultM2D(GetExpMeasureSamples(pinsAll, numSamples, VI100CaptureMemory::DataVector(pinsAll.GetNumPins(), expDataM1D), invalidMeasureValue));
                    FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                    FloatM2D resultM2D;
                    VERBOSE(VI.ReadMeasureSamples(pinsAll, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                    VERBOSE_CHECK(checkClose(pinsAll, expResultM2D, resultM2D, toleranceM2D));
                }

                VERBOSE(VI.ClearMeasurements(testPins));
                VERBOSE(VI.StopWaveform(testPins));
                VERBOSE(VI.DeleteWaveform(test.wfName));
                VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigType));
                VERBOSE(VI.DisconnectSourceTrigger(testPins, trigType));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#endif
            }
        }
    }

    subTestHeader("FvMvTrigger test with VI_TRIGGER_START, VI_TRIGGER_STEP and CPU Trigger in the same segment");
    {
        const StringS& syncRefMeasStart("MySyncRefMeasure");
        const StringS& syncRefSrcStart ("MySyncRefSource");
        const StringS& syncRefMeasStep ("MySyncRefMeasure1");
        const StringS& syncRefSrcStep  ("MySyncRefSource1");
        const PinML& trigPinMeasStart("trigpin1");
        const PinML& trigPinSrcStart ("trigpin2");
        const PinML& trigPinMeasStep ("trigpin3");
        const PinML& trigPinSrcStep  ("trigpin4");
        int tdx(0), tMax(wfTestCases.size());
        for (const PinTestFixture& pinTestFixture : generalPinTestFixtureRefVector.GetReferenceVector()) {
            const PinML& pgStart(pinTestFixture.pinGroup.GetBank1PortA());
            const PinML& pgStep (pinTestFixture.pinGroup.GetBank2PortA());
            const PinML& pgCpu  (pinTestFixture.pinGroup.GetBank3PortA());
            const PinML& allPins(pgStart + pgStep + pgCpu);
            for (const auto& test : wfTestCases) {
                ss.str(""); ss.clear();
                ss << "Subtest " << (++tdx) << " of " << tMax << ", " << testingMeasureType << ", " << testingMeasureMode
                << ", Start trigger pins," << pgStart << ", Step trigger pins," << pgStep << ", Cpu trigger pins," << pgCpu;
                subTestHeader(ss.str(), 3);

                const PinML& testPins(allPins);
                const unsigned numTestPins(testPins.GetNumPins());
                const unsigned numAvg(test.numAvg);
                const unsigned wfLoopCnt(test.wfLoopCnt);
                const unsigned wfSamples(test.wfSampCnt);
                const double preForce(test.preForce);
                const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(preForce).GetRange());
                const double measRng(forceRng);
                const unsigned numSamples(wfSamples * wfLoopCnt);

                VERBOSE(VI.ForceV(testPins, preForce));

                FloatM1D expSamplesM1D;
                setupWaveform(testPins, test, forceRng, expSamplesM1D); // waveform range is the same with promoted FV/FI range

                if (DebugScopeWaveform) {
                    double timesOfSamples(3.0); // Scope 3 times of sample count for covering all waveform data.
                    double measDelay(test.measDly / 10); // 10X of waveform sample rate.
                    unsigned measSamples(numSamples * 10 * timesOfSamples);
                    VERBOSE(VI.ClearMeasurements(testPins));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                    VERBOSE(VI.Wait(testPins)); // To avoid the act settle timeout of previous operations.
#else
                    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                    VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, 1, measDelay, false)));
                    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, testingMeasureMode, measRng, measSamples, measDelay, 1));
                }
                else {
                    VERBOSE(VI.ConnectMeasureTrigger(pgStart, VI_TRIGGER_START, syncRefMeasStart));
                    VERBOSE(VI.ConnectMeasureTrigger(pgStep , VI_TRIGGER_STEP , syncRefMeasStep));
                }

                VERBOSE(VI.ConnectSourceTrigger(pgStart, VI_TRIGGER_START, syncRefSrcStart));
                VERBOSE(VI.ConnectSourceTrigger(pgStep , VI_TRIGGER_STEP , syncRefSrcStep));
                VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start

                if (!DebugScopeWaveform) {
                    VERBOSE(VI.ClearMeasurements(testPins));
                    VERBOSE(VI.SetTimeout(GetAcqTime(numSamples, numAvg, test.measDly, false) + test.measDly));
                    VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, numSamples, test.measDly, numAvg));
                }
                VERBOSE(VI.StartWaveform(testPins));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                if (!DebugScopeWaveform) {
                    // Check the cpu trigger pins have finished the source and measure.
                    VERBOSE_CHECK(checkEqual(pgCpu, false, VI.Wait(pgCpu)));
                    UnsignedM1D cpuCount;
                    VERBOSE(VI.ReadMeasureCount(pgCpu, cpuCount, isSimMode ? numSamples : 0));
                    VERBOSE_CHECK(checkEqual(pgCpu, numSamples, cpuCount));

                    // Check the pins with trigger event connected are waiting for the event.
                    VERBOSE_CHECK(checkEqual(pgStart + pgStep, isSimMode ? false : true, VI.Wait(pgStart + pgStep)));
                    UnsignedM1D eventTriggerCount;
                    VERBOSE(VI.ReadMeasureCount(pgStart + pgStep, eventTriggerCount, 0));
                    VERBOSE_CHECK(checkEqual(pgStart + pgStep, 0, eventTriggerCount));
                }

                {
                    TriggerGenerator trigStartGen(trigPinMeasStart, trigPinSrcStart, 0, 0.0, syncRefMeasStart, syncRefSrcStart);
                    trigStartGen.run(VI_TRIGGER_START, GenerateSystemTriggersUsingSEQ);
                }
                {
                    TriggerGenerator trigStepGen(trigPinMeasStep, trigPinSrcStep, numSamples, STEP_TRIG_INTERVAL, syncRefMeasStep, syncRefSrcStep);
                    trigStepGen.run(VI_TRIGGER_STEP, GenerateSystemTriggersUsingSEQ);
                }
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                // Check for the register setup of trigger lines
                const unsigned numPgStart(pgStart.GetNumPins());
                const unsigned numPgStep(pgStep.GetNumPins());
                if (!DebugScopeWaveform) {
                    IntM1D syncRefMeasStartLineM1D(numPgStart, 0);
                    IntM1D syncRefMeasStepLineM1D (numPgStep , 0);
                    UTL_GetSyncRefDestinationLine(syncRefMeasStart, pgStart, syncRefMeasStartLineM1D);
                    UTL_GetSyncRefDestinationLine(syncRefMeasStep , pgStep , syncRefMeasStepLineM1D);
                    VERBOSE_CHECK(checkRegister(pgStart, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasStartLineM1D));
                    VERBOSE_CHECK(checkRegister(pgStep, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasStepLineM1D));
                }
                IntM1D syncRefSrcStartLineM1D (numPgStart, 0);
                IntM1D syncRefSrcStepLineM1D  (numPgStep , 0);
                UTL_GetSyncRefDestinationLine(syncRefSrcStart , pgStart, syncRefSrcStartLineM1D);
                UTL_GetSyncRefDestinationLine(syncRefSrcStep  , pgStep , syncRefSrcStepLineM1D);
                VERBOSE_CHECK(checkRegister(pgStart, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSrcStartLineM1D));
                VERBOSE_CHECK(checkRegister(pgStep, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSrcStepLineM1D));

                if (DebugScopeWaveform) {
                    FloatM2D resultM2D;
                    VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                    // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                    VERBOSE(dump(testPins, resultM2D));
                }
                else {
                    UnsignedM1D count;
                    VERBOSE(VI.ReadMeasureCount(testPins, count, isSimMode ? numSamples : 0));
                    VERBOSE_CHECK(checkEqual(testPins, numSamples, count));
                    VERBOSE_CHECK(checkRegister(pgStart + pgStep, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));

                    FloatM1D expStartDataM1D(numSamples, invalidMeasureValue);
                    FloatM1D expStepDataM1D(numSamples, invalidMeasureValue);
                    FloatM1D expCpuDataM1D(numSamples, invalidMeasureValue);
                    expStartDataM1D.SetValue(0, test.getStartLv());
                    expCpuDataM1D.SetValue(0, test.preForce);
                    for (unsigned i(1); i < numSamples; i++) {
                        unsigned index((i-1) % wfSamples);
                        expStartDataM1D.SetValue(i, expSamplesM1D[index]);
                        expCpuDataM1D.SetValue(i, expSamplesM1D[index]);
                    }
                    for (unsigned i(0); i < numSamples; i++) {
                        unsigned index(i % wfSamples);
                        expStepDataM1D.SetValue(i, expSamplesM1D[index]);
                    }

                    FloatM2D expResultM2D(numTestPins, numSamples, invalidMeasureValue);
                    const unsigned numStartPins(pgStart.GetNumPins());
                    const unsigned numStartAndStepPins(numStartPins + pgStep.GetNumPins());
                    for (unsigned i(0); i < numTestPins; i++) {
                        if (i < numStartPins) {
                            expResultM2D.SetValue(i, expStartDataM1D);
                        }
                        else if (i < numStartAndStepPins) {
                            expResultM2D.SetValue(i, expStepDataM1D);
                        }
                        else {
                            expResultM2D.SetValue(i, expCpuDataM1D);
                        }
                    }

                    FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                    FloatM2D resultM2D;
                    VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                    VERBOSE_CHECK(checkClose(testPins, expResultM2D, resultM2D, toleranceM2D));
                }

                VERBOSE(VI.ClearMeasurements(testPins));
                VERBOSE(VI.StopWaveform(testPins));
                VERBOSE(VI.DeleteWaveform(test.wfName));
                VERBOSE(VI.DisconnectMeasureTrigger(pgStart, VI_TRIGGER_START));
                VERBOSE(VI.DisconnectSourceTrigger (pgStart , VI_TRIGGER_START));
                VERBOSE(VI.DisconnectMeasureTrigger(pgStep, VI_TRIGGER_STEP));
                VERBOSE(VI.DisconnectSourceTrigger (pgStep , VI_TRIGGER_STEP));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#endif
            }
        }
    }

    subTestHeader("Restore Defaults");
    {
        VI.SetTimeout            (VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pinsAll, VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetBandwidth          (pinsAll, VI100_DEF_BANDWIDTH);
        VI.ForceV                (pinsAll, VI100_DEF_FORCEV);
        VI.SetMeasureVRange      (pinsAll, VI100_DEF_MEASURE_VRANGE);
        VI.SetRailsV             (pinsAll, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pinsAll);
        VI.SetMeasureSamples     (pinsAll, VI100_DEF_MEASURE_SAMPLES);
        VI.SetSamplesAverageCount(pinsAll, VI100_DEF_SAMPLES_AVG_COUNT);
        VI.SetMeasureDelay       (pinsAll, VI100_DEF_MEASURE_DELAY);
        VI.ClearMeasurements     (pinsAll);
        VI.ReadAlarms            (pinsAll);
    }
}

TEST(FvMvdiffTrigger)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool DebugScopeWaveform(boolVar("DebugScopeWaveform"));
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    const PinML& pinsA(pgAll.GetPortA());
    const PinML& pinsB(pgAll.GetPortB());
    const PinML& pinsAll(pgAll.GetAll());
    const VIMeasureTypeS testingMeasureType(VI_MEASURE_VDIFF);
    const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
    const VITriggerTypeS testingTrigTypes[] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI(DYNAMIC_GANG_FACTOR));
    PinTestFixtureWithDynamicGangingReferenceVector pinTestFixtureRefVector(PinTestFixtureReferenceVectorFactory::AddDynamicGangingTestFixture(generalPinTestFixtureRefVector, DYNAMIC_GANG_FACTOR, pgGangable2MasterForGeneralTest, maxV, maxI));
    const LimitVector limits(pinTestFixtureRefVector.FindCommonLimits(pinsAll));
    const double& forceVMax(limits.forceVMax);
    const double& forceVMin(limits.forceVMin);

    PinML lowPinsA;
    PinML highPinsA;
    PinTestFixture::GetMostMeasureVdiffPins(pinsA, DYNAMIC_GANG_FACTOR, lowPinsA,  highPinsA); //FIXME: should solve it for multi-ganging
    PinML lowPinsB;
    PinML highPinsB;
    PinTestFixture::GetMostMeasureVdiffPins(pinsB, DYNAMIC_GANG_FACTOR, lowPinsB,  highPinsB); //FIXME: should solve it for multi-ganging
    PinML lowPinsAB;
    PinML highPinsAB;
    PinTestFixture::GetMostMeasureVdiffPins(pinsAll, DYNAMIC_GANG_FACTOR, lowPinsAB, highPinsAB); //FIXME: should solve it for multi-ganging
    bool usingPortA(true); // should use portA and portB alternately.

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce   measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FvRamp1V"       , VI_FORCE_V, 5.0     , 2.0e-3  , 3     , 16       , 3        , 500.0     ,
        WaveformTestCase::RampStruct(1.0, 3.0)},
        {  "FvTriangle1V"   , VI_FORCE_V, 4.0     , 200.0e-6, 20    , 16       , 3        , 5.0e3     ,
        WaveformTestCase::TriangleStruct(1.0, 3.0)},
    };

    struct VFVDiffMTrianleWaveformTestPinStruct {
        const PinML& measPins;
        const PinML& refPins;
        const PinML& measPinsAB;
        const PinML& lowPins;
    };

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");
    constexpr double invalidMeasureValue(888.77e-3);

    // Set invalid measure value for this entire test
    VERBOSE(VI.SetInvalidMeasureValue(pinsAll, invalidMeasureValue));
    std::stringstream ss;
    subTestHeader("FvMvdiffTrigger test with VI_TRIGGER_START and VI_TRIGGER_STEP");
    {
        const PinML& testPins(usingPortA ? pinsA     : pinsB);
        const PinML& lowPins (usingPortA ? lowPinsA  : lowPinsB);
        const PinML& highPins(usingPortA ? highPinsA : highPinsB);
        const unsigned& numTestPins(testPins.GetNumPins());
        const unsigned& numPairs   (lowPins.GetNumPins());
        const std::vector <VFVDiffMTrianleWaveformTestPinStruct> testPinStructs = {
            // measPins  refPins   measPinsAB
            { lowPins,  highPins, lowPinsAB,  lowPins },
            { highPins, lowPins,  highPinsAB, lowPins },
        };

        int tdx(0), tMax(wfTestCases.size() * 2 /*TrigTypes*/ * testPinStructs.size());
        for (const auto& test : wfTestCases) {
            const unsigned numAvg(test.numAvg);
            const unsigned wfLoopCnt(test.wfLoopCnt);
            const unsigned wfSamples(test.wfSampCnt);
            const unsigned numSamples(wfSamples * wfLoopCnt);
            const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(test.preForce).GetRange());
            const double measRng(forceRng);
            const double mvdToRangeRatio(1.0 - Meas_Precision);
            if (wfLoopCnt == 0) {
                std::cout << "Skip this test because waveform loop count 0 is not allowed for this test structure\n"
                          << "Test parameters: " << test.print() << "\n";
                continue;
            }

            VERBOSE(VI.SetAccuracy(testPins, VI_ACCURACY_LOW));

            for (const auto& testPinsStruct : testPinStructs) {
                const PinML& measPins(testPinsStruct.measPins);
                const PinML& refPins(testPinsStruct.refPins);
                const PinML& measPinsAB(testPinsStruct.measPins);
                const DifferentialMeasureResource mvdResource(measPins, refPins, testingMeasureType);

                for (VITriggerTypeS const& trigType : testingTrigTypes) {
                    ss.str(""); ss.clear();
                    ss << "Subtest " << (++tdx) << " of " << tMax << ", " << trigType << ", " << testingMeasureType << ", " << testingMeasureMode
                    << ", MeasPins," << measPins << ", RefPins," << refPins;
                    subTestHeader(ss.str(), 3);

                    usingPortA = !usingPortA;

                    const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(test.preForce).GetRange());
                    const double measRng(forceRng);

                    VERBOSE(VI.ForceV(testPins, test.preForce));

                    FloatM1D expSamplesM1D;
                    setupWaveform(testPins, test, forceRng, expSamplesM1D); // waveform range is the same with promoted FV/FI range

                    unsigned measSamples(numSamples);
                    double measDelay(test.measDly);
                    unsigned sampleAvgCount(numAvg);
                    double acqTime(0.0);
                    if (DebugScopeWaveform) {
                        double timesOfSamples(3.0); // Scope 3 times of sample count for covering all waveform data.
                        measDelay = ((trigType == VI_TRIGGER_STEP ? STEP_TRIG_INTERVAL : test.measDly) / 10); // 10X of waveform sample rate.
                        measSamples = numSamples * 10 * timesOfSamples;
                        sampleAvgCount = 1;
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                        VERBOSE(VI.Wait(testPins));
#else
                        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                        VERBOSE(VI.ClearMeasurements(testPins));
                        acqTime = GetAcqTime(measSamples, sampleAvgCount, measDelay, false);
                        VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, testingMeasureMode, measRng, measSamples, measDelay, sampleAvgCount));
                    }
                    else {
                        VERBOSE(VI.ConnectMeasureTrigger(measPins, trigType, syncRefMeasure));
                        VERBOSE(VI.ClearMeasurements(measPins));
                        acqTime = GetMvdAcqTime(numSamples, numAvg, measDelay, false) + measDelay;
                        VERBOSE(VI.StartMeasureDiff(measPins, refPins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDelay, numAvg));
                    }

                    VERBOSE(VI.ConnectSourceTrigger(testPins, trigType, syncRefSource));
                    VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                    VERBOSE(VI.PrepareWaveform());
                    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                    VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start
                    VERBOSE(VI.StartWaveform(testPins));
                    VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                    TriggerGenerator trigGen(trigPinMeasure, trigPinSource, wfSamples, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                    trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                    // Check the measure count is increased by triggers.
                    if (wfLoopCnt > 1 && trigType == VI_TRIGGER_STEP) {
                        unsigned awgCsrRun(isSimMode ? 0 : 1);
                        if (!DebugScopeWaveform) {
                            UnsignedM1D measCount;
                            VERBOSE(VI.ReadMeasureCount(measPins, measCount, isSimMode ? wfSamples : 0));
                            VERBOSE_CHECK(checkEqual(measPins, wfSamples, measCount));
                        }
                        VERBOSE_CHECK(checkRegister(measPins, AWG_CSR_REG_NAME, AWG_CSR, {
                            {AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, awgCsrRun},
                            {AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1}}));

                        TriggerGenerator trigStepGen(trigPinMeasure, trigPinSource, wfSamples * (wfLoopCnt - 1), STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                        trigStepGen.run(trigType);
                    }
                    // After the last trigger is performed, need to allow sufficient time for the active settle and the acquisition to complete
                    const double timeOut(std::max((acqTime * 1.25), (ACTIVE_SETTLE_MAX_TIMEOUT_US * 1.0e-6)));
                    VERBOSE(VI.SetTimeout(timeOut));
                    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                    // Check for the register setup of trigger lines
                    if (!DebugScopeWaveform) {
                        IntM1D syncRefMeasureLineM1D(lowPins.GetNumPins(), 0);
                        UTL_GetSyncRefDestinationLine(syncRefMeasure, lowPins , syncRefMeasureLineM1D);
                        VERBOSE_CHECK(checkRegister(lowPins , DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                    }
                    IntM1D syncRefSourceLineM1D (numTestPins, 0);
                    UTL_GetSyncRefDestinationLine(syncRefSource , testPins, syncRefSourceLineM1D);
                    VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                    if (DebugScopeWaveform) {
                        FloatM2D resultM2D;
                        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                        // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                        VERBOSE(dump(testPins, resultM2D));
                    }
                    else {
                        UnsignedM1D count;
                        VERBOSE(VI.ReadMeasureCount(measPins, count, isSimMode ? numSamples : 0));
                        VERBOSE_CHECK(checkEqual(measPins, numSamples, count));
                        VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));
                        VERBOSE_CHECK(checkRegister(testPins, SAMPLE_CNT_REG_NAME, SAMPLE_CNT, SAMPLE_CNT_DIG_TR_ERR, SAMPLE_CNT_DIG_TR_ERR_OFFSET, 0));

                        FloatM2D resultM2D;
                        VERBOSE(VI.ReadMeasureSamples(measPins, resultM2D, isSimMode ? 0 : static_cast<FloatM>(UTL_VOID)));
                        VERBOSE_CHECK(checkClose(measPins, 0, resultM2D, Meas_Precision));
                    }

                    VERBOSE(VI.ClearMeasurements(measPins));
                    VERBOSE(VI.StopWaveform(testPins));
                    VERBOSE(VI.DeleteWaveform(test.wfName));
                    VERBOSE(VI.DisconnectMeasureTrigger(measPins, trigType));
                    VERBOSE(VI.DisconnectSourceTrigger(testPins, trigType));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                    VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                    VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#endif
                }
            }
        }
    }

    subTestHeader("FvMvdiffTrigger test with VI_TRIGGER_START, VI_TRIGGER_STEP and CPU Trigger in the same segment");
    {
        const StringS& syncRefMeasStart("MySyncRefMeasure");
        const StringS& syncRefSrcStart ("MySyncRefSource");
        const StringS& syncRefMeasStep ("MySyncRefMeasure1");
        const StringS& syncRefSrcStep  ("MySyncRefSource1");
        const PinML& trigPinMeasStart("trigpin1");
        const PinML& trigPinSrcStart ("trigpin2");
        const PinML& trigPinMeasStep ("trigpin3");
        const PinML& trigPinSrcStep  ("trigpin4");

        for (const PinTestFixture& pinTestFixture : generalPinTestFixtureRefVector.GetReferenceVector()) {
            const PinML& pgStart(pinTestFixture.pinGroup.GetBank1PortA());
            const PinML& pgStep (pinTestFixture.pinGroup.GetBank2PortA());
            const PinML& pgCpu  (pinTestFixture.pinGroup.GetBank3PortA());
            const PinML& allPins(pgStart + pgStep + pgCpu);
            // make sure measPins/refPin has same trigger source so that we have no warry about timing/synchronization issue
            const PinML testStartPins(pgStart * allPins);
            const PinML testStepPins(pgStep * allPins);
            const PinML testCpuPins(pgCpu * allPins);
            PinML lowStartPins;
            PinML lowStepPins;
            PinML lowCpuPins;
            PinML highStartPins;
            PinML highStepPins;
            PinML highCpuPins;
            PinTestFixture::GetMostMeasureVdiffPins(testStartPins, DYNAMIC_GANG_FACTOR, lowStartPins, highStartPins);
            PinTestFixture::GetMostMeasureVdiffPins(testStepPins , DYNAMIC_GANG_FACTOR, lowStepPins , highStepPins);
            PinTestFixture::GetMostMeasureVdiffPins(testCpuPins  , DYNAMIC_GANG_FACTOR, lowCpuPins  , highCpuPins);

            const PinML lowPins(lowStartPins + lowStepPins + lowCpuPins);
            const PinML highPins(highStartPins + highStepPins + highCpuPins);
            const PinML testPins(lowPins + highPins);
            const int       numTestPins(testPins.GetNumPins());
            const int       numPairs   (lowPins.GetNumPins());
            const double    mvdToRangeRatio(1.0 - Meas_Precision);
            const std::vector <VFVDiffMTrianleWaveformTestPinStruct> testPinStructs = {
                // measPins  refPins   measPinsAB
                { lowPins,  highPins, lowPinsAB,  lowPins },
            };

            int tdx(0), tMax(wfTestCases.size() * testPinStructs.size());
            for (const auto& test : wfTestCases) {
                const unsigned numAvg(test.numAvg);
                const unsigned wfLoopCnt(test.wfLoopCnt);
                const unsigned wfSamples(test.wfSampCnt);
                const double measDly(test.measDly);
                const unsigned  numSamples(wfSamples * wfLoopCnt);

                VERBOSE(VI.SetAccuracy(testPins, VI_ACCURACY_LOW));

                for (const auto& testPinStruct : testPinStructs) {
                    const PinML& measPins(testPinStruct.measPins);
                    const PinML& refPins(testPinStruct.refPins);
                    const PinML& measPinsAB(testPinStruct.measPins);
                    const DifferentialMeasureResource mvdResource(measPins, refPins, testingMeasureType);
                    const PinML  pgMeasTriggerStart(pgStart * lowPins);
                    const PinML  pgMeasTriggerStep (pgStep  * lowPins);

                    ss.str(""); ss.clear();
                    ss << "Subtest " << (++tdx) << " of " << tMax << ", " << testingMeasureType << ", " << testingMeasureMode
                    << ", pgStart," << pgStart << ", pgStep," << pgStep << ", pgCpu," << pgCpu
                    << ", measPins," << measPins << ", refPins," << refPins
                    << ", startPins," << pgStart * measPins << ", stepPins," << pgStep * measPins << ", cpuPins," << pgCpu * measPins
                    << ", startRefs," << pgStart * refPins << ", stepRefs," << pgStep * refPins << ", cpuRefs," << pgCpu * refPins;
                    subTestHeader(ss.str(), 3);

                    const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(test.preForce).GetRange());
                    const double measRng(forceRng);
                    double acqTime(0.0);

                    VERBOSE(VI.ForceV(testPins, test.preForce));
                    FloatM1D expSamplesM1D;
                    setupWaveform(testPins, test, forceRng, expSamplesM1D); // waveform range is the same with promoted FV/FI range

                    if (DebugScopeWaveform) {
                        double timesOfSamples(3.0); // Scope 3 times of sample count for covering all waveform data.
                        double measDelay(test.measDly / 10); // 10X of waveform sample rate.
                        unsigned measSamples(numSamples * 10 * timesOfSamples);
                        VERBOSE(VI.ClearMeasurements(testPins));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                        VERBOSE(VI.Wait(testPins)); // To avoid the act settle timeout of previous operations.
#else
                        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                        acqTime = GetAcqTime(measSamples, 1, measDelay, false);
                        VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, testingMeasureMode, measRng, measSamples, measDelay, 1));
                    }
                    else {
                        VERBOSE(VI.ConnectMeasureTrigger(pgStart, VI_TRIGGER_START, syncRefMeasStart));
                        VERBOSE(VI.ConnectMeasureTrigger(pgStep , VI_TRIGGER_STEP , syncRefMeasStep));
                    }

                    VERBOSE(VI.ConnectSourceTrigger(pgStart, VI_TRIGGER_START, syncRefSrcStart));
                    VERBOSE(VI.ConnectSourceTrigger(pgStep , VI_TRIGGER_STEP , syncRefSrcStep));
                    VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                    VERBOSE(VI.PrepareWaveform());
                    VERBOSE(VI.Gate(testPins, VI_GATE_ON)); // give time for preForce to stabilize before awg start
                    VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6));
                    VERBOSE(VI.StartWaveform(testPins));

                    if (!DebugScopeWaveform) {
                        VERBOSE(VI.ClearMeasurements(testPins));
                        acqTime = GetMvdAcqTime(numSamples, numAvg, measDly, false) + measDly;
                        // After the CPU trigger is performed, need to allow sufficient time for the active settle and the acquisition to complete
                        const double timeOut(std::max((acqTime * 1.25), (ACTIVE_SETTLE_MAX_TIMEOUT_US * 1.0e-6)));
                        VERBOSE(VI.SetTimeout(timeOut));
                        VERBOSE(VI.StartMeasureDiff(measPins, refPins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDly, numAvg));

                        // Check the cpu trigger pins have finished the source and measure.
                        VERBOSE_CHECK(checkEqual(pgCpu * measPins, false, VI.Wait(pgCpu * measPins)));

                        UnsignedM1D cpuCount;
                        VERBOSE(VI.ReadMeasureCount(pgCpu * measPins, cpuCount, isSimMode ? numSamples : 0));
                        VERBOSE_CHECK(checkEqual(pgCpu * measPins, numSamples, cpuCount));

                        PinML cpuPins(pgCpu * measPins);
                        FloatM2D cpuResultM2D;
                        VERBOSE(VI.ReadMeasureSamples(cpuPins, cpuResultM2D, isSimMode ? 0 : static_cast<FloatM>(UTL_VOID)));

                        // Check the pins with trigger event connected are waiting for the event.
                        VERBOSE_CHECK(checkEqual((pgStart + pgStep) * measPins, isSimMode ? false : true, VI.Wait((pgStart + pgStep) * measPins)));
                        UnsignedM1D eventTriggerCount;
                        VERBOSE(VI.ReadMeasureCount(pgStart + pgStep, eventTriggerCount, 0));
                        VERBOSE_CHECK(checkEqual(pgStart + pgStep, 0, eventTriggerCount));
                    }

                    // give time for awg to start and stabilize before triggering measure
                    VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6));

                    {
                        TriggerGenerator trigStartGen(trigPinMeasStart, trigPinSrcStart, 0, 0.0, syncRefMeasStart, syncRefSrcStart);
                        trigStartGen.run(VI_TRIGGER_START);
                    }
                    {
                        TriggerGenerator trigStepGen(trigPinMeasStep, trigPinSrcStep, numSamples, STEP_TRIG_INTERVAL, syncRefMeasStep, syncRefSrcStep);
                        trigStepGen.run(VI_TRIGGER_STEP);
                    }
                    // After the last trigger is performed, need to allow sufficient time for the active settle and the acquisition to complete
                    const double timeOut(std::max((acqTime * 1.25), (ACTIVE_SETTLE_MAX_TIMEOUT_US * 1.0e-6)));
                    VERBOSE(VI.SetTimeout(timeOut));
                    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                    // Check for the register setup of trigger lines
                    if (!DebugScopeWaveform) {
                        IntM1D syncRefMeasStartLineM1D(pgMeasTriggerStart.GetNumPins(), 0);
                        IntM1D syncRefMeasStepLineM1D (pgMeasTriggerStep.GetNumPins() , 0);
                        UTL_GetSyncRefDestinationLine(syncRefMeasStart, pgMeasTriggerStart, syncRefMeasStartLineM1D);
                        UTL_GetSyncRefDestinationLine(syncRefMeasStep , pgMeasTriggerStep , syncRefMeasStepLineM1D);
                        VERBOSE_CHECK(checkRegister(pgMeasTriggerStart, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasStartLineM1D));
                        VERBOSE_CHECK(checkRegister(pgMeasTriggerStep , DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasStepLineM1D));
                    }
                    IntM1D syncRefSrcStartLineM1D (pgStart.GetNumPins(), 0);
                    IntM1D syncRefSrcStepLineM1D  (pgStep.GetNumPins() , 0);
                    UTL_GetSyncRefDestinationLine(syncRefSrcStart , pgStart, syncRefSrcStartLineM1D);
                    UTL_GetSyncRefDestinationLine(syncRefSrcStep  , pgStep , syncRefSrcStepLineM1D);
                    VERBOSE_CHECK(checkRegister(pgStart, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSrcStartLineM1D));
                    VERBOSE_CHECK(checkRegister(pgStep , AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSrcStepLineM1D));

                    if (DebugScopeWaveform) {
                        FloatM2D resultM2D;
                        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                        // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                        VERBOSE(dump(testPins, resultM2D));
                    }
                    else {
                        UnsignedM1D count;
                        VERBOSE(VI.ReadMeasureCount(measPins, count, isSimMode ? numSamples : 0));
                        VERBOSE_CHECK(checkEqual(measPins, numSamples, count));
                        VERBOSE_CHECK(checkRegister(pgStart + pgStep, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));

                        FloatM2D resultM2D;
                        VERBOSE(VI.ReadMeasureSamples(measPins, resultM2D, isSimMode ? 0 : static_cast<FloatM>(UTL_VOID)));
                        VERBOSE_CHECK(checkClose(measPins, 0, resultM2D, Meas_Precision));
                    }

                    VERBOSE(VI.ClearMeasurements(measPins));
                    VERBOSE(VI.StopWaveform(testPins));
                    VERBOSE(VI.DeleteWaveform(test.wfName));
                    VERBOSE(VI.DisconnectMeasureTrigger(pgStart, VI_TRIGGER_START));
                    VERBOSE(VI.DisconnectSourceTrigger (pgStart , VI_TRIGGER_START));
                    VERBOSE(VI.DisconnectMeasureTrigger(pgStep, VI_TRIGGER_STEP));
                    VERBOSE(VI.DisconnectSourceTrigger (pgStep , VI_TRIGGER_STEP));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                    VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                    VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#endif
                }
            }
        }
    }

    subTestHeader("Restore Defaults");
    {
        VI.SetTimeout            (VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pinsAll, VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetAccuracy           (pinsAll, VI100_DEF_ACCURACY_MODE);
        VI.ForceV                (pinsAll, VI100_DEF_FORCEV);
        VI.SetMeasureVRange      (pinsAll, VI100_DEF_MEASURE_VRANGE);
        VI.SetRailsV             (pinsAll, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pinsAll);
        VI.SetMeasureSamples     (pinsAll, VI100_DEF_MEASURE_SAMPLES);
        VI.SetSamplesAverageCount(pinsAll, VI100_DEF_SAMPLES_AVG_COUNT);
        VI.SetMeasureDelay       (pinsAll, VI100_DEF_MEASURE_DELAY,       static_cast<FloatM>(UTL_VOID), VI_MEASURE_V);
        VI.SetMeasureDelay       (pinsAll, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF);
        VI.ClearMeasurements     (pinsAll);
        VI.ReadAlarms            (pinsAll);
    }
}

TEST(FiMiTrigger)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool DebugScopeWaveform(boolVar("DebugScopeWaveform"));
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    std::stringstream ss;
    const VIMeasureTypeS testingMeasureType(VI_MEASURE_I);
    const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
    const VITriggerTypeS testingTrigTypes[] = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");
    constexpr double invalidMeasureValue(888.77e-3);
    constexpr double resistor(100.0e3); // 100k Ohm

    const PinML& pinsA(pgAll.GetPortA());
    const PinML& pinsB(pgAll.GetPortB());
    const PinML& pinsAll(pgAll.GetAll());

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce   measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FiRamp30uA"     , VI_FORCE_I, 50e-6   , 100.0e-6, 9     , 32       , 4        , 10.0e3    ,
        WaveformTestCase::RampStruct(40.0e-6, 30.0e-6)},
        {  "FiTriangle0.3uA", VI_FORCE_I, 1.0e-6  , 100.0e-6, 9     , 32       , 3        , 10.0e3    ,
        WaveformTestCase::TriangleStruct(0.5e-6, 0.3e-6)},
    };

    bool usingPortA(true); // should use port A and port B alternately
    subTestHeader("FiMiTrigger test with VI_TRIGGER_START and VI_TRIGGER_STEP");
    {
        // Set invalid measure value for this entire test
        VERBOSE(VI.SetInvalidMeasureValue(pinsAll, invalidMeasureValue));
        int tdx(0), tMax(wfTestCases.size() * 2 /*TrigTypes*/);
        for (const auto& test : wfTestCases) {
            if (test.wfLoopCnt == 0) {
                std::cout << "Skip this test because waveform loop count 0 is not allowed for this test structure\n"
                          << "Test parameters: " << test.print() << "\n";
                continue;
            }
            for (const VITriggerTypeS& trigType : testingTrigTypes) {
                const PinML& specPortPins(usingPortA ? pinsA : pinsB);
                // const unsigned measureSamples(test.wfSampCnt * test.wfLoopCnt);
                usingPortA = !usingPortA;

                ss.str(""); ss.clear();
                ss << "Subtest " << (++tdx) << " of " << tMax << ", " << trigType << ", " << testingMeasureType << ", " << testingMeasureMode
                << ", pins," << specPortPins;
                subTestHeader(ss.str(), 3);

                std::set<int> usedInstance;
                const utl_IPinML ipins(UTL_GetInternalPinML(specPortPins));
                for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
                    int instance(pinItr->GetInstance());
                    int channel(pinItr->GetBoardChannel());
                    if (0 == usedInstance.count(instance)) {
                        PinML testPins;
                        utl_IPinML itestPins;
                        GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                        const unsigned& numTestPins(testPins.GetNumPins());
                        const unsigned numSamples(test.wfSampCnt * test.wfLoopCnt);
                        const double measRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(test.preForce).GetRange());
                        const double vClamps(fabs(test.preForce * resistor));

                        ss.str(""); ss.clear();
                        ss << "Testing pins: " << testPins
                            << ". resistor " << resistor << " Ohm"
                            << ". pre-force " << test.preForce << "A"
                            << ". start-level " << test.ramp.startLv << "A"
                            << ". stop-level " << test.ramp.stopLv << "A"
                            << ". waveform point interval " << (1.0 / test.wfSampRate * 1e6) << "us"
                            << ". waveform point " << test.wfSampCnt
                            << ". loop count " << test.wfLoopCnt;
                        subTestHeader(ss.str(), 3);

                        // Mark the testpin as being used.
                        for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }
                        if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }

                        VERBOSE(VI.ForceI(testPins, test.preForce));
                        VERBOSE(VI.SetClampsV(testPins, vClamps, -vClamps));
                        VERBOSE(VI.SetBandwidth(testPins, 40e3));
                        FloatM1D expWaveformDataM1D;
                        setupWaveform(testPins, test, measRng, expWaveformDataM1D);

                        unsigned measSamples(numSamples);
                        double measDelay(test.measDly);
                        unsigned sampleAvgCount(test.numAvg);
                        if (DebugScopeWaveform) {
                            double timesOfSamples(3.0);
                            measDelay = ((trigType == VI_TRIGGER_STEP ? STEP_TRIG_INTERVAL : test.measDly) / 10); // 10X of waveform sample rate.
                            measSamples = numSamples * 10 * timesOfSamples;
                            sampleAvgCount = 1;
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                            VERBOSE(VI.Wait(testPins));
#else
                            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                            VERBOSE(VI.ClearMeasurements(testPins));
                            // VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, sampleAvgCount, measDelay, false)));
                            VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, measSamples, measDelay, sampleAvgCount));
                        }
                        else {
                            VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                        }

                        VERBOSE(VI.ConnectSourceTrigger(testPins, trigType, syncRefSource));
                        VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                        VERBOSE(VI.PrepareWaveform());
                        BREAKPOINT("BeforeGateOn", "FiMiTrigger Ramp after connecting cal resistor & before Gate On", 1);
                        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                        VERBOSE(TIME.Wait(Fi_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start

                        if (!DebugScopeWaveform) {
                            VERBOSE(VI.ClearMeasurements(testPins));
                            // VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, test.numAvg, test.measDly, false)));
                            VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, measSamples, test.measDly, test.numAvg));
                        }
                        BREAKPOINT("BeforeArm", "FiMiTrigger Ramp after Gate On & before Arm", 1);
                        VERBOSE(VI.StartWaveform(testPins));
                        VERBOSE(TIME.Wait(Fi_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                        TriggerGenerator trigGen(trigPinMeasure, trigPinSource, test.wfSampCnt, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                        trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                        // Check the measure count is increased by triggers.
                        if (test.wfLoopCnt > 1 && trigType == VI_TRIGGER_STEP) {
                            unsigned awgCsrRun(isSimMode ? 0 : 1);
                            if (!DebugScopeWaveform) {
                                UnsignedM1D measCount;
                                VERBOSE(VI.ReadMeasureCount(testPins, measCount, isSimMode ? test.wfSampCnt : 0));
                                VERBOSE_CHECK(checkEqual(testPins, test.wfSampCnt, measCount));
                            }
                            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, {
                                {AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, awgCsrRun},
                                {AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1}}));

                            TriggerGenerator trigStepGen(trigPinMeasure, trigPinSource, test.wfSampCnt * (test.wfLoopCnt - 1), STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                            trigStepGen.run(trigType);
                        }

                        if (trigType == VI_TRIGGER_STEP) {
                            VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, test.numAvg, test.measDly, false)));
                        }
                        else {
                            const double runningTime(max(1.0 / test.wfSampRate * numSamples, GetAcqTime(measSamples, test.numAvg, test.measDly, false)));
                            VERBOSE(VI.SetTimeout(runningTime));
                        }
                        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                        // Check for the register setup of trigger lines
                        if (!DebugScopeWaveform) {
                            IntM1D syncRefMeasureLineM1D(numTestPins, 0);
                            UTL_GetSyncRefDestinationLine(syncRefMeasure, testPins, syncRefMeasureLineM1D);
                            VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                        }
                        IntM1D syncRefSourceLineM1D(numTestPins, 0);
                        UTL_GetSyncRefDestinationLine(syncRefSource , testPins, syncRefSourceLineM1D);
                        VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                        if (DebugScopeWaveform) {
                            FloatM2D resultM2D;
                            VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                            // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                            VERBOSE(dump(testPins, resultM2D));
                        }
                        else {
                            UnsignedM1D count;
                            VERBOSE(VI.ReadMeasureCount(testPins, count, isSimMode ? measSamples : 0));
                            VERBOSE_CHECK(checkEqual(testPins, measSamples, count));
                            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, isSimMode ? 0 : (test.wfSampCnt == 0 ? 1 : 0)));

                            FloatM1D expDataM1D(measSamples, invalidMeasureValue);
                            if (trigType == VI_TRIGGER_START) {
                                expDataM1D.SetValue(0, test.getStartLv());
                                for (unsigned i(1); i < measSamples; i++) {
                                    unsigned index((i-1) % test.wfSampCnt);
                                    expDataM1D.SetValue(i, expWaveformDataM1D[index]);
                                }
                            }
                            else {
                                for (unsigned i(0); i < measSamples; i++) {
                                    unsigned index(i % test.wfSampCnt);
                                    expDataM1D.SetValue(i, expWaveformDataM1D[index]);
                                }
                            }
                            FloatM2D expResultM2D(GetExpMeasureSamples(testPins, measSamples, VI100CaptureMemory::DataVector(numTestPins, expDataM1D), invalidMeasureValue));
                            FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                            FloatM2D resultM2D;
                            VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                            VERBOSE_CHECK(checkClose(testPins, expResultM2D, resultM2D, toleranceM2D));
                        }

                        VERBOSE(VI.ClearMeasurements(testPins));
                        VERBOSE(VI.StopWaveform(testPins));
                        VERBOSE(VI.DeleteWaveform(test.wfName));
                        VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigType));
                        VERBOSE(VI.DisconnectSourceTrigger(testPins, trigType));
                        VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
                        VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                        if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }

                        // Restore the measure irange and vclamps.
                        // Since here it test one channel per segment at a time, it might cause a power violation when tests another channel in the same bank.
                        // To avoid this, the measure irange and vclamps are set to default.
                        VERBOSE(VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID));
                    }
                }
            }
        }
    }

    subTestHeader("Restore Defaults");
    {
        VI.SetTimeout            (VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pinsAll, VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetBandwidth          (pinsAll, VI100_DEF_BANDWIDTH);
        VI.ForceV                (pinsAll, VI100_DEF_FORCEV);
        VI.SetMeasureVRange      (pinsAll, VI100_DEF_MEASURE_VRANGE);
        VI.SetRailsV             (pinsAll, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pinsAll);
        VI.SetMeasureSamples     (pinsAll, VI100_DEF_MEASURE_SAMPLES);
        VI.SetSamplesAverageCount(pinsAll, VI100_DEF_SAMPLES_AVG_COUNT);
        VI.SetMeasureDelay       (pinsAll, VI100_DEF_MEASURE_DELAY);
        VI.ReadAlarms            (pinsAll);
    }
}

TEST(FiMivTrigger)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool DebugScopeWaveform(boolVar("DebugScopeWaveform"));
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    const PinML& pinsA(pgAll.GetPortA());
    const PinML& pinsB(pgAll.GetPortB());
    const PinML& pinsAll(pgAll.GetAll());
    const VIMeasureTypeS testingMeasureType(VI_MEASURE_V_I);
    const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
    const VITriggerTypeS testingTrigTypes[] = { VI_TRIGGER_START, VI_TRIGGER_STEP };
    constexpr double   invalidMeasureValue(888.77e-3);
    constexpr double resistor(100.0e3); // 100k Ohm

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");

    std::stringstream ss;
    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce   measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FiRamp30uA"     , VI_FORCE_I, 50e-6   , 100.0e-6, 9     , 32       , 4        , 10.0e3    ,
        WaveformTestCase::RampStruct(40.0e-6, 30.0e-6)},
        {  "FiTriangle0.3uA", VI_FORCE_I, 1.0e-6  , 100.0e-6, 9     , 32       , 3        , 10.0e3    ,
        WaveformTestCase::TriangleStruct(0.5e-6, 0.3e-6)},
    };

    bool usingPortA(true); // should use port A and port B alternately
    subTestHeader("FiMivTrigger test with VI_TRIGGER_START and VI_TRIGGER_STEP");
    {
        // Set invalid measure value for this entire test
        VERBOSE(VI.SetInvalidMeasureValue(pinsAll, invalidMeasureValue));
        int tdx(0), tMax(wfTestCases.size() * 2 /*TrigTypes*/);
        for (const auto& test : wfTestCases) {
            if (test.wfLoopCnt == 0) {
                std::cout << "Skip this test because waveform loop count 0 is not allowed for this test structure\n"
                          << "Test parameters: " << test.print() << "\n";
                continue;
            }
            for (const VITriggerTypeS& trigType : testingTrigTypes) {
                const PinML& specPortPins(usingPortA ? pinsA : pinsB);
                // const unsigned measureSamples(test.wfSampCnt * test.wfLoopCnt);
                usingPortA = !usingPortA;

                ss.str(""); ss.clear();
                ss << "Subtest " << (++tdx) << " of " << tMax << ", " << trigType << ", " << testingMeasureType << ", " << testingMeasureMode
                << ", pins," << specPortPins;
                subTestHeader(ss.str(), 3);

                std::set<int> usedInstance;
                const utl_IPinML ipins(UTL_GetInternalPinML(specPortPins));
                for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
                    int instance(pinItr->GetInstance());
                    int channel(pinItr->GetBoardChannel());
                    if (0 == usedInstance.count(instance)) {
                        PinML testPins;
                        utl_IPinML itestPins;
                        GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                        const unsigned& numTestPins(testPins.GetNumPins());
                        const unsigned numSamples(test.wfSampCnt * test.wfLoopCnt);
                        const double measRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(test.preForce).GetRange());
                        const double vClamps(fabs(test.preForce * resistor));

                        ss.str(""); ss.clear();
                        ss << "Testing pins: " << testPins
                            << ". resistor " << resistor << " Ohm"
                            << ". pre-force " << test.preForce << "A"
                            << ". start-level " << test.ramp.startLv << "A"
                            << ". stop-level " << test.ramp.stopLv << "A"
                            << ". waveform point interval " << (1.0 / test.wfSampRate * 1e6) << "us"
                            << ". waveform point " << test.wfSampCnt
                            << ". loop count " << test.wfLoopCnt;
                        subTestHeader(ss.str(), 3);

                        // Mark the testpin as being used.
                        for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }
                        if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }

                        if (vClamps < VI.GetMeasureVRange(testPins)) {
                            VERBOSE(VI.SetClampsV(testPins, vClamps, -vClamps));
                            VERBOSE(VI.SetMeasureVRange(testPins, vClamps));
                        }
                        else {
                            VERBOSE(VI.SetMeasureVRange(testPins, vClamps));
                            VERBOSE(VI.SetClampsV(testPins, vClamps, -vClamps));
                        }
                        VERBOSE(VI.ForceI(testPins, test.preForce));
                        VERBOSE(VI.SetBandwidth(testPins, 40e3));
                        VERBOSE(VI.SetMeasureIRange(testPins, test.preForce));
                        FloatM1D expWaveformDataM1D;
                        setupWaveform(testPins, test, measRng, expWaveformDataM1D);

                        unsigned measureSamples(numSamples);
                        double measDelay(test.measDly);
                        unsigned sampleAvgCount(test.numAvg);
                        if (DebugScopeWaveform) {
                            double timesOfSamples(3.0);
                            measDelay = ((trigType == VI_TRIGGER_STEP ? STEP_TRIG_INTERVAL : test.measDly) / 10); // 10X of waveform sample rate.
                            measureSamples = numSamples * 10 * timesOfSamples;
                            sampleAvgCount = 1;
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                            VERBOSE(VI.Wait(testPins));
#else
                            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#endif
                            VERBOSE(VI.ClearMeasurements(testPins));
                            VERBOSE(VI.SetTimeout(GetAcqTime(numSamples, sampleAvgCount, measDelay, false)));
                            VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, testingMeasureMode, measRng, numSamples, measDelay, sampleAvgCount));
                        }
                        else {
                            VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                        }

                        VERBOSE(VI.ConnectSourceTrigger(testPins, trigType, syncRefSource));
                        VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                        VERBOSE(VI.PrepareWaveform());
                        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                        VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start

                        if (!DebugScopeWaveform) {
                            VERBOSE(VI.ClearMeasurements(testPins));
                            // VERBOSE(VI.SetTimeout(GetAcqTime(measureSamples, test.numAvg, test.measDly, false)));
                            VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng * resistor, measureSamples, test.measDly, test.numAvg));
                        }
                        VERBOSE(VI.StartWaveform(testPins));
                        VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                        TriggerGenerator trigGen(trigPinMeasure, trigPinSource, test.wfSampCnt, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                        trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                        // Check the measure count is increased by triggers.
                        if (test.wfSampCnt > 1 && trigType == VI_TRIGGER_STEP) {
                            unsigned awgCsrRun(isSimMode ? 0 : 1);
                            if (!DebugScopeWaveform) {
                                UnsignedM1D measCount;
                                VERBOSE(VI.ReadMeasureCount(testPins, measCount, isSimMode ? test.wfSampCnt : 0));
                                VERBOSE_CHECK(checkEqual(testPins, test.wfSampCnt, measCount));
                            }
                            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, {
                                {AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1},
                                {AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, awgCsrRun}}));

                            TriggerGenerator trigStepGen(trigPinMeasure, trigPinSource, test.wfSampCnt * (test.wfLoopCnt - 1), STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                            trigStepGen.run(trigType);
                        }

                        if (trigType == VI_TRIGGER_STEP) {
                            VERBOSE(VI.SetTimeout(GetAcqTime(measureSamples, test.numAvg, test.measDly, false)));
                        }
                        else {
                            const double runningTime(max(1.0 / test.wfSampRate * numSamples, GetAcqTime(measureSamples, test.numAvg, test.measDly, false)));
                            // VERBOSE(TIME.Wait(runningTime));
                            // VERBOSE(VI.SetTimeout(0.5));
                            VERBOSE(VI.SetTimeout(runningTime));
                        }
                        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                        // Check for the register setup of trigger lines
                        if (!DebugScopeWaveform) {
                            IntM1D syncRefMeasureLineM1D(numTestPins, 0);
                            UTL_GetSyncRefDestinationLine(syncRefMeasure, testPins, syncRefMeasureLineM1D);
                            VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                        }
                        IntM1D syncRefSourceLineM1D(numTestPins, 0);
                        UTL_GetSyncRefDestinationLine(syncRefSource , testPins, syncRefSourceLineM1D);
                        VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                        if (DebugScopeWaveform) {
                            FloatM2D resultM2D;
                            VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                            // VERBOSE(checkClose(testPins, 0, resultM2D, 0));
                            VERBOSE(dump(testPins, resultM2D));
                        }
                        else {
                            UnsignedM1D count;
                            VERBOSE(VI.ReadMeasureCount(testPins, count, isSimMode ? measureSamples : 0));
                            VERBOSE_CHECK(checkEqual(testPins, measureSamples, count));
                            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));

                            unsigned numVISamples(measureSamples * 2);
                            FloatM1D expDataM1D(numVISamples, invalidMeasureValue);
                            if (trigType == VI_TRIGGER_START) {
                                expDataM1D.SetValue(0, test.getStartLv() * resistor);
                                expDataM1D.SetValue(1, test.getStartLv());
                                for (unsigned i(1); i < measureSamples; i++) {
                                    unsigned index((i-1) % test.wfSampCnt);
                                    FloatM expIValue(expWaveformDataM1D[index]);
                                    expDataM1D.SetValue(i * 2, expIValue * resistor);
                                    expDataM1D.SetValue(i * 2 + 1, expIValue);
                                }
                            }
                            else {
                                for (unsigned i(0); i < measureSamples; i++) {
                                    unsigned index(i % test.wfSampCnt);
                                    FloatM expIValue(expWaveformDataM1D[index]);
                                    expDataM1D.SetValue(i * 2, expIValue * resistor);
                                    expDataM1D.SetValue(i * 2 + 1, expIValue);
                                }
                            }
                            FloatM2D expResultM2D(GetExpMeasureSamples(testPins, numVISamples, VI100CaptureMemory::DataVector(numTestPins, expDataM1D), invalidMeasureValue));
                            FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                            FloatM2D resultM2D(numTestPins, numVISamples, invalidMeasureValue);
                            VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                            VERBOSE_CHECK(checkClose(testPins, expResultM2D, resultM2D, toleranceM2D));
                        }

                        VERBOSE(VI.ClearMeasurements(testPins));
                        VERBOSE(VI.StopWaveform(testPins));
                        VERBOSE(VI.DeleteWaveform(test.wfName));
                        VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigType));
                        VERBOSE(VI.DisconnectSourceTrigger(testPins, trigType));
                        VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
                        VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                        if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }
                    }
                }
            }
        }
    }

    subTestHeader("Restore Defaults");
    {
        VI.SetTimeout            (VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pinsAll, VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetBandwidth          (pinsAll, VI100_DEF_BANDWIDTH);
        VI.Force                 (pinsAll, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
        VI.ForceV                (pinsAll, VI100_DEF_FORCEV);
        VI.SetMeasureVRange      (pinsAll, VI100_DEF_MEASURE_VRANGE);
        VI.SetRailsV             (pinsAll, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pinsAll);
        VI.SetMeasureSamples     (pinsAll, VI100_DEF_MEASURE_SAMPLES);
        VI.SetSamplesAverageCount(pinsAll, VI100_DEF_SAMPLES_AVG_COUNT);
        VI.SetMeasureDelay       (pinsAll, VI100_DEF_MEASURE_DELAY);
        VI.ReadAlarms            (pinsAll);
    }
}

TEST(FvMivdiffTrigger)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool DebugScopeWaveform(boolVar("DebugScopeWaveform"));
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    std::stringstream ss;
    const VIMeasureTypeS measType(VI_MEASURE_I_VDIFF);
    const     double   measureToleranceRatio(Meas_Precision);
    constexpr double   unsetMeasureResultValue(-1.0);
    constexpr double   invalidMeasureValue(888.77e-3);
    constexpr double   force0V(0.0);
    constexpr double   resistor(100.0e3); // 100K Ohm
    const VIMeasureTypeS testingMeasureType(VI_MEASURE_I_VDIFF);
    const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
    const VITriggerTypeS testingTrigTypes[] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce   measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FvRamp1V"       , VI_FORCE_V, 5.0     , 2.0e-3  , 3     , 16       , 3        , 500.0     ,
        WaveformTestCase::RampStruct(1.0, 3.0)},
        {  "FvTriangle1V"   , VI_FORCE_V, 4.0     , 200.0e-6, 10    , 16       , 3        , 5.0e3     , // Note: the average of too many measuring points might take into account the points that were rising the level to the next waveform point. numAvg 10 in this case would only take the first 10 measurings which is the first quarter period of each waveform point.
        WaveformTestCase::TriangleStruct(1.0, 3.0)},
    };

    struct TestPinStruct
    {
        const PinML& measPins;
        const PinML& refPins;
        const PinML& measPinsAB;
        const PinML& lowPins;

        TestPinStruct(const PinML& measPins, const PinML& refPins, const PinML& measPinsAB, const PinML& lowPins) :
            measPins(measPins), refPins(refPins), measPinsAB(measPinsAB), lowPins(lowPins) {}
    };

    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI(DYNAMIC_GANG_FACTOR));
    PinTestFixtureWithDynamicGangingReferenceVector pinTestFixtureRefVector(PinTestFixtureReferenceVectorFactory::AddDynamicGangingTestFixture(generalPinTestFixtureRefVector, DYNAMIC_GANG_FACTOR, pgGangable2MasterForGeneralTest, maxV, maxI));

    const PinML& pinsA(pgAll.GetPortA());
    const PinML& pinsB(pgAll.GetPortB());
    const PinML& pinsAB(pgAll.GetAll());

    PinML lowPinsA;
    PinML highPinsA;
    PinTestFixture::GetMostMeasureVdiffPins(pinsA, DYNAMIC_GANG_FACTOR, lowPinsA,  highPinsA); //FIXME: should solve it for multi-ganging
    PinML lowPinsB;
    PinML highPinsB;
    PinTestFixture::GetMostMeasureVdiffPins(pinsB, DYNAMIC_GANG_FACTOR, lowPinsB,  highPinsB); //FIXME: should solve it for multi-ganging
    PinML lowPinsAB;
    PinML highPinsAB;
    PinTestFixture::GetMostMeasureVdiffPins(pinsAB, DYNAMIC_GANG_FACTOR, lowPinsAB, highPinsAB); //FIXME: should solve it for multi-ganging

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");

    bool isPortA(false);
    // Set invalid measure value for this entire test
    VERBOSE(VI.SetInvalidMeasureValue(pinsAB, invalidMeasureValue));

    subTestHeader("FvMivdiffTrigger test with VI_TRIGGER_START and VI_TRIGGER_STEP");
    int tdx(0), tMax(wfTestCases.size() * 2 /*TrigTypes*/ * 2 /*TestPinStructs*/);
    for (const auto& test : wfTestCases) {
        const PinML& allPins (isPortA ? pinsA    : pinsB);
        const PinML& lowPins (isPortA ? lowPinsA : lowPinsB);
        const PinML& highPins(isPortA ? highPinsA: highPinsB);
        const std::vector <TestPinStruct> testPinStructs = {
            // measPins  refPins   measPinsAB  lowPins
            {  lowPins,  highPins, lowPinsAB,  lowPins },
            {  highPins, lowPins,  highPinsAB, lowPins },
        };

        const VIAccuracyS accuracy(VI_ACCURACY_LOW);
        const double mvdRng(3.0);
        const double forceV(test.preForce);
        const double measDly(test.measDly);
        const unsigned numAvg(test.numAvg);
        const unsigned wavSamples(test.wfSampCnt);
        const unsigned wavLoopCnt(test.wfLoopCnt);
        const unsigned numSamples(wavSamples * wavLoopCnt);
        if (wavLoopCnt == 0) {
            std::cout << "Skip this test because waveform loop count 0 is not allowed for this test structure\n"
                        << "Test parameters: " << test.print() << "\n";
            continue;
        }

        isPortA = !isPortA;
        VERBOSE(VI.SetAccuracy(allPins, accuracy));
        for (const TestPinStruct& testPinStruct : testPinStructs) {
            const PinML& measPins(testPinStruct.measPins);
            const PinML& refPins(testPinStruct.refPins);
            const unsigned numVISamples(numSamples * 2);

            for (VITriggerTypeS const& trigType : testingTrigTypes) {
                ss.str(""); ss.clear();
                ss << "Subtest " << (++tdx) << " of " << tMax << ", trigType," << trigType
                   << ", measPins," << measPins << ", refPins," << refPins;
                subTestHeader(ss.str(), 3);

                std::set<int> usedInstance;
                utl_IPinML const iMeasPins(UTL_GetInternalPinML(measPins));
                utl_IPinML const iRefPins(UTL_GetInternalPinML(refPins));
                for (utl_IPinMLIter measPinIter = iMeasPins.Begin(), refPinIter = iRefPins.Begin(); !measPinIter.End() && !refPinIter.End(); ++measPinIter, ++refPinIter) {
                    const utl_PinSRec& pinSRec(*measPinIter);
                    const int  instance(pinSRec.GetInstance());
                    const int  channel (pinSRec.GetBoardChannel());
                    const SITE site    (pinSRec.GetSite());

                    if (0 == usedInstance.count(instance)) {
                        PinML testPins;
                        PinML testRefPins;
                        utl_IPinML iTestPins;
                        GetOneSpecificPinPerSegment(iMeasPins, testPins, iTestPins, channel, instance & 1); // channel number is 0-base, want to match resource.

                        // Mark the testpin as being used.
                        for (utl_IPinMLIter pItr = iTestPins.Begin(); !pItr.End(); ++pItr) {
                            int instance2(pItr->GetInstance());
                            usedInstance.insert(instance2);
                        }

                        // Get testRefPins
                        const int numTestPins(testPins.GetNumPins());
                        for (int i = 0; i < numTestPins; ++i) {
                            const int idxInOriginalPair(measPins.Find(testPins[i]));
                            if (idxInOriginalPair > -1) {
                                testRefPins += refPins[idxInOriginalPair];
                            }
                        }

                        // Determine lower pins
                        const PinML& testLowPins((measPins == lowPins) ? testPins : testRefPins);

                        // Force values for pins
                        const PinML forcePins(testPins + testRefPins);
                        const int   numForcePins(forcePins.GetNumPins());

                        const double forceI(forceV / resistor);
                        const double fvRng(VI100_SUP_LIB::HwMVRangeInfo(forceV).GetRange());
                        const double miRng(VI100_SUP_LIB::HwMIRangeInfo(forceI).GetRange());
                        VERBOSE(VI.ForceV(forcePins, force0V, fvRng));
                        // connect cal resistor for MI
                        if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }
                        BREAKPOINT("AfterConnectResistor", "FvMivdiffTrigger test after connecting cal resistors", 1);

                        const FloatM1D forceVM1D(numForcePins, forceV);
                        const FloatM1D miRngM1D(numForcePins, miRng);
                        VERBOSE(VI.Force(forcePins, VI_FORCE_V, FloatM1D(numForcePins, forceV), FloatM1D(numForcePins, fvRng), miRngM1D, miRngM1D, -miRngM1D, UTL_VOID));
                        VERBOSE(VI.Gate(forcePins, VI_GATE_ON));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                        VERBOSE(VI.Wait(forcePins));
#else
                        VERBOSE_CHECK(checkEqual(forcePins, false, VI.Wait(forcePins))); // no timeout should occur
#endif

                        FloatM1D expWaveformDataM1D;
                        setupWaveform(forcePins, test, fvRng, expWaveformDataM1D);

                        if (DebugScopeWaveform) {
                            double scopeMeasDelay((trigType == VI_TRIGGER_STEP ? STEP_TRIG_INTERVAL : test.measDly) / 10);
                            double timesOfSamples(3.0);
                            unsigned measSamples(numSamples * 10 * timesOfSamples);
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                            VERBOSE(VI.Wait(forcePins));
#else
                            VERBOSE_CHECK(checkEqual(forcePins, false, VI.Wait(forcePins))); // no timeout should occur
#endif
                            VERBOSE(VI.ClearMeasurements(forcePins));
                            VERBOSE(VI.SetTimeout(GetAcqTime(measSamples, 1, scopeMeasDelay, false)));
                            VERBOSE(VI.StartMeasure(forcePins, VI_MEASURE_V, VI_MEASURE_SAMPLES, fvRng, measSamples, scopeMeasDelay, 1));
                        }
                        else {
                            VERBOSE(VI.SetMeasureVRange(testPins, testRefPins, mvdRng));  // need to set the MVD range prior to arming the waveform to avoid FCM Page Errors
                            VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                        }

                        VERBOSE(VI.ConnectSourceTrigger(forcePins, trigType, syncRefSource));
                        VERBOSE(VI.SelectWaveform(test.wfName, forcePins));
                        VERBOSE(VI.PrepareWaveform());
                        VERBOSE(VI.StartWaveform(forcePins));

                        if (!DebugScopeWaveform) {
                            VERBOSE(VI.StartMeasureDiff(testPins, testRefPins, testingMeasureType, testingMeasureMode, mvdRng, numSamples, measDly, numAvg));
                            // check measurement not yet happened until trigger generated
                            UnsignedM1D count;
                            VI.ReadMeasureCount(forcePins, count, 0);
                            VERBOSE_CHECK(checkEqual(forcePins, 0, count));
                        }

                        // give time for awg to start and stabilize before triggering measure
                        VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6));

                        // Generate trigger
                        TriggerGenerator trigGen(trigPinMeasure, trigPinSource, numSamples, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource, (measPins == lowPins) ? (VI100_MIN_MEASURE_DELAY_MVD * 2 * numAvg) : 0.0); // source trigger delay: gives time for each measure sample to be complete before each source sample. considering MI and MVD are done in sequence.
                        trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);
                        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur

                        // Check for the register setup of trigger lines
                        if (!DebugScopeWaveform) {
                            IntM1D syncRefMeasureLineM1D(testLowPins.GetNumPins(), 0);
                            UTL_GetSyncRefDestinationLine(syncRefMeasure, testLowPins, syncRefMeasureLineM1D);
                            VERBOSE_CHECK(checkRegister(testLowPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                        }
                        IntM1D syncRefSourceLineM1D(numForcePins, 0);
                        UTL_GetSyncRefDestinationLine(syncRefSource, forcePins, syncRefSourceLineM1D);
                        VERBOSE_CHECK(checkRegister(forcePins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                        if (DebugScopeWaveform) {
                            FloatM2D resultM2D;
                            VERBOSE(VI.ReadMeasureSamples(forcePins, resultM2D, static_cast<FloatM2D>(UTL_VOID)));
                            // VERBOSE(checkClose(forcePins, 0, resultM2D, 0));
                            VERBOSE(dump(testPins, resultM2D));
                        }
                        else {
                            FloatM1D expDataM1D(numVISamples, invalidMeasureValue);
                            if (trigType == VI_TRIGGER_START) {
                                expDataM1D.SetValue(0, 0.0);
                                expDataM1D.SetValue(1, test.getStartLv() / resistor);
                                for (unsigned i(1); i < numSamples; i++) {
                                    unsigned index((i-1) % test.wfSampCnt);
                                    FloatM expIValue(expWaveformDataM1D[index] / resistor);
                                    expDataM1D.SetValue(i * 2, 0);
                                    expDataM1D.SetValue(i * 2 + 1, expIValue);
                                }
                            }
                            else {
                                for (unsigned i(0); i < numSamples; i++) {
                                    unsigned index(i % test.wfSampCnt);
                                    FloatM expIValue(expWaveformDataM1D[index] / resistor);
                                    expDataM1D.SetValue(i * 2, 0);
                                    expDataM1D.SetValue(i * 2 + 1, expIValue);
                                }
                            }
                            FloatM2D expResultM2D(GetExpMeasureSamples(testPins, numVISamples, VI100CaptureMemory::DataVector(numTestPins, expDataM1D), invalidMeasureValue));
                            FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                            for (unsigned i(0); i < numTestPins; i++) {
                                for (unsigned j(0); j < numVISamples; j+=2) {
                                    toleranceM2D.SetValue(i, j, Meas_Precision);
                                }
                            }
                            FloatM2D actVISamplesM2D(numTestPins, numVISamples, unsetMeasureResultValue);
                            VERBOSE(VI.ReadMeasureSamples(testPins, actVISamplesM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                            VERBOSE_CHECK(checkClose(testPins, expResultM2D, actVISamplesM2D, toleranceM2D));
                        }

                        VERBOSE(VI.StopWaveform(forcePins));
                        VERBOSE(VI.ClearMeasurements(testPins));
                        VERBOSE(VI.DisconnectMeasureTrigger(allPins, trigType));
                        VERBOSE(VI.DisconnectSourceTrigger(allPins, trigType));
                        // Gate off (also ForceV = 0), after all test checks to make sure they are checked in the same condition
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                        VERBOSE(GateOff(forcePins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                        VERBOSE(GateOff(forcePins, VI_GATE_OFF_LOZ));
#endif
                        if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }
                        BREAKPOINT("AfterDisconnectResistor", "FvMivdiffTrigger test after disconnecting cal resistors", 1);

                        // Restore the measure irange and iclamps. Since here it test one channel per sgement at a time, it might cause a power violation when tests another channel in the same bank. To avoid this, the measure irange and iclamps are set to default.
                        VERBOSE(VI.Force(forcePins, VI_FORCE_V, force0V, force0V, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
                    }
                }
            }
        }
    }

    subTestHeader("Restore Defaults");
    {
        const PinML &pins(pinsAB);
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pins,  VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetAccuracy           (pins,  VI_ACCURACY_HIGH);
        VI.ForceV                (pins,  VI100_DEF_FORCEV);
        VI.SetMeasureVRange      (pins,  VI100_DEF_MEASURE_VRANGE);
        VI.SetMeasureVRange      (lowPinsA, highPinsA, VI100_DEF_MEASURE_DIFF_VRANGE);
        VI.SetRailsV             (pins,  VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pins);
        VI.SetMeasureSamples     (pins,  VI100_DEF_MEASURE_SAMPLES);
        VI.SetSamplesAverageCount(pins,  VI100_DEF_SAMPLES_AVG_COUNT);
        VI.SetMeasureDelay       (pins,  VI100_DEF_MEASURE_DELAY,       static_cast<FloatM>(UTL_VOID), VI_MEASURE_V);
        VI.SetMeasureDelay       (pins,  static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID), VI_MEASURE_VDIFF);
        VI.ReadAlarms            (pins);
    }
}


//------------------------------------------------------------------------------
// Test the fully shared pins with each type of trigger.
//------------------------------------------------------------------------------
TEST(TriggerSharedPin)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    using namespace SEG1::VIC;
    VI100StatusValidator Validator;
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    SetActiveAdapterboard("AdapterBoard_resource_sharing_lb");

    const PinML& pinsA("full_sharing_pin_A");
    const PinML& pinsB("full_sharing_pin_B");
    const PinML& pins("All_full_sharing_pin");

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable2");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");
    constexpr double invalidMeasureValue(888.77e-3);

    const std::vector<WaveformTestCase> wfTestCases = {
        // wfName            forceType   preForce  measDly   numAvg  wfSampCnt  wfLoopCnt  wfSampRate
        // -------------------------------------------------------------------------------------------
        {  "FvRamp1V"       , VI_FORCE_V, 5.0     , 2.0e-3  , 3     , 16       , 3        , 500.0     ,
        WaveformTestCase::RampStruct(1.0, 3.0)},
        {  "FiRamp30uA"     , VI_FORCE_I, 50e-6   , 100.0e-6, 9     , 32       , 4        , 10.0e3    ,
        WaveformTestCase::RampStruct(40.0e-6, 30.0e-6)},
        {  "FvTriangle1V"   , VI_FORCE_V, 4.0     , 200.0e-6, 20    , 16       , 3        , 5.0e3     ,
        WaveformTestCase::TriangleStruct(1.0, 3.0)},
    };

    subTestHeader("FvMvTrigger test using shared pins with Cpu Trigger");
    {
        const PinML& testPins(pinsA);
        const WaveformTestCase& test(wfTestCases[0]);
        const VIMeasureTypeS testingMeasureType(VI_MEASURE_V);
        const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
        const unsigned numTestPins(testPins.GetNumPins());
        const unsigned wfLoopCnt(test.wfLoopCnt);
        const unsigned wfSamples(test.wfSampCnt);
        const unsigned numAvg(test.numAvg);
        const unsigned numSamples(wfSamples * wfLoopCnt);
        const double preForce(test.preForce);
        const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(preForce).GetRange());
        const double measRng(forceRng);
        const double measDelay(test.measDly);

        VERBOSE(VI.SetInvalidMeasureValue(testPins, invalidMeasureValue));
        VERBOSE(VI.SetBandwidth(testPins, 40e3));
        VERBOSE(VI.ForceV(testPins, preForce));
        FloatM1D expSamplesM1D;
        setupWaveform(testPins, test, forceRng, expSamplesM1D); // waveform range is the same with promoted FV/FI range

        VERBOSE(VI.SelectWaveform(test.wfName, testPins));
        VERBOSE(VI.PrepareWaveform());
        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
        VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.SetTimeout(GetAcqTime(numSamples, numAvg, measDelay, false) + measDelay));
        VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDelay, numAvg));

        VERBOSE(VI.StartWaveform(testPins));
        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

        UnsignedM1D measCount;
        VERBOSE(VI.ReadMeasureCount(testPins, measCount, isSimMode ? numSamples : 0));
        VERBOSE_CHECK(checkEqual(testPins, numSamples, measCount));
        FloatM1D expDataM1D(numSamples, invalidMeasureValue);
        expDataM1D.SetValue(0, test.preForce);
        for (unsigned i(1); i < numSamples; i++) {
            unsigned index((i-1) % wfSamples);
            expDataM1D.SetValue(i, expSamplesM1D[index]);
        }
        FloatM2D expResultM2D(numTestPins, numSamples, invalidMeasureValue);
        for (unsigned i(0); i < numTestPins; i++) {
            expResultM2D.SetValue(i, expDataM1D);
        }
        FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
        FloatM2D resultM2D;
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
        VERBOSE_CHECK(checkClose(testPins, expResultM2D, resultM2D, toleranceM2D));

        VERBOSE(VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH));
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StopWaveform(testPins));
        VERBOSE(VI.DeleteWaveform(test.wfName));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
        VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#endif
    }

    subTestHeader("FiMiTrigger test using shared pins with VI_TRIGGER_START");
    {
        const PinML& specPortPins(pinsB);
        const WaveformTestCase& test(wfTestCases[1]);
        const VIMeasureTypeS testingMeasureType(VI_MEASURE_I);
        const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
        const VITriggerTypeS trigType(VI_TRIGGER_START);
        const unsigned wfLoopCnt(test.wfLoopCnt);
        const unsigned wfSamples(test.wfSampCnt);
        const unsigned numSamples(wfSamples * wfLoopCnt);
        const unsigned numAvg(test.numAvg);
        const double preForce(test.preForce);
        const double forceRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(preForce).GetRange());
        const double measRng(forceRng);
        const double measDelay(test.measDly);
        constexpr double resistor(100.0e3); // 100k Ohm
        const double vClamps(fabs(preForce * resistor));
        const unsigned numSpecPortPins(specPortPins.GetNumPins());

        VERBOSE(VI.SetInvalidMeasureValue(specPortPins, invalidMeasureValue));

        std::vector<pair<int, pair<int, int>>> segMap;
        const utl_IPinML ipins(UTL_GetInternalPinML(specPortPins));
        std::set<int> insertChannelIndex;
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
            const int slotId = rsrcItem.getSlotId();
            const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
            if (0 == insertChannelIndex.count(pinSRec.GetPinIndex())) {
                insertChannelIndex.insert(pinSRec.GetPinIndex());
                segMap.push_back({pinSRec.GetPinIndex(), std::make_pair(segment, slotId)});
            }
        }

        std::set<int> usedChannelIndex;
        for (int index(0); index < segMap.size(); index++) {
            if (0 == usedChannelIndex.count(index)) {
                std::set<pair<int, int>> usedSeg;
                usedSeg.insert(segMap[index].second);
                PinML testPins(specPortPins[segMap[index].first]);
                usedChannelIndex.insert(index);
                // find channels in other segments
                for (int channelIter(index + 1); channelIter < segMap.size(); channelIter++) {
                    if (0 == usedSeg.count(segMap[channelIter].second) && 0 == usedChannelIndex.count(channelIter)) {
                        usedSeg.insert(segMap[channelIter].second);
                        testPins += specPortPins[segMap[channelIter].first];
                        usedChannelIndex.insert(channelIter);
                    }
                }
                const unsigned& numTestPins(testPins.GetNumPins());

                if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }

                VERBOSE(VI.ForceI(testPins, test.preForce));
                VERBOSE(VI.SetClampsV(testPins, vClamps, -vClamps));
                VERBOSE(VI.SetBandwidth(testPins, 40e3));
                FloatM1D expWaveformDataM1D;
                setupWaveform(testPins, test, forceRng, expWaveformDataM1D);

                VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                VERBOSE(VI.ConnectSourceTrigger(testPins, trigType, syncRefSource));
                VERBOSE(VI.SelectWaveform(test.wfName, testPins));
                VERBOSE(VI.PrepareWaveform());
                BREAKPOINT("BeforeGateOn", "FiMiTriggerTri after connecting cal resistor & before Gate On", 1);
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start

                VERBOSE(VI.ClearMeasurements(testPins));
                VERBOSE(VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDelay, numAvg));
                BREAKPOINT("BeforeArm", "FiMiTriggerTri after Gate On & before Arm", 1);
                VERBOSE(VI.StartWaveform(testPins));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                TriggerGenerator trigGen(trigPinMeasure, trigPinSource, wfSamples, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource);
                trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                const double runningTime(max(1.0 / test.wfSampRate * numSamples, GetAcqTime(numSamples, numAvg, measDelay, false)));
                VERBOSE(VI.SetTimeout(runningTime));
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

                // Check for the register setup of trigger lines
                IntM1D syncRefMeasureLineM1D(numTestPins, 0);
                UTL_GetSyncRefDestinationLine(syncRefMeasure, testPins, syncRefMeasureLineM1D);
                VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                IntM1D syncRefSourceLineM1D(numTestPins, 0);
                UTL_GetSyncRefDestinationLine(syncRefSource , testPins, syncRefSourceLineM1D);
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                UnsignedM1D measCount;
                VERBOSE(VI.ReadMeasureCount(testPins, measCount, isSimMode ? numSamples : 0));
                VERBOSE_CHECK(checkEqual(testPins, numSamples, measCount));
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0));

                FloatM1D expDataM1D(numSamples, invalidMeasureValue);
                expDataM1D.SetValue(0, test.getStartLv());
                for (unsigned i(1); i < numSamples; i++) {
                    unsigned index((i-1) % test.wfSampCnt);
                    expDataM1D.SetValue(i, expWaveformDataM1D[index]);
                }
                FloatM2D expResultM2D(GetExpMeasureSamples(testPins, numSamples, VI100CaptureMemory::DataVector(numTestPins, expDataM1D), invalidMeasureValue));
                FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                FloatM2D resultM2D;
                VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                VERBOSE_CHECK(checkClose(testPins, expResultM2D, resultM2D, toleranceM2D));

                VERBOSE(VI.ClearMeasurements(testPins));
                VERBOSE(VI.StopWaveform(testPins));
                VERBOSE(VI.DeleteWaveform(test.wfName));
                VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigType));
                VERBOSE(VI.DisconnectSourceTrigger(testPins, trigType));
                VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }

            }
        }

        // restore
        VERBOSE(VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH));
    }

    subTestHeader("FvMivdiffTrigger test using shared pins with VI_TRIGGER_STEP");
    {
        const PinML& specPortPins(pinsA);
        PinML lowPinsA;
        PinML highPinsA;
        PinTestFixture::GetMostMeasureVdiffPins(pinsA, DYNAMIC_GANG_FACTOR, lowPinsA,  highPinsA); //FIXME: should solve it for multi-ganging
        const PinML& measPins(lowPinsA);
        const PinML& refPins(highPinsA);

        const WaveformTestCase& test(wfTestCases[2]);
        const VIMeasureTypeS testingMeasureType(VI_MEASURE_I_VDIFF);
        const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
        const VITriggerTypeS trigType(VI_TRIGGER_STEP);
        const unsigned wfLoopCnt(test.wfLoopCnt);
        const unsigned wfSamples(test.wfSampCnt);
        const unsigned numSamples(wfSamples * wfLoopCnt);
        const unsigned numVISamples(numSamples * 2);
        const unsigned numAvg(test.numAvg);
        constexpr double resistor(100.0e3); // 100k Ohm
        constexpr double force0V(0.0);
        const double preForce(test.preForce);
        const double fvRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(preForce).GetRange());
        const double forceI(preForce / resistor);
        const double miRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(forceI).GetRange());
        const double clampMax(miRng);
        const double clampMin(-miRng);
        const double mvdRng(3.0);
        const double measDelay(test.measDly);
        const VIAccuracyS accuracy(VI_ACCURACY_LOW);

        VERBOSE(VI.SetAccuracy(specPortPins, accuracy));
        VERBOSE(VI.SetInvalidMeasureValue(pins, invalidMeasureValue));

        std::vector<pair<int, pair<int, int>>> segMap;
        std::set<int> insertChannelIndex;
        const utl_IPinML ipins(UTL_GetInternalPinML(measPins));
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
            const int slotId = rsrcItem.getSlotId();
            const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
            if (0 == insertChannelIndex.count(pinSRec.GetPinIndex())) {
                insertChannelIndex.insert(pinSRec.GetPinIndex());
                segMap.push_back({pinSRec.GetPinIndex(), std::make_pair(segment, slotId)});
            }
        }

        std::set<int> usedChannelIndex;
        for (int index(0); index < segMap.size(); index++) {
            if (0 == usedChannelIndex.count(index)) {
                std::set<pair<int, int>> usedSeg;
                usedSeg.insert(segMap[index].second);
                PinML testPins(measPins[segMap[index].first]);
                PinML testRefPins(refPins[segMap[index].first]);
                usedChannelIndex.insert(index);
                // find channels in other segments
                for (int channelIter(index + 1); channelIter < segMap.size(); channelIter++) {
                    if (0 == usedSeg.count(segMap[channelIter].second) && 0 == usedChannelIndex.count(channelIter)) {
                        usedSeg.insert(segMap[channelIter].second);
                        testPins += measPins[segMap[channelIter].first];
                        testRefPins += refPins[segMap[channelIter].first];
                        usedChannelIndex.insert(channelIter);
                    }
                }
                const unsigned& numTestPins(testPins.GetNumPins());

                // Force values for pins
                const PinML forcePins(testPins + testRefPins);
                const int   numForcePins(forcePins.GetNumPins());

                VERBOSE(VI.SetBandwidth(testPins, 40e3));
                VERBOSE(VI.ForceV(forcePins, force0V, fvRng));
                // connect cal resistor for MI
                if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }
                BREAKPOINT("AfterConnectResistor", "FvMivdiffTrigger test after connecting cal resistors", 1);

                const FloatM1D forceVM1D(numForcePins, preForce);
                const FloatM1D fvRngM1D(numForcePins, fvRng);
                const FloatM1D miRngM1D(numForcePins, miRng);
                const FloatM1D clampMaxM1D(numForcePins, clampMax);
                const FloatM1D clampMinM1D(numForcePins, clampMin);
                VERBOSE(VI.Force(forcePins, VI_FORCE_V, forceVM1D, fvRngM1D, miRngM1D, clampMaxM1D, clampMinM1D, UTL_VOID));
                FloatM1D expWaveformDataM1D;
                setupWaveform(forcePins, test, fvRng, expWaveformDataM1D);

                VERBOSE(VI.SetMeasureVRange(testPins, testRefPins, mvdRng));  // need to set the MVD range prior to arming the waveform to avoid FCM Page Errors
                VERBOSE(VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure));
                VERBOSE(VI.ConnectSourceTrigger(forcePins, trigType, syncRefSource));
                VERBOSE(VI.SelectWaveform(test.wfName, forcePins));
                VERBOSE(VI.PrepareWaveform());

                VERBOSE(VI.Gate(forcePins, VI_GATE_ON));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for preForce to stabilize before awg start

                VERBOSE(VI.StartMeasureDiff(testPins, testRefPins, testingMeasureType, testingMeasureMode, mvdRng, numSamples, measDelay, numAvg));
                VERBOSE(VI.StartWaveform(forcePins));
                VERBOSE(TIME.Wait(Fv_Meas_Delay_us * 1.0e-6)); // give time for awg to start and stabilize before triggering measure

                // Generate trigger
                VERBOSE(VI.SetTimeout(GetAcqTime(numVISamples, numAvg, measDelay, false)));
                TriggerGenerator trigGen(trigPinMeasure, trigPinSource, numSamples, STEP_TRIG_INTERVAL, syncRefMeasure, syncRefSource, VI100_MIN_MEASURE_DELAY_MVD * 2 * numAvg); // source trigger delay: gives time for each measure sample to be complete before each source sample. considering MI and MVD are done in sequence.
                trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur

                // Check for the register setup of trigger lines
                IntM1D syncRefMeasureLineM1D(testPins.GetNumPins(), 0);
                UTL_GetSyncRefDestinationLine(syncRefMeasure, testPins, syncRefMeasureLineM1D);
                VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, DIG_CSR_TR, DIG_CSR_TR_OFFSET, syncRefMeasureLineM1D));
                IntM1D syncRefSourceLineM1D(numForcePins, 0);
                UTL_GetSyncRefDestinationLine(syncRefSource, forcePins, syncRefSourceLineM1D);
                VERBOSE_CHECK(checkRegister(forcePins, AWG_CSR_REG_NAME, AWG_CSR, AWG_CSR_TR, AWG_CSR_TR_OFFSET, syncRefSourceLineM1D));

                FloatM1D expDataM1D(numVISamples, invalidMeasureValue);
                for (unsigned i(0); i < numSamples; i++) {
                    unsigned index(i % test.wfSampCnt);
                    FloatM expIValue(expWaveformDataM1D[index] / resistor);
                    expDataM1D.SetValue(i * 2, 0);
                    expDataM1D.SetValue(i * 2 + 1, expIValue);
                }
                FloatM2D expResultM2D(GetExpMeasureSamples(testPins, numVISamples, VI100CaptureMemory::DataVector(numTestPins, expDataM1D), invalidMeasureValue));
                FloatM2D toleranceM2D(expResultM2D * Meas_Precision);
                for (unsigned i(0); i < numTestPins; i++) {
                    for (unsigned j(0); j < numVISamples; j+=2) {
                        toleranceM2D.SetValue(i, j, Meas_Precision);
                    }
                }
                FloatM2D actVISamplesM2D(numTestPins, numVISamples, invalidMeasureValue);
                VERBOSE(VI.ReadMeasureSamples(testPins, actVISamplesM2D, isSimMode ? expResultM2D : static_cast<FloatM2D>(UTL_VOID)));
                VERBOSE_CHECK(checkClose(testPins, expResultM2D, actVISamplesM2D, toleranceM2D));

                VERBOSE(VI.StopWaveform(forcePins));
                VERBOSE(VI.ClearMeasurements(testPins));
                VERBOSE(VI.DeleteWaveform(test.wfName));
                VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigType));
                VERBOSE(VI.DisconnectSourceTrigger(forcePins, trigType));
                // Gate off (also ForceV = 0), after all test checks to make sure they are checked in the same condition
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                VERBOSE(GateOff(forcePins, VI_GATE_OFF_LOZ, Fv_Meas_Delay_us));
#else
                VERBOSE(GateOff(forcePins, VI_GATE_OFF_LOZ));
#endif
                if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }
                BREAKPOINT("AfterDisconnectResistor", "FvMivdiffTrigger test after disconnecting cal resistors", 1);

                // Restore the measure irange and iclamps. Since here it test one channel per sgement at a time, it might cause a power violation when tests another channel in the same bank. To avoid this, the measure irange and iclamps are set to default.
                VERBOSE(VI.Force(forcePins, VI_FORCE_V, force0V, force0V, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
            }
        }
    }

    subTestHeader("Restore defaults");
    {
        VI.ReadAlarms            (pins);
        VI.Gate                  (pins, VI_GATE_OFF_LOZ);
        VI.InitializeMeasure     (pins);
        VI.ClearMeasurements     (pins);
        VI.SetBandwidth          (pins, VI100_DEF_BANDWIDTH);
        VI.SetTimeout            (VI100_DEF_TIMEOUT);
        VI.SetInvalidMeasureValue(pins, VI100_DEF_INVALID_MEASURE_VALUE);
        VI.SetAccuracy           (pins, VI100_DEF_ACCURACY_MODE);
        VI.Force                 (pins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
        VI.Force                 (pins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
        VI.SetMeasureVRange      (pins, VI100_DEF_MEASURE_VRANGE);
        VI.SetRailsV             (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails  (pins);
        SetActiveAdapterboard("AdapterBoard_vi100_nongang");
    }

}

//------------------------------------------------------------------------------
// Restore high voltage enable to the status before SW override.
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Reset Act_Settle
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    unsigned ActSettleReset_us(40);
    ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleReset_us);
    VERBOSE_CHECK(checkRegister(pgAll.GetAll(), ACT_SETTLE_REG_NAME, ACT_SETTLE, ACT_SETTLE_VAL, ACT_SETTLE_VAL_OFFSET, ACT_SETTLE_VAL_RESET));
#endif

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    LTXC::VI100_SUP_LIB::disableCalBypass();

    // reset LB_PRESENT
    VI100_CommonUtil::LbPresentReset(vi100Rsrcs);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE);
        }
    }
#endif
}
