/*************************************************************************
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_RegisterTest.h
//
// Purpose:
//
// History:
//          09/13/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// ---------------------------------------------------------------------------

class prism_dcvReg : public LTXC::DCVAPI::dcvReg
{
protected:
    virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
    virtual int getChannelToLog(int instrumentRelativeId);
};

// ---------------------------------------------------------------------------

struct phxRegInfo;
class PRISM_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    static LTXC::DCVAPI::DiagStatus PRISMRegisterTest(const utl_IPinML& iPins,
                                                      int   max_channels_per_segment,
                                                      const struct phxRegInfo *phxInfo);
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    static int m_verbose;
};

// ---------------------------------------------------------------------------
