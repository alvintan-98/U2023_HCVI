//******************************************************************************
//
//  Module : QTMU_Init.cxx
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for QTMU cal,
//  verify, or checker.
//
//  Created:  2008-04-03   B. White
//
//******************************************************************************

// History
//   11 May 2011 vkurkchi SPR 135014
//                        localRegistry moved to TestIDRegistry

// IMPORT LIBRARIES ************************************************************

#include "GOemTester.h"             // for CCV_STATE
#include "SetDcvDlog.h"             // for setDcvDlogPntrs()

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

// QTMU calibration & verify
// Reserve a wide range here; offsets are computed in the program
{ "QTMU DC Calibration",                                   0, 2100000000 },
{ "QTMU DC Calibration Verify",                            0, 2100000000 },

// QTMU Checker
    // From QTMU_DcvInitialization.cxx:
{   "qtmu_ck: DcvInitialization",                                        0,  1000000 },
    // From QTMU_BoardLevel_Tests.cxx:
{   "qtmu_ck: BoardLevel_Tests",                                   1000000, 10000000 },
{   "qtmu_ck: EEPROM test",                                        1000000,  2000000 },
{   "qtmu_ck: ID test",                                            2000000,  3000000 },
{   "qtmu_ck: Data bus test",                                      3000000,  7000000 },
{   "qtmu_ck: Temperature test",                                   7000000,  8000000 },
{   "qtmu_ck: Memory test",                                        9000000, 10000000 },
    // From QTMU_DC_Tests.cxx:
{   "qtmu_ck: DC_Tests",                                          10000000, 13000000 },
{   "qtmu_ck: Indirect path input impedance test",                10010000, 10020000 },
{   "qtmu_ck: 25V path input impedance test",                     10020000, 10030000 },
{   "qtmu_ck: 100V path input impedance test",                    10030000, 10040000 },
{   "qtmu_ck: Direct path input impedance test",                  10040000, 10100000 },
{   "qtmu_ck: Direct path open circuit termination test",         11000000, 11010000 },
{   "qtmu_ck: Indirect path open circuit termination test",       11010000, 11020000 },
{   "qtmu_ck: 25V path open circuit termination test",            11020000, 11030000 },
{   "qtmu_ck: 100V path open circuit termination test",           11030000, 12000000 },
{   "qtmu_ck: Direct path input protection clamp test",           12000000, 12010000 },
{   "qtmu_ck: Indirect path input protection clamp test",         12010000, 13000000 },
    // From QTMU_PathFunction_Tests.cxx:
{   "qtmu_ck: PathFunction_Tests",                                15000000, 18000000 },
{   "qtmu_ck: SelfTest LowV Buffer test",                         15000000, 15010000 },
{   "qtmu_ck: SelfTest HighV Buffer test",                        15010000, 15020000 },
{   "qtmu_ck: SelfTest HighI Relay test",                         15020000, 16000000 },
{   "qtmu_ck: Signal input Direct path function test",            16000000, 16100000 },
{   "qtmu_ck: Signal input Indirect path function test",          16100000, 16200000 },
{   "qtmu_ck: Signal input 25V path function test",               16200000, 16300000 },
{   "qtmu_ck: Signal input 100V path function test",              16300000, 17000000 },
{   "qtmu_ck: Trigger input Direct path function test",           17000000, 17100000 },
{   "qtmu_ck: Trigger input Indirect path function test",         17100000, 17200000 },
{   "qtmu_ck: Trigger input 25V path function test",              17200000, 17300000 },
{   "qtmu_ck: Trigger input 100V path function test",             17300000, 18000000 },
    // From QTMU_Measurement_Tests.cxx:
{   "qtmu_ck: Measurement_Tests",                                 30000000, 46000000 },
{   "qtmu_ck: Filter performance test",                           30000000, 31000000 },
{   "qtmu_ck: Fall time measurement test",                        32000000, 33000000 },
{   "qtmu_ck: Pulse width measurement test",                      33000000, 34000000 },
{   "qtmu_ck: Delay measurement test",                            34000000, 35000000 },
{   "qtmu_ck: Frequency measurement test",                        35000000, 36000000 },
{   "qtmu_ck: Period measurement test",                           36000000, 37000000 },
{   "qtmu_ck: Duty cycle measurement test",                       37000000, 38000000 },
{   "qtmu_ck: Streaming TED measurement test",                    38000000, 39000000 },
{   "qtmu_ck: Frequency measurement test in muxed mode",          39000000, 40000000 },
{   "qtmu_ck: Period measurement test in muxed mode",             40000000, 41000000 },
{   "qtmu_ck: Duty cycle measurement test in muxed mode",         41000000, 42000000 },
{   "qtmu_ck: Streaming TED measurement test in muxed mode",      42000000, 43000000 },
{   "qtmu_ck: Streaming TED measurement test in sync mode",       43000000, 44000000 },
{   "qtmu_ck: Start path ECL delay test",                         44000000, 45000000 },
{   "qtmu_ck: Stop path ECL delay test",                          45000000, 46000000 },
{   "qtmu_ck: Hysteresis measurement test",                       46000000, 47000000 },
{   "qtmu_ck: Trigger Function test",                             47000000, 48000000 },
    // From QTMP_Tests.cxx:
{   "qtmu_ck: QTMP Tests",                                        60000000, 63000000 },
{   "qtmu_ck: Burst Read Test",                                   60000000, 61000000 },
{   "qtmu_ck: Auto Retrigger Test",                               61000000, 62000000 },
{   "qtmu_ck: Event Skip Test",                                   62000000, 63000000 },
    // From QtmuDutIOTest.cpp:
{   "Qtmu DUT IO Test",                                           70000000, 72000000 },
    // From QTMU_Factory_Tests.cxx:
{   "qtmu_ck: PLL Test",                                          80000000, 81000000 },
{   "qtmu_ck: Bus Freq Test",                                     81000000, 82000000 },
{   "qtmu_ck: Bus Period Test",                                   82000000, 83000000 },
{   "qtmu_ck: Bus Rise Time Test",                                83000000, 84000000 },
{   "qtmu_ck: Bus Duty Cycle Test",                               84000000, 85000000 },
{   "qtmu_ck: TMU LED Test",                                      85000000, 86000000 },
{   "qtmu_ck: Freq Test Using Coarse Trigger Delay",              86000000, 87000000 },
{   "qtmu_ck: SelfTest High Voltage Leakage Test",                87000000, 88000000 },
{   "qtmu_ck: SelfTest High Current Leakage Test",                88000000, 89000000 },
{   "qtmu_ck: SelfTest High Voltage Test",                        89000000, 90000000 },
{   "qtmu_ck: SelfTest High Current Test",                        90000000, 91000000 },
{   "qtmu_ck: Delay Arm Test",                                    91000000, 92000000 },
{   "qtmu_ck: Level Shifting Test",                               92000000, 93000000 },
{   "qtmu_ck: Level Comparator Test",                             93000000, 94000000 },
{   "qtmu_ck: Trigger Comparator Test",                           94000000, 95000000 },
{   "qtmu_ck: 25V AC Compensation Test",                          95000000, 97000000 },
{   "qtmu_ck: 100V AC Compensation Test",                         97000000, 99000000 },


//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

//------------------------------------------------------------------------------

CCV_STATE QTMU_Init( void )
{
   setDcvDlogPntrs(localRegistry);

   return CCV_PASSED;
} // QTMU_Init */

