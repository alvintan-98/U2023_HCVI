
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2013 by LTX-Credence, Milpitas, California.                         //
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
// Module: Phx_Digital_Lib.cpp
// Created: Jan 17, 2013
// Description:
//             Phx digital code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//            2013/1/17  -Asawaya- Created.
//
//////////////////////////////////////////////////////////////////////////////////////


#include "phx_digitalS2SCal.h"

using namespace LTXC;
using namespace DCVAPI;

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

   taskFactory.Register<phx_digitalS2SCal>("phx_digitalS2SCal");
   taskFactory.Register<phx_digitalS2SStartupDelay>("phx_digitalS2SStartupDelay");

   return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
   return true;
}
