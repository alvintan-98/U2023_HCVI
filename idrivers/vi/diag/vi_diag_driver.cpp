//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// vi_diag_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriverDiag.h"
#include "vi_diag_driver.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VI_DIAG_DRIVER::Initialize() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void VI_DIAG_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
    // call base class version
    VI_DRIVER::Initialize(driver_mode );

    // register diag driver specific properties
    RegisterPropertyName (VI_PR_INITIALIZE_SLOT,        "Initialize Slot",          "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_BULK_SUPPLY,            "Bulk Supply",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_ISINK,              "Cal ISink",                "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CHANNEL_DAC,            "Channel DAC",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_DEBUG,                  "Debug",                    "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_REGISTER,               "Register",                 "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_RESET,                  "Reset",                    "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_SERIAL_NUM,             "Serial Number",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_TEMPERATURE,            "Temperature",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_VOLTMETER,              "Voltmeter",                "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_VFORCE_CHANNEL,         "Force V Channel",          "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_COMPENSATION_CHANNEL,   "SetCompensation Channel",  "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_BANDWIDTH_CHANNEL,      "SetBandwidth Channel",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_MEASURE_ENERGY_SETUP,   "Measure Energy Setup",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_MEASURE_SETUP_CHANNEL,  "Measure Setup Channel",    "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_WAIT_FOR_MEASURE_DONE,  "Wait For Measure Done",    "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_READ_MEASURE_CHANNEL,   "Read Measure Channel",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_READ_MEASURE_GANGED_DIAG, "Read Measure Ganged diag", "A", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
    RegisterPropertyName (VI_PR_VOLTAGE_ALARMS,         "Read Voltage Alarms",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CONNECT_SETUP_DIAG,     "Connect setup diag",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCEV_SETUP_DIAG,      "Force V setup diag",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCEI_SETUP_DIAG,      "Force I setup diag",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_MEASURE_SETUP_DIAG,     "Measure setup diag",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_OVERPOWER_SETUP_DIAG,   "Overpower setup diag",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // Calibration Support
    RegisterPropertyName (VI_PR_CAL_SET_FACTORS,         "Set Cal Factors",         "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_VALID,               "Set/Get Cal Valid",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_IDENTITY_NUM,        "Set/Get Cal PN/SN",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_APPLY_FACTORS,       "Apply Cal Factors",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_FILE_READ_WRITE,     "Read/Write Cal File",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (VI_PR_CAL_TEMPERATURE,         "Set Cal Temperature",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
}


