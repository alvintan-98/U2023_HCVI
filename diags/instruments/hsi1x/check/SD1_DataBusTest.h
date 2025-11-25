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
// Module: SD1_DatabusTest.h
// Created: March 14, 2017
// Description:
//             Definition for SD1 databus test functions.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// Data Bus Test
class SD1_DataBusTest : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};

    void TestJtagBus(const utl_IPinML& testPins);
    void TestSpiBus(const utl_IPinML& testPins);
};
