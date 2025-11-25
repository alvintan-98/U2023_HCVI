#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_CalfileTask.h
// Created: 10/03/2017
// Description:
//             Class definition for Calfile Utilities. These will be run as 
//             mandatory tasks.
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// Load default calibration. This is called at the beginning of the Checker flow
class AT1x_LoadDefaultCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};


// Load real calibration. This is called at the beginning of the Calibration flow and the beginning of the verify flow
class AT1x_LoadCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Load default timing calibration. This is called at the beginning of the Calibration flow
class AT1x_LoadDefaultTimingCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Load default path resistance. This is called at the beginning of the Calibration flow
class AT1x_LoadDefaultPathResistance : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Save Calibration. This is called at the end of the Calibration flow
class AT1x_SaveCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};
