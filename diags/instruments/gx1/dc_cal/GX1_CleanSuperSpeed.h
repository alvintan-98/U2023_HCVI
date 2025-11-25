/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_CleanXuperSpeed.cpp
//
// Purpose: Clean up all super speed cal factors in the hardware.
//
// History:
//  08/24/2015
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI

class GX1_CleanSuperSpeed : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};
