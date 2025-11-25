//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014-2015 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony T.
// Module: PD1_Check_TestID_Registry.h
// Created: October 13, 2013
// Description:
//             TestIDs for PD checker.
//
// History:
//            10/13/2014  Anthony T. Created.
//
//////////////////////////////////////////////////////////////////////////////////////
//
#pragma once

#if !defined (CLASSDIAGREGISTRY_HXX)
#include <diagRegistryClass.hxx>
#endif

//#if 0
static DiagRegistry PD_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                     First           Last
// ---------------------------------------         ------          ------
// ---------------------------------------         ------          ------
   { "Board ID Chk",                               100000000,      105000000 },
   { "PD Hardware Present Chk",                    105000000,      110000000 },
   { "Power Monitor Chk",                          110000000,      120000000 },
   { "Register Chk",                               120000000,      123000000 },
   { "PD DDR BIST Chk",                            123000000,      126000000 },
   { "PD DDR Memory Chk",                          126000000,      130000000 },
   { "Data Path Chk",                              130000000,      140000000 },
   { "Trigger Lines Chk",                          140000000,      145000000 },
   { "ADC Timeout Chk",                            145000000,      150000000 },
   { "Bus Access Chk",                             150000000,      160000000 },
   { "Capture Memory Chk",                         160000000,      170000000 },
   { "Continuity DAC Chk",                         170000000,      180000000 },
   { "Leakage DAC Chk",                            180000000,      185000000 },
   { "High Voltage DAC Chk",                       185000000,      190000000 },
   { "ADC Path Chk",                               190000000,      193000000 },
   { "High Voltage ADC Path Chk",                  193000000,      196000000 },
   { "High Sample Rate Chk",                       196000000,      200000000 },
   { "VClamp Diodes Chk",                          200000000,      203000000 },
   { "ADC Noise Chk",                              203000000,      206000000 },
   { "High Voltage ADC Noise Chk",                 206000000,      210000000 },
   { "DUT IO Chk",                                 210000000,      220000000 },

   { "Basic Test Startup",                         800000000,      810000000 },
   { "Basic Test Cleanup",                         810000000,      820000000 },


   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator:if expand("%") == ""|browse confirm w|else|confirm w|endif

};
//#endif

const int TEST_ID_SLOT_INC = 100000;
