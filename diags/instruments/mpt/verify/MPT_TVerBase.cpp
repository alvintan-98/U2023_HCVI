//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_TVerBase.cpp
// Description:
//             Base class implementation for MPT instrument verification tasks.
//
//////////////////////////////////////////////////////////////////////////////////////
#include "MPT_TVerBase.h"
#include "UnisonIncludeDiag.h"
#include "include/utl_PinML.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

// These header files include various API's useful for diagnostics.



#include "phx_mp1/MP1Globals.h"



using namespace LTXC;  //for Core

using namespace LTXC::PHX_MP1::SEG1::PAT;

MPT_TVerBase::MPT_TVerBase()
{
   simMode = UTL::UTL_SYSTEMDIAG::IsSimulationMode();
}

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
unsigned int MPT_TVerBase::debugPrint()
{
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   if (debugEnable)
   {
//      printf("DEBUG_BITS = 0x%X\n", DEBUG_BITS);
      return(DEBUG_BITS);
   }
   return(0);
}


