///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2012 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The     //
//                   United States.                                      //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author: Ming Fu
// Module: MPT_Common_TestID_Registry.h
// Created: 12/17/2012
// Description:
//             TestIDs for MPT checker.
//
// History:
//            12/17/2012  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#pragma once

#if !defined (CLASSDIAGREGISTRY_HXX)
#include <diagRegistryClass.hxx>
#endif

static DiagRegistry MPT_cmn_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "PeFaultCheck",                           1000000,        1100000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator:if expand("%") == ""|browse confirm w|else|confirm w|endif

};
