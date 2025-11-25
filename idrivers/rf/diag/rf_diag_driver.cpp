//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_diag_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>

// rf driver
#include "rf_diag_driver.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_DIAG_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF_DIAG_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
  // call base class version
  RF_DRIVER::Initialize(driver_mode);

  {
    // register diag driver specific properties
    RegisterPropertyName (UTL_RF_PR_CONFIGURATION,      "Configuration",          "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_DEBUG,              "Debug",                  "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
    RegisterPropertyName (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER,
                                                        "External Source Serial Number",
                                                                                  "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S);
    RegisterPropertyName (UTL_RF_PR_GENERATOR,          "Generator",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_IF_MATRIX,          "IF Matrix",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_LO,                 "LO",                     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MEASURE_INFO,       "Measure Info",           "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MODULE_FLASH,       "Flash Memory",           "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MODULE_SETUP,       "Module Setup",           "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MODULE_SWITCHES,    "Module Switches",        "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MONITOR,            "Monitor",                "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_HMM_MONITOR,        "HMM Monitor",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_HMM_SETUP,          "HMM Setup",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_HMM_DIG_POT,        "HMM Digital Pot",        "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MSB_CONTROL,        "MSB Control",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MUX_DSA_CAL,        "Mux DSA Cal",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_MUX_SETUP,          "Mux Setup",              "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_PORT_DIG_POT,       "Digital Potentiometer",  "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_PORT_DISCRIMINATOR, "Port Discriminator",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (UTL_RF_PR_PORT_OUTPUT_DSA,    "Port Output DSA",        "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_RF_PR_PORT_VECTOR_DSA,    "Port Vector DSA",        "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_RF_PR_MEASURE_DIGITIZER,  "Digitizer Features",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
   
    RegisterPropertyName (UTL_RF_PR_PORT_SETUP_RCV,     "Port Source Setup",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_PORT_SETUP_SRC,     "Port Receive Setup",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_REGISTER,           "Register",               "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_REVISION,           "FPGA Revision",          "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_SOURCE_INFO,        "Source Info",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_SOURCE_MUX,         "Source Mux",             "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_SOURCE_PORT,        "Source Port",            "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
 
    RegisterPropertyName (UTL_RF_PR_NIGHTHAWK_MODULE,   "Nighthawk Module",       "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_NIGHTHAWK_IO,       "Nighthawk IO",           "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_NIGHTHAWK_UTIL,     "Nighthawk Utility Structure", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_RF_PR_NH_AWG_DIAG_CONTROL,"Nighthawk Awg Diag Control", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

  }
}

