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

class vis72_brd_PCL_ADC_Interface_chk : public vis72_taskbase
{
public:
    vis72_brd_PCL_ADC_Interface_chk() {};
    virtual ~vis72_brd_PCL_ADC_Interface_chk() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
    
private:
    void PCL_Set_Mode(UTL::PinML mypins, int Mode);
    void PCL_Connect(UTL::PinML mypins, bool Connect);
    void PCL_Gate(UTL::PinML mypins, bool Gate);

};
