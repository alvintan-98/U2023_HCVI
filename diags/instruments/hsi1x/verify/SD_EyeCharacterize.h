#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2019 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_EyeCharacterize.h
// Created: July 1, 2019
// Description:
//             Definition for SD_EyeCharacterize functions.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// Data Bus Test
class SD_EyeCharacterize : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    LTXC::DCVAPI::DiagStatus testLVDSPerBoard(const utl_IPinML& iPins, int start_relay_state, int end_relay_state);
};
