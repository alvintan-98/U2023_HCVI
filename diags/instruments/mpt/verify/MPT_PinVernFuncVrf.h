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
// Description:
//             Class defintion for MPT pin vernier verification using a loop-back card
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once
#include "instruments/mpt/cal/MPT_TCalBase.h"


class MPT_PinVernFuncVrf : public MPT_TCalBase
{
 public:
    MPT_PinVernFuncVrf();
    virtual ~MPT_PinVernFuncVrf() {};

    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML& iPins);
    virtual void TaskCleanup(const utl_IPinML& iPins);
};
