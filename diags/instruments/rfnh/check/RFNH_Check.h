#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/


#include "rfnh_ck.h"
#include "include/dev/DcvTaskBase.h"
#include "include/shmem_struct.h"
 
class RFNH_Check : public LTXC::DCVAPI::DcvTaskBase
{
public:
	RFNH_Check() {};
	virtual ~RFNH_Check() {};

	virtual void InitParams(const utl_IPinML&);
	virtual void TaskSetup(const utl_IPinML&);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskCleanup(const utl_IPinML&);
	virtual void UpdateCharParams(const utl_IPinML&);
 };

 
