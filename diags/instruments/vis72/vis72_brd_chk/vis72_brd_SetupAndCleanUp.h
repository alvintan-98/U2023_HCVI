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

class vis72_brd_Setup : public vis72_taskbase
{
public:
    vis72_brd_Setup() {};
    virtual ~vis72_brd_Setup() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
};

class vis72_brd_CleanUp : public vis72_taskbase
{
public:
    vis72_brd_CleanUp() {};
    virtual ~vis72_brd_CleanUp() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
};

