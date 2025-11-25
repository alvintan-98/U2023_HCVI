#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_UpdateCalData.h
// Created: January 17, 2018
// Description:
//             Definition for SD1_UpdateCalData 
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// Data Bus Test
class SD1_UpdateCalDate : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

class SD1_CalValidityChk : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};
