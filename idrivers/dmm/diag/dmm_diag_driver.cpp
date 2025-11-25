//----------------------------------------------------------------------------
// dmm_driver.cpp
//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// INCLUDES
//----------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
#include "dmm_diag_driver.h"

//----------------------------------------------------------------------------
// Initializes the driver 
//----------------------------------------------------------------------------
void DMMDIAG_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
		DMM_DRIVER::Initialize(driver_mode);

		// register property names
		// parameters are:    id(enum)                                   name                      units      type(internal/external)              value type
		RegisterPropertyName(DMM_PR_MEASURE_RATE,      "DMMDIAG SetMeasureRate",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
		RegisterPropertyName(DMM_PR_STATISTICS,        "DMMDIAG ReadStatistics",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
		RegisterPropertyName(DMM_PR_AUTO_ZERO,         "DMMDIAG SetAutoZero",             "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
		RegisterPropertyName(DMM_PR_REAR,              "DMMDIAG UsingRearTerminals",      "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_BOOL_PM1D);
		RegisterPropertyName(DMM_PR_DISPLAY,           "DMMDIAG DisplayOff",              "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
		RegisterPropertyName(DMM_PR_FRONT_PANEL,       "DMMDIAG LockFrontPanel",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_BOOL_PM1D);
		RegisterPropertyName(DMM_PR_SERIAL_NUM,        "DMMDIAG SerialNumber",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_PM1D);
		RegisterPropertyName(DMM_PR_CONFIG,            "DMMDIAG SetMeterConfig",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
		RegisterPropertyName(DMM_PR_TIMEOUT,           "DMMDIAG Set/GetTimeout",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
}

