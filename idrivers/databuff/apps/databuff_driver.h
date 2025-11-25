#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 2021-04-08 jyoung

#include "UTLDriver.h"

//-------------------------------------------------------------------------------------------------
// DATABUFF Generic idriver
//-------------------------------------------------------------------------------------------------
class DATABUFF_DRIVER : public UTL_DRIVER
{
  public:
    DATABUFF_DRIVER();

    void Initialize(UTL_DRIVER_MODE driver_mode);
};
