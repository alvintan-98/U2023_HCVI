//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// system_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "system_driver.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
extern SYSTEM_DRIVER* SYSTEMDriver;


//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER* SystemPropertyManager = NULL;


//-------------------------------------------------------------------------------------------------
// Initializes the driver 
//-------------------------------------------------------------------------------------------------
void SYSTEM_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    char const *gpibRsrctypeName = "GPIB";
    int HWTypeGPIB = RegisterPinlessHardwareType(gpibRsrctypeName);
    char const *systemRsrctypeName = "SYSTEM";
    int HWTypeSYSTEM = RegisterPinlessHardwareType(systemRsrctypeName);

    if (UTL_DRIVER_MODE_RUNTIME ==  driver_mode)
	{
      if (GetResourceManager()->GetResourceType(gpibRsrctypeName) != -1)
	  {
        // already registered, do special registration
        RegisterResource(gpibRsrctypeName);
	  }
      else 
	  { // not yet registered, do creation and initial registration
		//	this is pinless so don't bother with slot/channel naming
      GPIB_RESOURCE = new UTL_RESOURCE_DESCRIPTOR(gpibRsrctypeName, 1, 1, 1, EVc_AnalogPin, PINTYPE_NULL_PIN, true );
		GPIB_RESOURCE->SetPrefix( "GPIB" );
		UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType 	=	HWTypeGPIB;
		boardInfo.BoardName 	=	"  ";
		boardInfo.PartNumber 	=	"  ";
		boardInfo.Revision   	=	"  ";
		boardInfo.MinVariation  =	0;
		boardInfo.MaxVariation  =	255;
		GPIB_RESOURCE->AddHardwareType( HWTypeGPIB, boardInfo );
        RegisterResource(GPIB_RESOURCE);
      }
	}
	

    // register property names
    // TODO: Need to check on the whole property concept for the ABUS
    // parameters are:    id(enum)                                   name                      units      type(internal/external)              value type
    RegisterPropertyName(UTL::SYSTEM_PR_CONNECT_STATE,          "CONNECT_STATE",                "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D );

    RegisterPropertyName(UTL::SYSTEM_PR_SITE_CHANGE,            "sys_site_change",              "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_INT_S);
    RegisterPropertyName(UTL::SYSTEM_PR_ADAPTERBOARD,           "sys_adapterboard",             "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_PIN_FILTER,             "sys_pin_filter",               "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_INT_S);

    RegisterPropertyName(UTL::SYSTEM_PR_POWER,                  "DUT power state",              "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_HEAD_POWER,             "Testhead power",               "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_BOOL_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_POWER,		"DUT board power",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_BOOL_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_PRESENT,		"DUT board present",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_BOOL_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_IDPROM,		"DUT board IDProm",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_ENUM_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_READ_EEPROM,	"DUT board Read Eeprom",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_UNSIGNED_S1D);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_EEPROM_SETUP,"DUT board Eeprom Setup",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_PREFIX,		"DUT board part prefix",	"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_UNSIGNED_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_PART_NUMBER,		"DUT board part number",	"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_UNSIGNED_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_VARIATION,		"DUT board variation",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_UNSIGNED_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_REVISION,		"DUT board revision",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_STRING_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_SERIAL_NUMBER,	"DUT board serial number",	"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_STRING_S);
    RegisterPropertyName(UTL::SYSTEM_PR_DB_DATE,		"DUT board date",		"",	UTL_PROPERTY_TYPE_EXTERNAL,	UTL_PROPERTY_VALUE_STRING_S);
    RegisterPropertyName(UTL::SYSTEM_PR_HEAD_TYPE,              "Testhead type",                "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_S);

    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_DUT,            "Connect ABus to DUT",          "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_SYSTEM,         "Connect ABus to system ABUS",  "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_CAL_LF,         "Connect ABus to CAL_LF",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_CAL_LS,         "Connect ABus to CAL_LS",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_CAL_HF,         "Connect ABus to CAL_HF",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_TO_CAL_HS,         "Connect ABus to CAL_HS",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_CONNECT_PIN_SETUP,      "Connect PIN setup",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_CONFIG_BUS_SETUP,       "DUT bus config",               "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP, "DUT bus pinless config",      "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    RegisterPropertyName(UTL::SYSTEM_PR_BUS_IO_SETUP,           "DUT bus IO setup",             "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_BUS_NO_PIN_IO_SETUP,    "DUT bus pinless IO setup",     "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_BUS_READ_DATA,          "DUT bus read data",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_BUS_NO_PIN_READ_DATA,   "DUT bus pinless read data",    "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_UNSIGNED_S1D);

    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_SETUP,              "Sequencer setup",              "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_TIMEOUT,            "Sequencer timeout",            "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_DELAY_SETUP,        "Sequencer delay setup",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_WAIT,               "Sequencer wait",               "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_BOOL_S);
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_TRIGGER_SETUP,      "Sequencer trigger setup",      "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_NAMES,              "Sequencer sequence names",     "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_S1D);
#if 0
    RegisterPropertyName(UTL::SYSTEM_PR_SEQ_MEM_SIZE,           "Sequencer memory size",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_UNSIGNED_S);
#endif

    RegisterPropertyName(UTL::SYSTEM_PR_SYNC_SETUP,             "SyncRefs connect",             "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_SYNC_TRIGGER,           "SyncRefs generate trigger",    "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_SYNC_READ_TRIGGER,      "SyncRefs read trigger",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_SYNC_CLEAR_TRIGGER,     "SyncRefs clear trigger",       "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_TRIGGER_STATUS_CPU,		  "CPU Trigger Status",         "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_TRIGGER_STATUS_SEQUENCE,  "Sequence Trigger Status",    "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_TRIGGER_SYNCREF_CPU,	  "CPU Trigger SyncRef",        "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName(UTL::SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE, "Sequence Trigger SyncRef",   "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRING_PM1D);

		// DMM properties are now registered in the DMM generic driver,
		// dmm_driver.cpp.  The exception is the DMM connect property.  Cal bus
		// and Abus connections for the DMM are still handled by SYS.Connect (i.e.
		// the system driver).
    RegisterPropertyName(UTL::SYSTEM_PR_DMM_CONNECT_STATE,      "DMM connect status",           "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_ENUM_PM1D);

    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_CONNECT_QUERY,     "ABUS Connect Query",           "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_ABUS_CONNECT_SETUP,     "ABUS Connect Setup",           "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName(UTL::SYSTEM_PR_SYNC_MODEL_TASK,        "Sync Model task",              "",     UTL_PROPERTY_TYPE_EXTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    RegisterPropertyName(UTL::SYSTEM_PR_MCL_EXEC,               "MCL_EXEC",                     "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(UTL::SYSTEM_PR_MASTER_CLOCK,           "Master Clock",                 "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName(UTL::SYSTEM_PR_MASTER_TICKS,           "Master Ticks",                 "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_FLOAT_S);

    /*
    RegisterPropertyName(UTL::SYSTEM_PR_PINGROUP,               "sys_pingroup",                 "",     UTL_PROPERTY_TYPE_INTERNAL,     UTL_PROPERTY_VALUE_UTL_PROPERTY_VALUE_PINML|UTL_PROPERTY_VALUE_STRING)
    */

    //  register the new fangle GDT panel 
    //

    // save the property manager for future use
    SystemPropertyManager = GetPropertyManager();
    
    RegisterGDTInstrument( new UTL_GPIB_GDT_Instrument( HWTypeGPIB ) );
    RegisterGDTInstrument(new SYSTEM_GDT_Pinless_Instrument(HWTypeSYSTEM));


	// register diag driver specific properties
	RegisterPropertyName (SYSTEM_PR_FLASH_HEADER, "Flash Header",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName (SYSTEM_PR_BOARD_TEMP,   "Board Temperature", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

	// The struct contains task name, library name, and pin list.
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_DMD_TASK, "DMD legacy task",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);

	RegisterPropertyName(UTL::SYSTEM_PR_DCV_XS_MS_TASK, "X-Series legacy testscape task",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);

	RegisterPropertyName(UTL::SYSTEM_PR_DCV_XS_DIG_TASK, "X-Series legacy digital task",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);

	RegisterPropertyName(UTL::SYSTEM_PR_DCV_HSIO_TASK, "HSIO task",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);

	RegisterPropertyName(UTL::SYSTEM_PR_DCV_FAN_SPEED, "Fan Speed",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_FAN_SERVO, "Fan Servo Ctrl",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT, "Fan Speed Low Limit",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_REGISTER_ACCESS, "Generic Register Access",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_TEMP_SENSOR, "Temperature Sensor",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_RELAY_CONTROL, "Generic Relay Control",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_EXEC_TEST, "DCV Exec Test",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_EVENT_BUS_CHECK, "Event Bus Test Access",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_REF_RESISTOR, "DC Cal IForce Resistors",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_DC_INIT, "Init DC Subsystem",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_DC_CONTROL, "DC Resource Control",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_INSTRUMENT_INFO, "Get Instrument Info",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR, "Use Nominal/Actual Cal Values",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_VMEASURE, "Measure Voltage",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_MEASURE_SETUP, "DC Measure Setup",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_READ_MEASURED, "Read Measured Data",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_IS_CALIBRATED, "Is Instrument Calibrated?",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_STATUS_ITEM, "Check instrument status bits",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_CAL_OBJECT, "Cal Data Ptr",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE, "Load Diamond Resource",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);
	RegisterPropertyName(UTL::SYSTEM_PR_DCV_LOAD_CAL, "Load Cal",
			"",	UTL_PROPERTY_TYPE_INTERNAL,	UTL_PROPERTY_VALUE_STRUCT_GENERIC);

}

