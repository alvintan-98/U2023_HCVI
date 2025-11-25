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

enum KEITHLEY_VOLTAGE_RANGES
{
    KEITHLEY_200_MV,
    KEITHLEY_2_V = 2,
    KEITHLEY_20_V = 20,
    KEITHLEY_200_V = 200
};

enum KEITHLEY_CURRENT_RANGES
{
    KEITHLEY_1_uA,
    KEITHLEY_10_uA =    10,
    KEITHLEY_100_uA =   100,
    KEITHLEY_1_mA =     1000,
    KEITHLEY_10_mA =    10000,
    KEITHLEY_100_mA =   100000,
    KEITHLEY_1_A =      1000000
};


enum KEITHLEY_VOLTAGE_LIMIT
{
    KEITHLEY_VOLTAGE_LIMIT_20_V = 20,
    KEITHLEY_VOLTAGE_LIMIT_40_V = 40,
    KEITHLEY_VOLTAGE_LIMIT_60_V = 60,
    KEITHLEY_VOLTAGE_LIMIT_80_V = 80,
    KEITHLEY_VOLTAGE_LIMIT_100_V = 100,
    KEITHLEY_VOLTAGE_LIMIT_120_V = 120,
    KEITHLEY_VOLTAGE_LIMIT_160_V = 160,
    KEITHLEY_VOLTAGE_LIMIT_NONE = 210,
    KEITHLEY_VOLTAGE_LIMIT_DEFAULT = 210,
    KEITHLEY_VOLTAGE_LIMIT_MIN = 20,
    KEITHLEY_VOLTAGE_LIMIT_MAX = 210
};


class Keithley_GPIBSupport
{
public:
    Keithley_GPIBSupport();
    virtual ~Keithley_GPIBSupport();

    static void initKeithley2400();
    static bool setModeForceVoltage( KEITHLEY_VOLTAGE_RANGES range,  double currentClamp, bool fourWire );
    static bool setModeForceCurrent( KEITHLEY_CURRENT_RANGES range,  double currentClamp );
    static void setOutputOn( );
    static void setOutputOff( );
    static void setCurrent( double setCurrent );
    static void setVoltage( double setVoltage );
private:

};
