#pragma once

//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2016 by Xcerra, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PecFxVco.hxx
// Description: Include file for PEC VCO adjustment function.
//
//////////////////////////////////////////////////////////////////////////////////////
#include "evx_typedefs.hxx"

enum EVc_VCO_Type
{
   VCO_CT,
   VCO_Pin
};

int32 CalVCO(int32 vcotype, int32 inchan);
