
#pragma once

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2024- by LTX-Credence, Milpitas, California.             //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_HVAuthzdAndLBPresent.h
// Purpose: Class declarations for VI100_HVAuthzdAndLBPresent Check task
//
// History:
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"  // for DCVAPI

// ------------------------------------------------------------------------
//
class VI100_HVAuthzdAndLBPresent : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    bool HVAUTHZDTest(const utl_IPinML& iPins);
    bool LBPresentTest(const utl_IPinML& iPins);
};
