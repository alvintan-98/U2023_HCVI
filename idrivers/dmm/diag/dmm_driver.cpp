//----------------------------------------------------------------------------
// dmm_driver.cpp
//----------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "dmm_driver.h"

//----------------------------------------------------------------------------
// EXTERNAL REFERENCES
//----------------------------------------------------------------------------
// driver pointer
extern DMM_DRIVER* DMMDriver;

//----------------------------------------------------------------------------
// Static pointers to manager instances
//----------------------------------------------------------------------------
UTL_PROPERTY_MANAGER* dmmPM = NULL;

//----------------------------------------------------------------------------
// Initializes the driver 
//----------------------------------------------------------------------------
void DMM_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    // register property names
    // TODO: Need to check on the whole property concept for the ABUS
    // parameters are:    id(enum)                                   name                      units      type(internal/external)              value type
    RegisterPropertyName(DMM_PR_INITIALIZE,         "DMM initialize",               "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName(DMM_PR_MEASURE_SETUP,      "DMM measure setup",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(DMM_PR_READ_MEASURE,       "DMM read measure",             "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_RANGE,      "DMM measure range",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_RESOLUTION, "DMM measure resolution",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_MODE,       "DMM measure mode",             "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_FREQUENCY,  "DMM measure frequency",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_LEVEL,      "DMM measure level",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName(DMM_PR_MEASURE_SAMPLES,    "DMM measure samples",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName(DMM_PR_CONNECT_STATE,      "DMM connect status",           "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(DMM_PR_STRING,             "DMM write/read string",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName(DMM_PR_NPLC,               "DMM set/get num PLC",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
		RegisterPropertyName(DMM_PR_INPUT_IMPEDANCE,    "DMM input impedance",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_PM1D);    

    // Initialize static pointer to property manager for DMM instrument
#if 0
    dmmPM = DMMDriver->GetPropertyManager();
#else
    dmmPM = GetPropertyManager();
#endif
    
		// TODO:  Register DMM GDT panel.
		// Or, is this part of the SYSTEM GDT panel?
    //RegisterGDTInstrument(new UTL_DMM_GDT_Instrument(HWTypeDMM));
}

