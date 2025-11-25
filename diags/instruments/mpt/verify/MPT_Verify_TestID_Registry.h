///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of         //
//                   The United States.                                  //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author     : Ming Fu
// Module     : MPT_Verify_TestID_Registry.h
// Created    : 01/08.2013
// Description: TestIDs for MPT verify.
//
// History    : 01/08/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry MPT_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                                  First              Last
// ---------------------------------                          ---------          ---------
   { "PatLB: Setup",                                100000000,      101000000 },
   { "PatLB: Cleanup",                              101000000,      102000000 },
   { "PatLB: All 0",                                102000000,      103000000 },
   { "PatLB: All 1",                                103000000,      104000000 },
   { "PatLB: Walking 0",                            104000000,      105000000 },
   { "PatLB: Walking 1",                            105000000,      106000000 }, 
   { "PatLB: Walking 10 Short",                     106000000,      107000000 },
   { "PatLB: Walking 10 Long",                      107000000,      108000000 },   
   { "PatLB: Toggle",                               108000000,      109000000 },
   { "PatLB: Loader using Auxiliary Memory",        109000000,      110000000 },
   { "PatLB: Loader using Sodimm Memory",           110000000,      111000000 },

   { "PatNoLB: Setup",                              120000000,      121000000 },
   { "PatNoLB: Cleanup",                            121000000,      122000000 },   
   { "PatNoLB: All 0",                              122000000,      123000000 },
   { "PatNoLB: All 1",                              123000000,      124000000 },
   { "PatNoLB: Walking 0",                          124000000,      125000000 },
   { "PatNoLB: Walking 1",                          125000000,      126000000 }, 
   { "PatNoLB: Toggle",                             126000000,      127000000 },
   { "PatNoLB: User-specified Diagnostic Pattern Vrf",   127000000,      128000000 },
   { "PatNoLB: User-spec Pattern Without Cleanup Vrf",   128000000,      129000000 },
   { "PatNoLB: Send Pattern Start Event Vrf",            129000000,      130000000 },
   { "PatNoLB: User-spec Pattern at 193 Periods Vrf",    130000000,      131000000 },
   { "PatNoLB: User-spec Pattern with Timing Block Vrf", 131000000,      132000000 },
   { "PatNoLB: User-spec Pat with Variable Timing Vrf",  132000000,      133000000 },
   { "PSM5 MP1 Pattern Vrf",                             133000000,      134000000 },

   { "FwVrf: Min and Max Period",                   160000000,      161000000 },
   { "FwVrf: Min and Max Repeat",                   161000000,      162000000 },
   { "FwVrf: Min and Max Loop",                     162000000,      163000000 },
   { "FwVrf: Back-to-Back Loops",                   163000000,      164000000 },
   { "FwVrf: Back-to-Back Jumps",                   164000000,      165000000 },
   { "FwVrf: SDR and DDR",                          165000000,      166000000 },
   { "FwVrf: IOS Mask",                             166000000,      167000000 },
   { "FwVrf: Halt Fail",                            167000000,      168000000 },
   { "FwVrf: Nested Loops",                         168000000,      169000000 },
   { "FwVrf: T0 Offset",                            169000000,      170000000 },   
   { "FwVrf: Match Loop",                           170000000,      171000000 },
   { "FwVrf: Pin State Test",                       171000000,      172000000 },
   { "FwVrf: Pin Mode Test",                        172000000,      173000000 },
   { "FwVrf: Halt",                                 173000000,      174000000 },
   { "FwVrf: Halt on Count",                        174000000,      175000000 },
   { "FwVrf: Keep Alive",                           175000000,      176000000 },
   { "FwVrf: DCM Capture Map",                      176000000,      177000000 },
   { "FwVrf: Match Loop with Halt on Global Fail",  177000000,      178000000 },
   { "FwVrf: Setup",                                178000000,      179000000 },
   { "FwVrf: Cleanup",                              179000000,      180000000 },  

   { "ADC Range A Vrf",                  	    260000000,      270000000 },
   { "ADC Range B Vrf",                  	    270000000,      280000000 },
   { "Resistor Vrf",                		    280000000,      290000000 },
   { "PPMU Voltage Force Vrf",                      300000000,      310000000 },
   { "PPMU Voltage Measure Vrf",                    310000000,      320000000 },
   { "PPMU Current Force Range A Vrf",              320000000,      322000000 },
   { "PPMU Current Force Range B Vrf",              322000000,      324000000 },
   { "PPMU Current Force Range C Vrf",              324000000,      326000000 },
   { "PPMU Current Force Range D Vrf",              326000000,      328000000 },
   { "PPMU Current Force Range E Vrf",              328000000,      330000000 },
   { "PPMU Current Measure Range A Vrf",            340000000,      342000000 },
   { "PPMU Current Measure Range B Vrf",            342000000,      344000000 },
   { "PPMU Current Measure Range C Vrf",            344000000,      346000000 },
   { "PPMU Current Measure Range D Vrf",            346000000,      348000000 },
   { "PPMU Current Measure Range E Vrf",            348000000,      350000000 },
   { "PPMU Voltage Clamp Vrf",             	    350000000,      360000000 },
   { "PPMU Current Clamp Range A Vrf",              360000000,      362000000 },
   { "PPMU Current Clamp Range B Vrf",              362000000,      364000000 },
   { "PPMU Current Clamp Range C Vrf",              364000000,      366000000 },
   { "PPMU Current Clamp Range D Vrf",              366000000,      368000000 },
   { "PPMU Current Clamp Range E Vrf",              368000000,      370000000 },
   { "BandGap Temperature Vrf",                     370000000,      372000000 },
   { "DAC Overlap Vrf",                             372000000,      374000000 },
   { "DVH Level Vrf",            		    400000000,      410000000 },
   { "DVL Level Vrf",          		  	    410000000,      420000000 },
   { "VTT Level Vrf",            		    420000000,      430000000 },
   { "TCAL Level Vrf",           		    430000000,      440000000 },
   { "Comparator Level Vrf",             	    440000000,      450000000 },
   { "Driver Output Impedance Vrf",                 450000000,      460000000 },
   { "Differential Comparator Vrf",                 490000000,      500000000 },

   { "PE Vernier Verify Using Ring Osc And MPAT",           700000000,      710000000 },
   { "PE Vernier Verify Using Ring Osc And Freq Counter",   710000000,      720000000 },
   { "PE Vernier Verify Using Ring Osc And Oscilloscope",   720000000,      730000000 },
   { "PE Vernier Verify Using Functional Pattern",          730000000,      740000000 },
   { "OTA Verify",                                          740000000,      760000000 },  //this is not a typo - added more test IDs for OTA
   { "EPA Compare Verify",                                  760000000,      770000000 },
   { "EPA Drive Verify",                                    770000000,      780000000 },

   { "TimingChar: Tx BitCell",                      900000000,      910000000 },
   { "TimingChar: Rx BitCell",                      910000000,      920000000 },
   { "Compare Timing Vrf",                          920000000,      930000000 },
   { "PogoResistance",                              930000000,      940000000 },
   { "Fixture Cal",                                 940000000,      950000000 },


//////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};
