
/*************************************************************************\
* (c) Copyright 2021-, Cohu, Inc.                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Cheng Tao Yu
// Module : VI100_ResistorCal.h
// Created: 04/20/2021
// Purpose: For VI100 resistor calibration
//
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvApiMeter.h"

// ---------------------------------------------------------------------------

class VI100_ResistorCal : public LTXC::DCVAPI::DcvTaskBase
{
public:                  
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};   
    virtual void TaskCleanup(const utl_IPinML&);	    
};
