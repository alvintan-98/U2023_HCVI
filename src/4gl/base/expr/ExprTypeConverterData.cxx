//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ExprTypeConverterData.cxx
// Created: Feb 10, 1998
// Description:
//

// static data of the ExprTypeConverter classes
#include <ExprTypeConverter.hxx>

// The initialization for these is completed in UnitTypeConverter::initialize
UnitTypeConverter::ConverterType
UnitTypeConverter::UnitColumnToConverter[MAX_NO_OF_EXPONENTS];

UnitTypeConverter::UnitInfo UnitTypeConverter::UnitTypeInfo[UnitTypeConverter::MaxUnitConverter] =
{
    { "n_ratio", RatioConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "%", PercentConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "ppm", PpmConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "%FS", PercentFsConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "", ExpRatioConverter, -1, -1, "NULL", NULL, "NULL", NULL},      // base class only - no corresponding unit in table
    { "octave", OctaveConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "decade", DecadeConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "", DbValueConverter, -1, -1, "NULL", NULL, "NULL", NULL},       // base class only - no corresponding unit in table
    { "V", VoltsConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBV", DbvConverter, -1, -1, "VoltsToDbv", VoltsToDbv, "DbvToVolts", DbvToVolts},
    { "dBmV", DbmvConverter, -1, -1, "VoltsToDbmv", VoltsToDbmv, "DbmvToVolts", DbmvToVolts},
    { "dBuV", DbuvConverter, -1, -1, "VoltsToDbuv", VoltsToDbuv, "DbuvToVolts", DbuvToVolts},
    { "W", WattsConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBm", DbmConverter, -1, -1, "WattsToDbm", WattsToDbm, "DbmToWatts", DbmToWatts},
    { "dB", DbConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "", DbUnknownRefConverter, -1, -1, "NULL", NULL, "NULL", NULL},   // base class only - no corresponding unit in table
    { "dBm0", Dbm0Converter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBm0C", Dbm0cConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBm0p", Dbm0pConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBrnC0", Dbrnc0Converter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBc", DbcConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "dBC", DbCConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "n_angle", AngularConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "Deg", DegreeConverter, -1, -1, "NULL", NULL, "NULL", NULL},
    { "Rad", RadianConverter, -1, -1, "DegreesToRadians", DegreesToRadians, "RadiansToDegrees", RadiansToDegrees},
};
