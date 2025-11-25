////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Peter Reiter
// Module: WriteDutBus.cxx
// Created: September
// Description:
//         Calls testscape functions
//
// History:
//            09-12-05 par Created
//
//
////////////////////////////////////////////////////////////////////////////////////

// This file exists in its own subdirectory to have a place to call testscape
// functions. Testscape code has make warnings in it that they refuse to correct
// so we need to call their code from special subdirectories so that we can selectively
// turn off the warning messages.

#include "IDriver.h"

void EVc_WriteDutBusRegister (unsigned int offset, unsigned int data)
{
    StiIDriver::WriteDutBusRegister((UINT)offset, (STEPREG)data);
}
