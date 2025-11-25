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
// Author: Adel Sawaya
// Module: phx_digital_TestID_Registry.h
// Created: Dec 15, 2012
//
//
//////////////////////////////////////////////////////////////////////////////////////
//
#pragma once 

#if !defined (CLASSDIAGREGISTRY_HXX)
#include <diagRegistryClass.hxx>
#endif

static DiagRegistry phx_digital_Registry[]
= {
   //////////////////////////////////////////////////////////////////////////
   { "Digital Slot2Slot Cal",                                100000000,       110000000 },
   { "Digital Slot2Slot Vrf",                                110000000,       120000000 },
   { "Mixed Digital Startup Delay Char",                     120000000,       130000000 },
  //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

const int TEST_ID_SLOT_INC = 100000;

