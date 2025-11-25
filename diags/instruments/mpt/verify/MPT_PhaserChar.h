//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_TimingChar.h
// Description:
//             Class defintion for MPT phaser characterization.
//
// History:
///           2015/05/11  Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "cal/MPT_TCalBase.h"

class MPT_PhaserChar : public MPT_TCalBase
{
 public:
    MPT_PhaserChar();
    virtual ~MPT_PhaserChar() {};
  
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
 
    void initTest();

};
