/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Lew Mullen
// Module : SDU_DCV_Lib.cpp
// Created: 04/18/2013
// Description:
//		OnLibraryLoad registers tasks which are derived from DcvTaskBase.
//		OnLibraryUnload (optional) not implemented.
//
// History:
//	20130418 Lew Mullen
//
///////////////////////////////////////////////////////////////////////////

#include "SDU_PowerMonitor.h"

extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
	taskFactory.Register<SDU_PowerMonitorTest>("SDU_PowerMonitorTest");
	return true;
}
