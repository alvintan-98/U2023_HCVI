/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// StiUnitConvert provides a scheme for storing values in one set of "base" units,
// and then converting them to a "user" units for display.
//
// This scheme prevents cumulative conversion errors due to cyclic unit conversions.
// This class can also be used in conjunction with StiStringTranslate and the 
// string table, to get a set of strings that indicate the unit.
//
// This class is completly static.
//------------------------------------------------------------------------------

#ifndef UNITCONVERT_H
#define UNITCONVERT_H

#include "evx_typedefs.hxx"             // for TR_NO_FLOAT
#include "StiUnits.h"                   // for STI_UNITS

#define INVALID_FLOAT	    TR_NO_FLOAT
#define OLD_INVALID_FLOAT   -99.9999

extern const char* unitStrings [256]; // defined in /vobs/testscape/Source/IDrivers/UnitStrings.cpp

// Note: STI_UNITS are obsolete, you should not be adding new units,
// but if you do, make sure to update the following files:
//  /vobs/src/include/StiUnits.h
//  /vobs/src/diags/reporting/diagDlogFuncs.cxx
//  /vobs/testscape/Source/IDrivers/UnitStrings.cpp
//  /vobs/testscape/Source/Core/DataCore/DataCore.rc

#ifdef __cplusplus
//------------------------------------------------------------------------------
class StiUnitConvert
{
public:
    StiUnitConvert();
    ~StiUnitConvert();
    static double ConvertToUser(double baseUnit, STI_UNITS userUnitId);
    static double ConvertToBase(double userUnit, STI_UNITS userUnitId);
    static STI_UNITS FindBaseFromUserUnits (STI_UNITS userUnit);
    static STI_UNITS FindBestMetricDisplay (double value, STI_UNITS baseUnit);
private:
    static double ConvertUnits          (double origUnit, STI_UNITS userUnitId, bool baseToUserFlag);

    static double ConvertMetric         (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertPressure       (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertTemperature    (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertDistance       (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertRotation       (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertLinearVelocity (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertRotaryVelocity (STI_UNITS userUnitId, double origUnit, bool baseToUser);
    static double ConvertTime           (STI_UNITS userUnitId, double origUnit, bool baseToUser);
};

#endif // __cplusplus

#endif

