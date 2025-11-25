#pragma once

/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_ClockTest.h
//
// Purpose: Contains MPT Basic Clock Test definition.
//
// History:
//          8/26/2013  Mike Bruno  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "PinSupport.h"

class MPT_ClockTest : public LTXC::DCVAPI::DcvTaskBase
{
 private:
    UTL::PinML fpgaPortsTX_PinMl;
    UTL::PinML fpgaPortsATX_PinMl;
    UTL::PinML fpgaPortsRX_PinMl;

    utl_IPinML fpgaPortsTX_Pins;
    utl_IPinML fpgaPortsATX_Pins;
    utl_IPinML fpgaPortsRX_Pins;

    void checkClockConnections(const utl_IPinML& iPins, int vernType);
    void checkTrefConnections(const utl_IPinML& iPins);

 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
};
