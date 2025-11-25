/****************************************************************************\
* (c) Copyright 2021, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

#pragma once

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_PCIeCableTest.h
//
// Purpose: Tests PCI Express cables from the Wdsp to the workstation. 
//
// History:
//          01/14/2021 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

using namespace LTXC;

class WDSP_PCIeCableTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
   virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML &pins);
   virtual void TaskSetup(const utl_IPinML& iPins) {};
   virtual void TaskCleanup(const utl_IPinML&);
};

