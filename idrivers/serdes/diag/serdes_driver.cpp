//-------------------------------------------------------------------------------------------------
// serdes_driver.cpp
//-------------------------------------------------------------------------------------------------
// 2010-03-10 -jhanson
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriver.h>
#include "serdes_driver.h"

//-------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-------------------------------------------------------------------------------------------------
// driver pointer
extern SERDES_DRIVER* SERDESDriver;

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER* serdesPM = NULL;
UTL_WAVEFORM_MANAGER* serdesWMPtr = NULL;

//-------------------------------------------------------------------------------------------------
void SERDES_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode )
{
    // register property names
    //-------------------------------------------------------------------------------
    // I. Structures Properties

    // 1.  Connect Section
    RegisterPropertyName (UTL_SERDES_PR_CONNECT_SETUP,     "CONNECT_SETUP",          "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );

    // 2. PinModes Section

    // 3.  Sequencer Section
    RegisterPropertyName (UTL_SERDES_PR_SEQUENCER_CONTROL, "SEQUENCER_CONTROL",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_SERDES_PR_SEQUENCE_DEFINE,   "SEQUENCE_DEFINE",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 4.  Waveform Section
    RegisterPropertyName (UTL_SERDES_PR_DEFINE_CAPTURE_WF, "DEFINE_CAPTURE_WF",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_DEFINE_SEND_WF,    "DEFINE_SEND_WF",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_READ_CAPTURE_WF,   "READ_CAPTURE_WF",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_WAVEFORM_CONTROL,  "WAVEFORM_CONTROL",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_SERDES_PR_DEFINE_DATASET,    "DEFINE_DATASET",    "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_DATASET_CONTROL,   "DATASET_CONTROL",   "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // 5.  Trigger Section
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_CONNECT,   "TRIGGER_CONNECT",     "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 6.  Levels Section
    RegisterPropertyName (UTL_SERDES_PR_LEVELS_SETUP,      "LEVELS_SETUP",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 7.  Jitter Section

    // 8.  EyeMeasure Section
    RegisterPropertyName (UTL_SERDES_PR_EYE_MEASURE_SETUP, "EYE_MEASURE_SETUP",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, "EYE_MEASURE_READ_RESULT",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 9.  Capture Section
    RegisterPropertyName (UTL_SERDES_PR_BITSTREAM_CAPTURE, "BITSTREAM_CAPTURE",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_ANALOG_CAPTURE, "ANALOG_CAPTURE",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 10.  Timing Offset Section
    // 11.  Misc Section / Model Interface properties
    // 12.  Model Interface Section

    //-------------------------------------------------------------------------------
    // II. Individual Properties

    // 1.  Connect Section
    RegisterPropertyName (UTL_SERDES_PR_CONNECT_PATH,    "CONNECT_PATH",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );

    // 2. PinModes Section
    RegisterPropertyName (UTL_SERDES_PR_DRVMODE,    "DRV_MODE",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_CMPMODE,    "CMP_MODE",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_LOADMODE,   "LOAD_MODE",   "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_COMMONMODE, "COMMON_MODE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_JITTERMODE, "JITTER_MODE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_JITTER_WITH_CONTROL, "JITTER_WITH_CONTROL", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName (UTL_SERDES_PR_JITTER_CONTROL_ONLY, "JITTER_CONTROL_ONLY", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );

    // 3.  Sequencer Section
    RegisterPropertyName (UTL_SERDES_PR_TIMEOUT,	     "TIMEOUT",             "s", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName (UTL_SERDES_PR_RD_STATUS_CODE,      "RD_STATUS_CODE",      "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_RD_ALARMS,           "RD_ALARMS",           "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_RD_FAIL_COUNTER,     "RD_FAIL_COUNTER",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D );

    // 4.  Waveform Section
    RegisterPropertyName (UTL_SERDES_PR_READ_CAPTURE_WF_DATA, "READ_CAPTURE_WF_DATA",   "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_M2D);

    // 5.  Trigger Section
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_STATUS,  "TRIGGER_STATUS",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_SYNCREF_STATUS,  "TRIGGER_SYNCREF_STATUS",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_SYNCREF, "TRIGGER_SYNCREF", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_DUT_STATUS,  "TRIGGER_DUT_STATUS",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_TRIGGER_DUT_CONNECT, "TRIGGER_DUT_CONNECT", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );

    // 6.  Levels Section
    RegisterPropertyName (UTL_SERDES_PR_VSWING,       "LEVELS_VSWING",       "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VSWING);
    RegisterPropertyName (UTL_SERDES_PR_VIH,	      "LEVELS_VIH",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VIH);
    RegisterPropertyName (UTL_SERDES_PR_VIL,	      "LEVELS_VIL",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VIL);
    RegisterPropertyName (UTL_SERDES_PR_VOB,	      "LEVELS_VOB",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOB);
    RegisterPropertyName (UTL_SERDES_PR_VCOM,         "LEVELS_VCOM",         "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VCOM);
    RegisterPropertyName (UTL_SERDES_PR_EMPHASIS,     "LEVELS_EMPHASIS",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_EMPHASIS_WITH_CONTROL,     "LEVELS_EMPHASIS_WITH_CONTROL",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_EMPHASIS_POST_TAP1,     "LEVELS_EMPHASIS_POST_TAP1",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_EMPHASIS_POST_TAP2,     "LEVELS_EMPHASIS_POST_TAP2",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    RegisterPropertyName (UTL_SERDES_PR_VOD,	      "LEVELS_VOD",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOD);
    RegisterPropertyName (UTL_SERDES_PR_VREF,         "LEVELS_VREF",         "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VREF);
    RegisterPropertyName (UTL_SERDES_PR_EQUALIZATION, "LEVELS_EQUALIZATION", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_EQUALIZATION_DCGAIN, "LEVELS_EQUALIZATION_DCGAIN", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_EQUALIZATION_SETUP,     "LEVELS_EQUALIZATION_SETUP",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 7.  Jitter Section
    RegisterPropertyName (UTL_SERDES_PR_JITTER_AMPLITUDE, "JITTER_AMPLITUDE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_JITTER_WAVEFORM,  "JITTER_WAVEFORM",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_JITTER_FREQUENCY, "JITTER_FREQUENCY", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE,    "RANDOM JITTER AMPLITUDE",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    // 8.  EyeMeasure Section
    RegisterPropertyName (UTL_SERDES_PR_EYE_MEASURE_TIME,  "EYE_MEASURE_TIME", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
    RegisterPropertyName (UTL_SERDES_PR_EYE_MEASURE_LEVEL, "EYE_MEASURE_LEVEL", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

    // 9.  Capture Section

    // 10.  Timing Offset Section
    RegisterPropertyName (UTL_SERDES_PR_DRIVE_OFFSET,      "DRIVE_OFFSET",      "s", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_DIGITAL_DRIVE_OFFSET, "DIGITAL_DRIVE_OFFSET",      "s", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_COMPARE_OFFSET,    "COMPARE_OFFSET",    "s", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    // 11.  Misc Section
    RegisterPropertyName (UTL_SERDES_PR_INITIALIZE,        "SERDES INITIALIZE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_PT_INTR,           "PT_INTR",           "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_LVL_INTR,          "LVL_INTR",          "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_LVL_MCL_EXEC,      "LVL_MCL_EXEC",      "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_TIMING_INTR,       "TIMING_INTR",       "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName (UTL_SERDES_PR_TIMING_MCL_EXEC,   "TIMING_MCL_EXEC",   "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_RD_PIN_STATUS,     "RD_PIN_STATUS",     "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_SERDES_PR_SEQUENCE_EXECUTED, "SEQUENCE_EXECUTED", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (UTL_SERDES_PR_PT_COUPLING,       "PT_COUPLING",       "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D );
    RegisterPropertyName (UTL_SERDES_PR_DATA_RATE,         "DATA_RATE",         "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // Calibration properties
    RegisterPropertyName( UTL_SERDES_PR_CAL_FIXTURE,       "CAL_FIXTURE",       "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( UTL_SERDES_PR_CALFILE_STATUS,    "CALFILE_STATUS",    "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( UTL_SERDES_PR_PHASED_FIXTURE_CAL, "PHASED_FIXTURE_CAL", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );

    // 12. Model Interface Section
    RegisterPropertyName (UTL_SERDES_PR_SS_TASK,           "SS_TASK",           "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );

    // New properties for HSI2x instrument
    RegisterPropertyName(UTL_SERDES_PR_INSTR_MODE,         "INSTR_MODE",        "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // DCV Dispatcher
    RegisterPropertyName (UTL_SERDES_PR_DCV_DISPATCH,      "3rd party diag dispatch for SERDES", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Initialize static pointer to property manager for SERDES instrument
    serdesPM = GetPropertyManager ();
    if (serdesPM == NULL) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Internal error : Invalid serdes property manager.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (serdesPM == NULL)

    // Initialize static pointer to waveform manager for SERDES instrument
    serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    if (serdesWMPtr == NULL) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Internal error : Invalid serdes waveform manager.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (serdesWMPtr == NULL)

} // SERDES_DRIVER::Initialize ()

//-------------------------------------------------------------------------------------------------
