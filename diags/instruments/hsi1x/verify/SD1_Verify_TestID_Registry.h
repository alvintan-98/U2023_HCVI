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
// Module: PD1_Verify_TestID_Registry.h
// Created: March 14, 2017
// Description:
//             TestIDs for SD1 verification.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry SD1_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                     First           Last
// ---------------------------------------         ------          ------
// ---------------------------------------         ------          ------
   { "Internal TX RX Loopback Vrf",                100000000,      110000000 },
   { "External TX RX Loopback Vrf",                110000000,      120000000 },
   { "PPMU DUT IO Connect Vrf",                    190000000,      200000000 },
   { "HSI1x Eye Opening Vrf",                      200000000,      205000000 },
   { "HSI2x Eye Opening Vrf",                      205000000,      210000000 },
   { "Common Mode Vrf",                            210000000,      220000000 },
   { "Swing Vrf",                                  220000000,      230000000 },
   { "Vod Vrf",                                    230000000,      240000000 },
   { "Connection Vrf",                             590000000,      600000000 },
   { "PPMU Resistor Vrf",                          600000000,      610000000 },
   { "PPMU DAC Overlap Vrf",                       610000000,      620000000 },
   { "PPMU Voltage Force Vrf",                     620000000,      630000000 },
   { "PPMU ADC Vrf",                               630000000,      640000000 },
   { "PPMU MV Vrf",                                640000000,      650000000 },
   { "PPMU Current Force Range A Vrf",             650000000,      660000000 },
   { "PPMU Current Force Range B Vrf",             660000000,      670000000 },
   { "PPMU Current Force Range C Vrf",             670000000,      680000000 },
   { "PPMU Current Force Range D Vrf",             680000000,      690000000 },
   { "PPMU Current Force Range E Vrf",             690000000,      700000000 },
   { "PPMU Current Measure Range A Vrf",           700000000,      710000000 },
   { "PPMU Current Measure Range B Vrf",           710000000,      720000000 },
   { "PPMU Current Measure Range C Vrf",           720000000,      730000000 },
   { "PPMU Current Measure Range D Vrf",           730000000,      740000000 },
   { "PPMU Current Measure Range E Vrf",           740000000,      750000000 },
   { "PPMU Voltage Clamp Vrf",                     750000000,      760000000 },
   { "PPMU Current Force Measure Range A Vrf",     760000000,      770000000 },
   { "PPMU Current Force Measure Range B Vrf",     770000000,      780000000 },
   { "PPMU Current Force Measure Range B MinV Vrf",780000000,      790000000 },
   { "Common Mode CPHY PostCal Vrf",               850000000,      860000000 },
   { "Common Mode Diff PostCal Vrf",               860000000,      870000000 },
   { "Swing CPHY PostCal Vrf",                     870000000,      880000000 },
   { "HSI2x Eye Opening Characterize",             960000000,      990000000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
