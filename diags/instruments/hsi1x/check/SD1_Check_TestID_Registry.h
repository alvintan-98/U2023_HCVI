//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PD1_Check_TestID_Registry.h
// Created: March 14, 2017
// Description:
//     TestIDs for SD1 checker.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry SD1_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                     First           Last
// ---------------------------------------         ------          ------
// ---------------------------------------         ------          ------
   { "Board ID Chk",                               100000000,      105000000 },
   { "Set Firmware Mode",                          105000000,      110000000 },
   { "Baseboard Temperature Chk",                  110000000,      120000000 },
   { "Module Temperature Chk",                     120000000,      130000000 },
   { "Baseboard Power Chk",                        130000000,      135000000 },
   { "PMU Board Power Chk",                        135000000,      140000000 },
   { "Module Power Chk",                           140000000,      145000000 },
   { "SERDES Module Power Chk",                    145000000,      150000000 },
   { "Event Bus Chk",                              150000000,      160000000 },
   { "Register Chk",                               160000000,      170000000 },
   { "Data Bus Chk",                               170000000,      180000000 },
   { "Internal Trigger Lines Chk",                 180000000,      190000000 },
   { "Internal Loopback Chk",                      190000000,      200000000 },
   { "Connection Chk",                             200000000,      210000000 },
   { "Common Mode Chk",                            210000000,      220000000 },
   { "Swing Chk",                                  220000000,      230000000 },
   { "Vod Chk",                                    230000000,      240000000 },
   { "PPMU DUT IO Connect Chk",                    390000000,      400000000 },
   { "DUT IO Chk",                                 400000000,      410000000 },
   { "HSI1x Eye Opening Chk",                      410000000,      415000000 },
   { "HSI2x Eye Opening Chk",                      415000000,      420000000 },
   { "Jitter Chk",                                 420000000,      430000000 },
   { "CDR Chk",                                    430000000,      431000000 },
   { "Update Calibration Date",                    431000000,      432000000 },
   { "Validity of Cal Data Chk",                   432000000,      432500000 },
   { "TCal Validity Chk",                          432500000,      433000000 },

   { "Data Rate 12.8 Gbps Chk (Type A Finger)",    433000000,      440000000 },
   { "Tx Skew Cal TX Only",                        450000000,      455000000 },
   { "Tx Skew Vrf TX Only",                        455000000,      460000000 },
   { "Tx Skew Cal Init TX Only",                   460000000,      465000000 },
   { "Data Rate 12.8 Gbps Chk (Type B Finger)",    500000000,      510000000 },
   { "Tx Skew Chk",                                510000000,      515000000 },
   { "Tx Skew Cal",                                515000000,      520000000 },
   { "Tx Skew Vrf",                                520000000,      530000000 },
   { "Tx Skew Cal Init",                           530000000,      540000000 },
   { "Speed Grade vs Board Rev Chk",               540000000,      541000000 },
   { "Restore Tx Skew Cal from Calfile",           541000000,      542000000 },

   { "Pmu Internal Voltages Chk",                  550000000,      551000000 },
   { "Pmu Temperature Chk",                        551000000,      552000000 },
   { "Rref Chk",                                   570000000,      580000000 },
   { "EF Switch Chk",                              580000000,      590000000 },
   { "Debug Monitor Chk",                          590000000,      600000000 },
   { "PPMU ADC MV DGS Chk",                        600000000,      610000000 },
   { "PPMU Rref Vlow Chk",                         610000000,      620000000 },
   { "PPMU Voltage Force Chk",                     620000000,      630000000 },
   { "PPMU Voltage Measure Chk",                   630000000,      640000000 },
   { "PPMU Current Force Measure Range A Chk",     640000000,      641000000 },
   { "PPMU Current Force Measure Range B Chk",     641000000,      642000000 },
   { "PPMU Current Force Measure Range C Chk",     642000000,      643000000 },
   { "PPMU Current Force Measure Range D Chk",     643000000,      644000000 },
   { "PPMU Current Force Measure Range E Chk",     644000000,      645000000 },
   { "PPMU Voltage Clamp Chk",                     650000000,      660000000 },
   { "PPMU Current Clamp Range A Chk",             660000000,      661000000 },
   { "PPMU Current Clamp Range B Chk",             661000000,      662000000 },
   { "PPMU Current Clamp Range C Chk",             662000000,      663000000 },
   { "PPMU Current Clamp Range D Chk",             663000000,      664000000 },
   { "PPMU Current Clamp Range E Chk",             664000000,      665000000 },

   { "Basic Test Startup",                         800000000,      810000000 },
   { "Basic Test Cleanup",                         810000000,      820000000 },
   { "Cleanup",                                    820000000,      830000000 },

   { "Common Mode Diff PreCal Chk",                900000000,      910000000 },
   { "Swing CPHY PreCal Chk",                      910000000,      920000000 },
   { "Common Mode CPHY PreCal Chk",                920000000,      930000000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};

const int TEST_ID_SLOT_INC = 100000;
