#pragma once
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
// Author: Adel Sawaya
// Module: GX1_Manual_DriveAlign_Vfy.h
// Created: May 15, 2014
// Description:
//		Class definition for manual verification of Drive Alignment using a scope.
//		This is used for debug purposes only. 
//		It is in engineering mode.
// History:
//		2014/05/15  Created
//		2014/06/17  Sam Kirk - renamed from "GX1_UserPat" to allow for the Compare Alignment counterpart
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

class GX1_Manual_DriveAlign_Vfy : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML& Pins);
};

