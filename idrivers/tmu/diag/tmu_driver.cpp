//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// tmu_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
#include "tmu_driver.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver pointer
extern TMU_DRIVER* TMUDriver;


//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------

UTL_PROPERTY_MANAGER* 	tmuPropertyManager = NULL;


void TMU_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    // I. Individual Properties for physical drivers
    // 1. Connect Section:
    RegisterPropertyName (TMU_PR_CONNECT_PATH,      "Connect Path",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_RANGE_VMAX,        "Range V Max",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_RANGE_VMIN,        "Range V Min",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);		
    RegisterPropertyName (TMU_PR_FILTER_TYPE,       "Filter Type",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_FILTER_FREQUENCY,  "Filter Frequency",	"Hz",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_RANGE_IMAX,        "Range I Max",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_RANGE_IMIN,        "Range I Min",		"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);		
    // 2. Levels Section:
    RegisterPropertyName (TMU_PR_VOH,        		"Voh",				"V",   	UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);	
    RegisterPropertyName (TMU_PR_VOH_HYST,        	"Voh Hysteresis",	"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_VOL,        		"Vol",				"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);				
    RegisterPropertyName (TMU_PR_VOL_HYST,        	"Vol Hysteresis",	"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);	
    RegisterPropertyName (TMU_PR_VTRIG,        		"Vtrig",			"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_VTRIG_HYST,        "Vtrig Hysteresis",	"V",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    RegisterPropertyName (TMU_PR_IOH,        		"Ioh",				"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_IOH_HYST,        	"Ioh Hysteresis",	"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);    
    RegisterPropertyName (TMU_PR_IOL,        		"Iol",				"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);    
    RegisterPropertyName (TMU_PR_IOL_HYST,        	"Iol Hysteresis",	"A",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
	
    RegisterPropertyName (TMU_PR_CMP_VSTATE,        "Voltage compare state",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);	
    RegisterPropertyName (TMU_PR_CMP_ISTATE,        "Current compare state",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);  
    RegisterPropertyName (TMU_PR_TEST_STATE,        "Test compare state",  		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);        
       			
    // 3. Trigger Section:	
    RegisterPropertyName (TMU_PR_TRIGGER_TYPE,        	"Trigger Type",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_TRIGGER_EDGE,        	"Edge Selection",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);					
    RegisterPropertyName (TMU_PR_TRIGGER_SYNC,			"Trigger SyncRef Name",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
    RegisterPropertyName (TMU_PR_TRIGGER_SYNC_LINE,		"Trigger SyncRef Line",	"",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);    
    
    RegisterPropertyName (TMU_PR_TRIGGER_TIME_DELAY,    "Trigger Time Delay",	"s",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);    	
    RegisterPropertyName (TMU_PR_TRIGGER_EVENT_DELAY,	"Trigger Event Delay",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);	
	
    // 4. Measure Section:
    RegisterPropertyName (TMU_PR_INVALID_MEASURE_VALUE, "Invalid Measure Value","",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_MEASURE_MODE,          "Measure Mode",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);    
    RegisterPropertyName (TMU_PR_SAMPLES,				"Measure Samples",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);  
    RegisterPropertyName (TMU_PR_EVENTS,				"Measure Events",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);          
    RegisterPropertyName (TMU_PR_START_COMPARATOR,      "Start Comparator",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);    
    RegisterPropertyName (TMU_PR_STOP_COMPARATOR,       "Stop Comparator",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);     
    RegisterPropertyName (TMU_PR_START_EDGE,        	"Start Edge",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);  
    RegisterPropertyName (TMU_PR_STOP_EDGE,        		"Stop Edge",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);    
    RegisterPropertyName (TMU_PR_DELAY_DIRECTION,       "Delay Direction",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);    
    RegisterPropertyName (TMU_PR_DIGITIZE_MODE,        	"Digitize Mode",		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);    
    RegisterPropertyName (TMU_PR_MEASURE_TYPE,        	"Measure Type",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_START, 				"TMU Start",			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_TIMEOUT_BOOL,    		"Timeout Value",      	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
	
    RegisterPropertyName (TMU_PR_READ_STATUS,    		"Status",      			"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);   
   
    RegisterPropertyName (TMU_PR_READ_SAMPLES,   	"Read Measured Samples",    		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D); //cannot have cache
    RegisterPropertyName (TMU_PR_READ_AVERAGE,   	"Read Measured Average",    		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);    
    RegisterPropertyName (TMU_PR_READ_MIN,   		"Read Measured Minimum",			"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);	
    RegisterPropertyName (TMU_PR_READ_MAX,   		"Read Measured Maximim",			"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_READ_STDDEV,   	"Read Measured Standard Deviation",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);    
    RegisterPropertyName (TMU_PR_READ_EVENT_COUNT,  "Read Measured Event Count",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
   
    RegisterPropertyName (TMU_PR_MEASURE_TRIGGER_MODE,  "Measure Trigger Mode",	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_DIGITAL_FREQ_COUNT,    "Pulse Count",			"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);   
    RegisterPropertyName (TMU_READ_GATE_TIME,   		"Gate Time",			"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);     
    RegisterPropertyName (TMU_PR_READ_RESOLUTION,   	"Read Resolution",		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D); 				
    // 5. Misc Section:
    RegisterPropertyName (TMU_PR_TIMEOUT,			"Timeout",          "s",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName (TMU_PR_MUX_MODE,    		"Mux Mode",      	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (TMU_PR_PRESCALER,   		"Prescaler Value",	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);	
    RegisterPropertyName (TMU_PR_INITIALIZE, 		"TMU Initialize", 	"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    // II. Structures Properties:
    // 1. Connect Section:
    RegisterPropertyName (TMU_PR_CONNECT_SETUP,      	"Connect Setup",    	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_RANGE_SETUP,      		"Range Setup",    		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);    
    RegisterPropertyName (TMU_PR_FILTER_SETUP,      	"Filter Setup",    		"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // 2. Levels Section:    
    RegisterPropertyName (TMU_PR_VLEVELS_SETUP,      	"Levels V Setup",    	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_ILEVELS_SETUP,      	"Levels I Setup",    	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);   
    RegisterPropertyName (TMU_PR_TEST_CMP_SETUP,   		"Test Compare Setup",   "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // 3. Trigger Section:            
    RegisterPropertyName (TMU_PR_TRIGGER_SETUP,      	"Trigger Setup",    	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);   
    RegisterPropertyName (TMU_PR_TRIGGER_DELAY_SETUP,   "Trigger Delay Setup",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML); 
    // 4. Measure Section:      
    RegisterPropertyName (TMU_PR_MEASURE_SETUP,      	"Measure Setup",    	"",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);   
    RegisterPropertyName (TMU_PR_MEASURE_COUNT_SETUP,   "Measure Count Setup",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML); 

    // DCV Dispatcher
    RegisterPropertyName (TMU_PR_DCV_DISPATCH,          "3rd party diag dispatch for TMU", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Additional properties for ChezPin
    RegisterPropertyName (TMU_PR_VMID,                  "Vmid",                          "V",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (TMU_PR_SETUP_WAVEFORM_MEASURE,"Setup Waveform Measure",         "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_READ_AVERAGE_FOR_TYPE, "Read Waveform Measure Average",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_READ_SAMPLES_FOR_TYPE, "Read Waveform Measure Samples",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_READ_MEASURE_WAVEFORM,         "Read Measure Waveform",         "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_READ_MEASURE_WAVEFORM_COUNT,   "Read Measure Waveform Count",   "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (TMU_PR_READ_REFERENCE_WAVEFORM,       "Read Reference Waveform",       "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (TMU_PR_READ_REFERENCE_WAVEFORM_COUNT, "Read Reference Waveform Count", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (TMU_PR_PATH_DELAY, 	        "Path Delay",                     "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    
    RegisterPropertyName (TMU_PR_SURETEST_SUPPORT, "TMU SureTest Support",  "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Initialize static pointer to property manager for VI instrument    
    tmuPropertyManager = GetPropertyManager();
}

