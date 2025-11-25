///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2014-2015 by LTX-Credence, Milpitas, California.         //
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
// Author     : Anthony Thongkham
// Module     : PD1_Verify_TestID_Registry.h
// Created    : 11/05/2014
// Description: TestIDs for PD verify.
//
// History    : 11/05/2014  Anthony T. Created.
//
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry PD_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                                  First              Last
// ---------------------------------                          ---------          ---------
   { "Continuity DAC Vrf",                                    100000000,         110000000 },
   { "Leakage DAC Vrf",                                       110000000,         115000000 },
   { "High Voltage DAC Vrf",                                  115000000,         120000000 },
   { "Continuity DAC Linearity Vrf",                          120000000,         130000000 },
   { "Leakage DAC Linearity Vrf",                             130000000,         135000000 },
   { "High Voltage DAC Linearity Vrf",                        135000000,         140000000 },
   { "ADC Vrf",                                               140000000,         143000000 },
   { "High Voltage ADC Vrf",                                  143000000,         146000000 },
   { "High Voltage DAC User Path Vrf",                        146000000,         150000000 },
   { "ADC Linearity Vrf",                                     150000000,         160000000 },
   { "High Voltage ADC Linearity Vrf",                        160000000,         170000000 },
   { "High Voltage DAC User Path Linearity Vrf",              170000000,         180000000 },
   { "ADC Error Vrf",                                         180000000,         190000000 },
   { "High Voltage ADC Error Vrf",                            190000000,         200000000 },
   { "ADC Error Linearity Vrf",                               200000000,         210000000 },
   { "High Voltage ADC Error Linearity Vrf",                  210000000,         220000000 },
   { "Leakage and Continuity DAC Vrf",                        220000000,         230000000 },

//////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};
