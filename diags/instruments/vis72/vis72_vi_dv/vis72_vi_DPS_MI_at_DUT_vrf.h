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

   
class VIS72_RESISTORS_IRANGES_WITH_DMM
{
public:
    double currentLow;   //current range in mA
    double currentHigh;
    double VOLTAGE_LOW;
    double VOLTAGE_HIGH;
    double resistorValueReal;
    double resistorValueIdeal;
    VIS72_RESISTORS_IRANGES_WITH_DMM( double currentLow, double currentHigh, double VOLTAGE_LOW, double VOLTAGE_HIGH, double resistorValueReal, double resistorValueIdeal )
        : currentLow( currentLow ),
          currentHigh( currentHigh ),
          VOLTAGE_LOW( VOLTAGE_LOW ),
          VOLTAGE_HIGH( VOLTAGE_HIGH ),
          resistorValueReal( resistorValueReal ),
          resistorValueIdeal( resistorValueIdeal ){}
};

class vis72_vi_DPS_MI_at_DUT_vrf : public vis72_taskbase
{
public:
    vis72_vi_DPS_MI_at_DUT_vrf() {};
    virtual ~vis72_vi_DPS_MI_at_DUT_vrf() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
    
    private:
    double MeasureResistors( double res );
    void getIRangesandAveragingDMM( std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM> &ranges );
};
