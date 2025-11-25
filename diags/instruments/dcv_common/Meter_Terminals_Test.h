#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015 Xcerra Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Xcerra  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Xcerra  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////
//
// Description:
//    Definition of classes for meter front/rear terminals check.
//
// History:
//    2015/09/30  B. White    Created
//    yyyy/mm/dd  Name        ...
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class Meter_Terminals_Test : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(utl_IPinML const &pinsToTest);
	virtual void TaskSetup(utl_IPinML const &) {}
	virtual void TaskCleanup(utl_IPinML const &) {}
};

