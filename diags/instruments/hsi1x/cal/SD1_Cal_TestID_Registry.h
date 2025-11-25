
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_Cal_TestID_Registry.h
// Created: September 14, 2018
// Description:
//             TestIDs for HSI calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry SD1_cal_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                               First           Last
// ---------------------------------------                   ------          ------
// ---------------------------------------                   ------          ------
   { "Save Calfile",                                        100000000,      110000000 },
   { "Common Mode Cal",                                     210000000,      220000000 },
   { "Swing Cal",                                           220000000,      230000000 },
   { "Vod Cal",                                             230000000,      240000000 },
   { "Common Mode CPHY Cal",                                240000000,      250000000 },
   { "Swing CPHY PreCal",                                   250000000,      260000000 },
   { "Common Mode CPHY PreCal",                             260000000,      270000000 },
   { "Common Mode Diff Cal",                                270000000,      280000000 },
   { "Swing CPHY Cal",                                      280000000,      290000000 },
   { "PPMU Resistor Cal",                                   600000000,      610000000 },
   { "PPMU DAC Overlap Cal",                                610000000,      620000000 },
   { "PPMU Voltage Force PreCal",                           620000000,      621000000 },
   { "PPMU Voltage Force Cal",                              621000000,      630000000 },
   { "PPMU ADC Cal",                                        630000000,      640000000 },
   { "PPMU MV Cal",                                         640000000,      650000000 },
   { "PPMU Voltage Clamp PreCal",                           650000000,      651000000 },
   { "PPMU Voltage Clamp Cal",                              651000000,      660000000 },
   { "PPMU Current Force Range A PreCal",                   660000000,      661000000 },
   { "PPMU Current Force Range A Cal",                      661000000,      670000000 },
   { "PPMU Current Force Range B PreCal",                   670000000,      671000000 },
   { "PPMU Current Force Range B Cal",                      671000000,      680000000 },
   { "PPMU Current Force Range C PreCal",                   680000000,      681000000 },
   { "PPMU Current Force Range C Cal",                      681000000,      690000000 },
   { "PPMU Current Force Range D PreCal",                   690000000,      691000000 },
   { "PPMU Current Force Range D Cal",                      691000000,      700000000 },
   { "PPMU Current Force Range E PreCal",                   700000000,      711000000 },
   { "PPMU Current Force Range E Cal",                      711000000,      720000000 },
   { "PPMU Current Measure Range A PreCal",                 720000000,      721000000 },
   { "PPMU Current Measure Range A Cal",                    721000000,      730000000 },
   { "PPMU Current Measure Range B PreCal",                 730000000,      731000000 },
   { "PPMU Current Measure Range B Cal",                    731000000,      740000000 },
   { "PPMU Current Measure Range C PreCal",                 740000000,      741000000 },
   { "PPMU Current Measure Range C Cal",                    741000000,      750000000 },
   { "PPMU Current Measure Range D PreCal",                 750000000,      751000000 },
   { "PPMU Current Measure Range D Cal",                    751000000,      760000000 },
   { "PPMU Current Measure Range E PreCal",                 760000000,      761000000 },
   { "PPMU Current Measure Range E Cal",                    761000000,      770000000 },
   { "Restore Cal from MBD EEPROM to PGEN EEPROM",          770000000,      771000000 },
   { "Default Cal in MBD EEPROM",                           771000000,      772000000 },
   { "Load Cal from File to MBD EEPROM",                    772000000,      773000000 },
   { "Save Cal from MBD EEPROM to File",                    773000000,      774000000 },
   { "Restore Cal from MBD EEPROM to PGEN EEPROM TX Only",  774000000,      775000000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
