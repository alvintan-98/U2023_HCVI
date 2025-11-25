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

class vis72_brd_Cal_Resistor_chk : public vis72_taskbase
{
public:
    vis72_brd_Cal_Resistor_chk() {};
    virtual ~vis72_brd_Cal_Resistor_chk() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();

private:
    void determinePreloadChannels( const UTL::PinML mypins, UTL::PinML &myPreloadPins9V6, UTL::PinML &myPreloadPins6V3, int nr );
    void switchPreload( const UTL::PinML myPreloadPins9V6, const UTL::PinML myPreloadPins6V3, const bool enable );
};
