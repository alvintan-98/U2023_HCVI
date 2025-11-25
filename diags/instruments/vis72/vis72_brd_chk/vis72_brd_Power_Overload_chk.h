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

class vis72_brd_Power_Overload_chk : public vis72_taskbase
{
public:
    vis72_brd_Power_Overload_chk() {};
    virtual ~vis72_brd_Power_Overload_chk() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();

private:
    void Check_Register_Value(
                              UTL::PinML                 mypins,
                              LTXC::XDB::REG_ADDR_TYPE   Reg,
                              int                        Value,
                              UTL::FloatM1D              &Result,
                              UTL::FloatM1D              &MaxLog_Fails);
    void Check_Overload_Alarm_Flags(
                              UTL::PinML                 mypins,
                              bool                        Value,
                              UTL::FloatM1D              &Result,
                              UTL::FloatM1D              &MaxLog_Fails);
      
};

