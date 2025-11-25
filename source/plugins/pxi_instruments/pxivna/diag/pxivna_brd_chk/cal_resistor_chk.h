#pragma once

/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"


class cal_resistor_chk : public LTXC::DCVAPI::DcvTaskBase
{
public:
    cal_resistor_chk() {};
    virtual ~cal_resistor_chk() {};

    virtual void InitParams(const utl_IPinML& Pins) {};
    virtual void TaskSetup(const utl_IPinML& Pins) {};
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskCleanup(const utl_IPinML& Pins) {};
    virtual void UpdateCharParams(const utl_IPinML& Pins) {};
};

