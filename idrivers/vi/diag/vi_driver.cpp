//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// vi_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
#include "vi_driver.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
extern VI_DRIVER* VIDriver;

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------

UTL_PROPERTY_MANAGER* 	viPropertyManager = NULL;
UTL_WAVEFORM_MANAGER*	viWaveformManager = NULL;

#ifdef Comment
	UTL_PROPERTY_TYPE_INTERNAL,
	// Indicates an internal property. The Property Manager will not set a fault 
	// upon calling such property that has not been registered by a physical 
	// driver.

	UTL_PROPERTY_TYPE_EXTERNAL,
	// Indicates an external property. All parameters and start/stop actions 
	// of which the user will need to know the status should be of that type.
	// A fault will be generated when such a property is called for a non-global 
	// driver that doesn't have it.

	UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL
	// Indicates an external property for a global physical driver. A fault will 
	// be generated when such a property is called for a global driver that 
	// doesn't have it
#endif

void VI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    // register property names
    // I. Structures Properties: 

    // 1. Config/Setup Section:
    RegisterPropertyName (VI_PR_CONFIG_SETUP,      		"Config Setup",    		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_DYNAMIC_GANGING_ENABLE,		"Enable Dynamic Ganging",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_CONNECT_SETUP,     		"Connect setup",   		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_CONNECT_SETUP_HW,     	"Connect setup HW",   	"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_REMOTE_SENSE_MODE,     	"Remote Sense Mode",   	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_TRIGGER_CONNECT,   		"Trigger connect",   	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_ABUS_CONNECT_QUERY,   	 	"ABUS Connect Query",   	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_ABUS_CONNECT_SETUP,   	 	"ABUS Connect Setup",   	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    //  needed for FX2 DIGITAL and VI share a relay, this property gets its state from the fx2_ppmu driver - SHN 4/7/11
    RegisterPropertyName (VI_PR_COMBO_DCL_PPMU_RELAY,   "Combo DCL PPMU Relay", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_DCL_STATE,              "DCL State",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_PPMU_STATE,             "PPMU State",     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_DUT_RELAY,              "DUT Relay", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);

    // 2. Force Section:
    RegisterPropertyName (VI_PR_FORCEV_SETUP,      		"Force V setup",   		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCEV_SETUP_HW,      	"Force V setup HW",   	"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCEI_SETUP,      		"Force I setup",   		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCEI_SETUP_HW,      	"Force I setup HW",   	"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 3. Measure Section:
    RegisterPropertyName (VI_PR_MEASURE_SETUP,			"Measure setup",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_MEASURE_SETUP_HW,		"Measure setup HW",		"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 4. Ripple Section:
    RegisterPropertyName (VI_PR_CONNECT_RIPPLE_SETUP,	"Connect ripple setup",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 5. Compensation Section:
    RegisterPropertyName (VI_PR_BANDWIDTHV_SETUP,		"Bandwidth V setup",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_BANDWIDTH_FACTORS_SETUP,	"Bandwidth factors setup",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 6. Waveform Section:
    RegisterPropertyName (VI_PR_WAVEFORM_LOAD,			"Waveform load",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_WAVEFORM_PREPARE,		"Waveform prepare",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_WAVEFORM_START,			"Waveform start",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_WAVEFORM_DELETE,		"Waveform delete",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_WAVEFORM_SETUP_READ,	"Waveform setup read",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 7. Misc Section:
    RegisterPropertyName (VI_PR_RAILSV_SETUP,			"Rails V setup",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_KELVIN_ALARM_SETUP, "Kelvin Alarm setup", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 8. Transient Detect Section:
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_SETUP,	"Transient detect setup", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 9. Focus calibration  Definition / Control Section:
    RegisterPropertyName (VI_PR_CALIBRATION, "Focus Calibration", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_CALIBRATION_NO_PIN, "Focus Calibration pinless", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // II. Individual Properties

    // 1. Config Section:
    RegisterPropertyName (VI_PR_CONFIG_V,			"Config V",	  				"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_CONFIG_V_MIN,		"Config V Min",	  			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_CONFIG_V_CHANNEL_LIMIT, "Config V Channel Limit",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    
    RegisterPropertyName (VI_PR_CONFIG_I,			"Config I",	  				"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_CONFIG_I_MIN,		"Config I Min",	  			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_CONFIG_I_CHANNEL_LIMIT, "Config I Channel Limit",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    
    RegisterPropertyName (VI_PR_CONFIG_MODE,		"Config Mode",	  			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_CONNECT_PATH,		"Connect Path",				"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);

    // 2. Connect Section:
    RegisterPropertyName (VI_PR_HS_CONNECT_MODE,	"High Sense Connect Mode",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_LS_CONNECT_MODE,	"Low Sense Connect Mode",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MS_CONNECT,			"Measure Sense Connect State", 	"",UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MS_CONNECT_MODE,	"Measure Sense Connect Mode", 	"",UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_GUARD_DISCONNECT_MODE,	"Guard Disconnect Mode",	"",UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_SWITCH_MODE,		"Switch Mode",  			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_GATE_STATE,			"Gate State",  		 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_GATE_MODE,			"Gate Mode",  		 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_GATE_TIME,			"Gate Time",  		 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_CONNECT_STATE_ABUS,   	 	"Connect State ABUS",   	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);

    // 3. Trigger Section:
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_STATUS_START,		"Measure Trigger Start Status", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_STATUS_STEP,		"Measure Trigger Step Status",  "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_SYNCREF_START,		"Measure Trigger Start SyncRef", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
	RegisterPropertyName (VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,		"Measure Trigger Step SyncRef", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,	"Measure Trigger SyncRef Line Start ",	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,	"Measure Trigger SyncRef Line Step",	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TRIGGER_DELAY,			"Measure Trigger Delay",  		"s",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_STATUS_START,	"Source Trigger Start Status", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_STATUS_STEP,		"Source Trigger Step Status",  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_STATUS_GATE,		"Source Trigger Gate Status",  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_START,		"Source Trigger Start SyncRef",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_STEP,		"Source Trigger Step SyncRef",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_GATE,		"Source Trigger Gate SyncRef",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START,	"Source Trigger SyncRef Line Start", "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP,	"Source Trigger SyncRef Line Step",	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
    RegisterPropertyName (VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_GATE,	"Source Trigger SyncRef Line Gate",		"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);

    // 4. Force Section:
    RegisterPropertyName (VI_PR_VFORCE,        			"Force V",				"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOLTAGE);
    RegisterPropertyName (VI_PR_VFORCE_VIS,     		"Force V for VIS Mode", "V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOLTAGE);
	RegisterPropertyName (VI_PR_VFORCE_PAS,     		"Force V for PAS Mode", "V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOLTAGE);
    RegisterPropertyName (VI_PR_VFORCE_RANGE,       	"Force V Range",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_VFORCE_RANGE_VIS,       "Force V Range for VIS Mode",	"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_VFORCE_RANGE_PAS,       "Force V Range for PAS Mode",	"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_IFORCE,        			"Force I",				"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_CURRENT);
    RegisterPropertyName (VI_PR_IFORCE_RANGE,      	 	"Force I Range",		"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	RegisterPropertyName (VI_PR_FORCE_TYPE,         	"Force type",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_ICLAMP_MIN,       		"I Clamp Min",			"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_CURRENT);
    RegisterPropertyName (VI_PR_ICLAMP_MAX,       		"I Clamp Max",			"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_CURRENT);
    RegisterPropertyName (VI_PR_VCLAMP_MIN,       		"V Clamp Min",			"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOLTAGE);
    RegisterPropertyName (VI_PR_VCLAMP_MAX,       		"V Clamp Max",			"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOLTAGE);

    // 5. Measure Section:
    RegisterPropertyName (VI_PR_MEASURE_INITIALIZE,		"Measure Initialize",  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_MEASURE_INITIALIZE_HW,	"Measure Initialize HW", "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_MEASURE_CLEAR,			"Measure Clear",  	  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_INVALID_MEASURE_VALUE,	"Invalid Measure Value", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_TYPE,			"Measure Type",	  		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_STARTED,		"Measure Started",	  	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_VRANGE,			"Measure V Range",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_IRANGE,			"Measure I Range",		"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_MODE,			"Measure Mode",	  		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_SAMPLES,		"Measure Samples",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT,	"Measure Samples Average Count", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_DELAY,			"Measure Delay",  		"s",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_FILTER_TYPE,	"Measure Filter Type",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_FILTER_FREQUENCY,"Measure Filter Frequency",	"Hz",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_METHOD,			"Measure Method",		"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
    RegisterPropertyName (VI_PR_READ_MEASURE_AVERAGE,   "Read Measure Average", "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_READ_MEASURE_AVERAGE_HW,"Read Measure Average HW", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_READ_MEASURE_SAMPLES,   "Read Measure Samples", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D); //cannot have cache
    RegisterPropertyName (VI_PR_READ_MEASURE_COUNT,    	"Read Measure Count", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_MEASURE_MIN_DELAY,	    "Measure Min Delay",	"s",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_READ_MEASURE_WAVEFORM_COUNT, "Read Measure Waveform Count", 	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_READ_MEASURE_WAVEFORM,	     "Read Measure Waveform",		"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_READ_LEAKAGE_RESULT,	     "Read Leakage Result",		"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // 6. Ripple Section:
    RegisterPropertyName (VI_PR_RIPPLE_CONNECT_PATH,	"Ripple Connect Path",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_RIPPLE_MODE,			"Ripple Mode",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_RIPPLE_GAIN,       		"Ripple Gain",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    // 7. Compensation Section:
    RegisterPropertyName (VI_PR_DEFAULT_BANDWIDTH, 		"Default Bandwidth ",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_BANDWIDTH_FREQUENCY,	"Bandwidth Frequency",	"H",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_COMPENSATIONV_CLOAD,	"Compensation V CLoad", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D); 
    RegisterPropertyName (VI_PR_COMPENSATIONV_TYPE, 	"Compensation V Type",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D); 
    RegisterPropertyName (VI_PR_BANDWIDTH_T1,			"Bandwidth T1",	  		"s",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_BANDWIDTH_T2, 			"Bandwidth T2", 		"s",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D); 
    RegisterPropertyName (VI_PR_BANDWIDTH_GAIN, 		"Bandwidth Gain", 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_AMMETER_COMPENSATION,	"Ammeter Compensation", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);

    // 8. Waveform Section:
    RegisterPropertyName (VI_PR_WAVEFORM_SAMPLES,		"Waveform samples", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_WAVEFORM_RANGE,			"Waveform range", 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_WAVEFORM_SAMPLE_RATE,	"Waveform sample rate",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_WAVEFORM_LOOP_COUNT,	"Waveform loop count", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (VI_PR_WAVEFORM_STOP,			"Waveform stop", 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    // 9. Misc Section:
    RegisterPropertyName (VI_PR_TIMEOUT,				"Timeout",          	"s",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName (VI_PR_WAIT,    				"Wait",      			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_WAIT_FOR_CHARGE,  		"Wait for charge",      "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_CHARGE_WAIT_THRESHOLD,	"Charge Wait Threshold", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_ALARM_STATUS,  			"Alarm Status",       	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_MANAGE_ALARM,  			"Manage Alarm",       	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_VRAIL_MAX, 				"VRails Max", 		  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);   
    RegisterPropertyName (VI_PR_VRAIL_MIN, 				"VRails Min", 		  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D); 
	RegisterPropertyName (VI_PR_RAILS_MODE,         	"Rails mode",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
	RegisterPropertyName (VI_PR_RAILS_AUTO_ENABLED,    	"Enable Auto Rails",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_INITIALIZE, 			"VI Initialize", 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_INITIALIZE_HW, 			"VI Initialize HW", 	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_DUTY_CYCLE_CREDIT,    	"Duty cycle credit", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_SOURCE, 				"Source Type", 		  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D); 
    RegisterPropertyName (VI_PR_ACCURACY, 				"Accuracy Mode", 	  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D); 
    RegisterPropertyName (VI_PR_READ_OUTPUT_RESISTANCE, "Read output resistance", "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_KELVIN_ALARM_THRESHOLD, "Kelvin Alarm Threshold", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_TEST_KELVIN,  			"Test Kelvin",       	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_TEST_KELVIN_LIMITS,		"Test Kelvin Limits",	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_READ_TEST_KELVIN_INFO,  "Read Test Kelvin info",  "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_READ_TEMPERATURE,       "Read board temperature", "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_READ_POWER,             "Read board power info",  "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_CLEAR_INSTRUMENT_PTR, 	"VI Clear Instrument Pointer", 	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_LOAD_CAL, 	"VI Load Cal", 	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_LVL_INTR,           "LVL_INTR", "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);    
    RegisterPropertyName (VI_PR_MCL_EXEC,           "MCL_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_PT_INTR,            "PT_INTR", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    
    // 10. Transient Detect Section:
	RegisterPropertyName (VI_PR_TRANSIENTDETECT_ENABLE,		"Enable Transient Detect",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_MODE,		"Transient Detect mode",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_TYPE,		"Transient Detect type",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_HILIM,		"TD High Limit", 		  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_LOLIM,		"TD Low Limit", 		  	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT,	"Transient Detect Voltage Limit",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (VI_PR_TRANSIENTDETECT_CURRENT_LIMIT,	"Transient Detect Current Limit",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    // 9. Sequence Definition / Control Section:
    RegisterPropertyName (VI_PR_SEQUENCE_CONTROL,   "Sequencer",         "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Digital resistive load support
    RegisterPropertyName (VI_PR_DIGITAL_LOAD_MODE,  "DIGITAL_LOAD_MODE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (VI_PR_DIGITAL_LOAD_VREF,  "DIGITAL_LOAD_VREF", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    // DCV Dispatcher
    RegisterPropertyName(UTL::VI_PR_DCV_DISPATCH, "3rd party diag dispatch for VI",
                        "",	UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_VCLAMP_ENABLED,  "VI VClamp Enable", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
    RegisterPropertyName (VI_PR_VCLAMP_SINGLE,  "VI VClamp Single", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);

    // Test Time Reduction support (SPR 168892)
    RegisterPropertyName (VI_PR_CFM,                    "Connect,Force,Measure",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Property to initiate various VI Device Setup operations. This is a pin-based property and operates using UTL_DeviceSetupStruct.
    RegisterPropertyName (VI_PR_DEVICE_SETUP, "VI Device Setup",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_SURETEST_SUPPORT, "VI SureTest Support",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_PREPARE_MEASURE_VRANGE,	"Prepare Measure VRange", 	"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (VI_PR_FORCE_CONTROL,	"Force Control", 	"",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName (VI_PR_SET_AUTO_MEASURE_DELAY, "Set Auto Measure Delay", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);

    // Initialize static pointer to waveform manager for VI instrument
    viWaveformManager = UTL_WAVEFORM_MANAGER::GetVIInstance();
	
    // Initialize static pointer to property manager for VI instrument    
    viPropertyManager = GetPropertyManager();
}
