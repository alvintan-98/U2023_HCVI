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
#include "instrument_generic/i2c/I2cGpio.h"

enum DUT_IO_CHECK_TEST
{
    HIF_TO_FORCEHIGH = 0,
    LOS_DIODE_POS_PART1 = 1,
    LOS_DIODE_POS_PART2 = 2,
    LOW_SENSE_AND_DIODES = 3,
    HIS_SENSE           = 4,
    AUX                 = 5,
    LOF_TO_FORCELOW     = 6,
    AUX_TO_LP           = 7,
    LOF_2               = 8
};

class vis72_brd_DUT_io_chk : public vis72_taskbase
{
public:
    vis72_brd_DUT_io_chk() {};
    virtual ~vis72_brd_DUT_io_chk() {};

    virtual LTXC::DCVAPI::DiagStatus RunTask();
    void TempWorkaround( );

    void DPSMI( const UTL::PinML mypins, FloatM1D &Result, const FloatM currentRange, const double simulatedCurrent );
    void PVMMV( const UTL::PinML mypins, FloatM1D &Result, const FloatM voltageRange, double simulatedVoltage );
    void defaultDUTIOSetup( const UTL::PinML mypins, const UTL::PinML auxpins, LTXC::Core::I2C_Gpio fngrGpio, LTXC::Core::HWContext &hwc );
    void DPSMV( const UTL::PinML mypins, FloatM1D &Result, const FloatM voltageRange, double simulatedVoltage );
    bool logMultiPinsResultWithFailinformation(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber1,
                                const UTL::FloatM1D&                        measuredResult1,
                                double                                      expected1,
                                double                                      accuracyLimit1,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling1,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit1,
                                const char*                                 comment1,
                                int                                         testIdNumber2,
                                const UTL::FloatM1D&                        measuredResult2,
                                double                                      expected2,
                                double                                      accuracyLimit2,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling2,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit2,
                                const char*                                 comment2,
                                DUT_IO_CHECK_TEST                           mode
                                ) const;
    
bool logMultiPinsResultWithFailinformation(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measuredResult,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                const char*                                 comment,
                                DUT_IO_CHECK_TEST                           mode
                                ) const;
};
