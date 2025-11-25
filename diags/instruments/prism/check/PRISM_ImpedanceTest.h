/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Sukhjot Bassi
// Module : PRISM_ImpedanceTest.h
// Created: 01/24/2019
// Purpose: Uses internal loopback to force a DC voltage into the Dig through
// different impedance selections.
//
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// ---------------------------------------------------------------------------

class PRISM_ImpedanceTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
};

// ---------------------------------------------------------------------------
