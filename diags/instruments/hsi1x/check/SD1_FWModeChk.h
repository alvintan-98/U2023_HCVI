#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2022 by Cohu, Milpitas, California.                                 //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Cohu reserves all rights, title and interest with respect to copying,         //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_FWModeChk.h
// Description:
//   Changes the HSI2x firmware mode between RXTX and TX Only
//   
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"    // for DCVAPI

class SD1_FWModeChk : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};
