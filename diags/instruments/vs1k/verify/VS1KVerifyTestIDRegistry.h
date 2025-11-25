#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Henry Benson
// Module: VS1KVerifyTestIDRegistry.h
// Created: Sept 10, 2012
// Description:
//             Implementation of test ids for VS1K verification
//
//////////////////////////////////////////////////////////////////////////////////////
//


#include <diagRegistryClass.hxx>

static DiagRegistry VS1K_vrf_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                         First           Last+1
    // ------------------------------------------          -----           ------
    { "Force Voltage Vrf",                                 100000000,      110000000 },
    { "Measure Voltage Vrf",                               110000000,      120000000 },
    { "Measure Current Vrf",                               120000000,      130000000 },

   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

