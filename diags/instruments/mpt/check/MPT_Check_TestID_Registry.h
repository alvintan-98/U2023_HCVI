//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: MPT_Check_TestID_Registry.h
// Created: September 10, 2012
// Description:
//             TestIDs for MPT checker.
//
// History:
//            2012/09/10  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////
//
#pragma once

#if !defined (CLASSDIAGREGISTRY_HXX)
#include <diagRegistryClass.hxx>
#endif

static DiagRegistry MPT_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                     First           Last
// ---------------------------------------         ------          ------
   { "Chip ID",                                    100000000,      110000000 },
   { "Temperature",                                110000000,      120000000 },  
   { "Power Monitor",                              120000000,      130000000 },
   { "Clock Register",                             130000000,      140000000 },
   { "XPAT Sodimm Bist",                           140000000,      150000000 },
   { "MPAT Sodimm Bist",                           150000000,      160000000 },  
   { "Serdes Connections",                         160000000,      170000000 },
   { "Alarm",                                      170000000,      180000000 },
   { "Alarm Cleanup",                              180000000,      190000000 },
   { "Trigger",                                    190000000,      200000000 },
   { "PE To MPAT Interface IO",                    200000000,      210000000 },  
   { "PE Interface IO Internal Loopback",          210000000,      220000000 },
   { "PE Interface IO DrivToComp Loopback",        220000000,      230000000 },
   { "Register",                                   230000000,      240000000 },
   { "XPAT Sodimm Memory",                         240000000,      250000000 },
   { "MPAT Sodimm Memory",                         250000000,      260000000 },
   { "MPAT Internal AUX Memory",                   260000000,      270000000 },
   { "MPAT Internal IOS Memory",                   270000000,      280000000 },  
   { "Clock Frequency",                            280000000,      290000000 },
   { "Drive To Compare Path",                      290000000,      300000000 },
   { "Dut IO",                                     300000000,      310000000 },
   { "CPLD To PE Connections",                     310000000,      320000000 },
   { "Differential Comparator",                    320000000,      330000000 },
   { "PE Internal Voltages",                       330000000,      340000000 },
   { "Bus Access",                                 340000000,      350000000 },

   { "ADC Range A Chk",                            500000000,      510000000 },
   { "ADC Range B Chk",                            510000000,      520000000 },
   { "Vref2 Chk",                                  520000000,      530000000 },
   { "Resistor Chk",                               530000000,      540000000 },
   { "PPMU Voltage Force Chk",                     540000000,      550000000 },
   { "PPMU Voltage Measure Chk",                   550000000,      560000000 },
   { "PPMU Current Force Measure Range A Chk",     560000000,      570000000 },
   { "PPMU Current Force Measure Range B Chk",     570000000,      580000000 },
   { "PPMU Current Force Measure Range C Chk",     580000000,      590000000 },
   { "PPMU Current Force Measure Range D Chk",     590000000,      600000000 },
   { "PPMU Current Force Measure Range E Chk",     600000000,      610000000 },
   { "PPMU Voltage Clamp Chk",                     610000000,      620000000 },
   { "PPMU Current Clamp Range A Chk",             620000000,      630000000 },
   { "PPMU Current Clamp Range B Chk",             630000000,      640000000 },
   { "PPMU Current Clamp Range C Chk",             640000000,      650000000 },
   { "PPMU Current Clamp Range D Chk",             650000000,      660000000 },
   { "PPMU Current Clamp Range E Chk",             660000000,      670000000 },
   { "DVH Level Chk",                              670000000,      680000000 },
   { "DVL Level Chk",                              680000000,      690000000 },
   { "VTT Level Chk",                              690000000,      700000000 },
   { "TCAL Level Chk",                             700000000,      710000000 },
   { "Comparator Level Chk",                       710000000,      720000000 },
   { "Clock Connection Chk",                       720000000,      730000000 },

   { "Phaser Span Chk",                            790000000,      800000000 },

   { "Basic Test Startup",                         800000000,      810000000 },
   { "Basic Test Cleanup",                         810000000,      820000000 },


   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator:if expand("%") == ""|browse confirm w|else|confirm w|endif

};

const int TEST_ID_SLOT_INC = 100000;
