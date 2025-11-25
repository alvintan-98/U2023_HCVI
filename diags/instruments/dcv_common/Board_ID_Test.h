/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#pragma once

//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//   Class definition for Board ID Test
//
// History:
//   2015/10/19  B. White       created
//   YYYY/MM/DD  
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


using namespace LTXC;

class Board_ID_Test : public LTXC::DCVAPI::DcvTaskBase
{
public:
   virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML &pins);
   virtual void TaskSetup(const utl_IPinML& iPins) {};
   virtual void TaskCleanup(const utl_IPinML &) {};
};

