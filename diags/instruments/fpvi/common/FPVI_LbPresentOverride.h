#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2024 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : FPVI_LbPresentOverride.h
// Created: 04/10/2024
// Description:
//              Load Board Present Override
// History:
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// ---------------------------------------------------------------------------

class FPVI_LbPresentOverride : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        bool runtest(const utl_IPinML& iPins, bool lbPresentOverride);
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&) {};
};
