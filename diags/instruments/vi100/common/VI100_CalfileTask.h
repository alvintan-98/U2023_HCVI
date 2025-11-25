#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021-2021 by Cohu, Inc.                                  //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_CalfileTask.h
// Description:
//             Class definition for Calfile Utilities. These will be run as
//             mandatory tasks.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------

// Load default calibration. This is called at the beginning of the Checker
// flow
class VI100_LoadDefaultCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------

// Load real calibration. This is called at the beginning of the Calibration
// flow and the beginning of the verify flow
class VI100_LoadCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------

// Save Calibration. This is called at the end of the Calibration flow
class VI100_SaveCal : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// ---------------------------------------------------------------------------

