#pragma once

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "vis72_taskbase.h"

class vis72_vi_DPS_Gang_vrf : public vis72_taskbase
{
public:
    vis72_vi_DPS_Gang_vrf() {};
    virtual ~vis72_vi_DPS_Gang_vrf() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
    virtual void TaskCleanup(const utl_IPinML& Pins);

private:
         
};

