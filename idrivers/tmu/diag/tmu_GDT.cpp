/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	TMU GDT Instrument Class
//
//
/////////////////////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"


#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

// The syntax generation macros were moved to UnisonGDTSupport.h

//Debug flags
//#define TMU_GDT_DEBUG 
//#define TMU_GDT_DEBUG_APPLY

extern  PinML CurrentTmuTrigPins;
extern  bool  CurrentTmuPinsFromGDT;

namespace
{
	// To fix the Valgrind memory leak issues, need to create these static pointers,
	// initialize to 0 (or NULL) and assign to their corresponding objects.

    // this solution to the valgrind issues will not work. This is a base class, it gets inherited
    // by each hardware specific idriver. These static variables have only a single instance.
    // So these values will be overwritten several times.

	static UTL_GDT_PROPERTY *gdt_results(0);
	//measure setup
	static UTL_GDT_PROPERTY *gdt_measurement_type(0);
	static UTL_GDT_PROPERTY *gdt_measure_mode(0);
	static UTL_GDT_PROPERTY *gdt_pulses_count(0);
	static UTL_GDT_PROPERTY *gdt_samples_in_measurement(0);
	static UTL_GDT_PROPERTY *gdt_mux_mode(0);
	static UTL_GDT_PROPERTY *gdt_value_of_prescaler(0);
	static UTL_GDT_PROPERTY *gdt_digitize_mode(0);
	static UTL_GDT_PROPERTY *gdt_expected_frequency(0);
	static UTL_GDT_PROPERTY *gdt_simulated_value(0);
	static UTL_GDT_PROPERTY *gdt_timeout(0);
	static UTL_GDT_PROPERTY *gdt_timeout_lamp(0);
	//trigger
	static UTL_GDT_PROPERTY *gdt_trigger_type(0);
	static UTL_GDT_PROPERTY *gdt_events_to_skip(0);
	static UTL_GDT_PROPERTY *gdt_time_delay(0);
	static UTL_GDT_PROPERTY *gdt_sync_name(0);
	//freq counter
	static UTL_GDT_PROPERTY *gdt_pulse_count(0);
	static UTL_GDT_PROPERTY *gdt_resolution(0);
	static UTL_GDT_PROPERTY *gdt_gate_time(0);
	static UTL_GDT_PROPERTY *gdt_trigger_mode(0);
	//Start path
	static UTL_GDT_PROPERTY *gdt_start_edge(0);
	static UTL_GDT_PROPERTY *gdt_start_digital_selection(0);
	static UTL_GDT_PROPERTY *gdt_start_digital_comparator(0);
	static UTL_GDT_PROPERTY *gdt_start_digital_pin(0);
	static UTL_GDT_PROPERTY *gdt_start_direct_selection(0);
	static UTL_GDT_PROPERTY *gdt_start_direct_comparator(0);
	static UTL_GDT_PROPERTY *gdt_start_direct_pin(0);
	static UTL_GDT_PROPERTY *gdt_start_level(0);
	static UTL_GDT_PROPERTY *gdt_start_hysteresis(0);
	static UTL_GDT_PROPERTY *gdt_start_filter_type(0);
	static UTL_GDT_PROPERTY *gdt_start_filter_frequency(0);
	static UTL_GDT_PROPERTY *gdt_start_maximum_range(0);
	static UTL_GDT_PROPERTY *gdt_start_minimum_range(0);
	static UTL_GDT_PROPERTY *gdt_start_connect_path(0);
	//Stop path
	static UTL_GDT_PROPERTY *gdt_stop_edge(0);
	static UTL_GDT_PROPERTY *gdt_stop_digital_selection(0);
	static UTL_GDT_PROPERTY *gdt_stop_digital_comparator(0);
	static UTL_GDT_PROPERTY *gdt_stop_digital_pin(0);
	static UTL_GDT_PROPERTY *gdt_stop_direct_selection(0);
	static UTL_GDT_PROPERTY *gdt_stop_direct_comparator(0);
	static UTL_GDT_PROPERTY *gdt_stop_direct_pin(0);
	static UTL_GDT_PROPERTY *gdt_stop_level(0);
	static UTL_GDT_PROPERTY *gdt_stop_hysteresis(0);
	static UTL_GDT_PROPERTY *gdt_stop_filter_type(0);
	static UTL_GDT_PROPERTY *gdt_stop_filter_frequency(0);
	static UTL_GDT_PROPERTY *gdt_stop_maximum_range(0);
	static UTL_GDT_PROPERTY *gdt_stop_minimum_range(0);
	static UTL_GDT_PROPERTY *gdt_stop_connect_path(0);
	//Trig path
	static UTL_GDT_PROPERTY *gdt_trigger_edge(0);
	static UTL_GDT_PROPERTY *gdt_trigger_digital_selection(0);
	static UTL_GDT_PROPERTY *gdt_trigger_digital_pin(0);
	static UTL_GDT_PROPERTY *gdt_trigger_direct_selection(0);
	static UTL_GDT_PROPERTY *gdt_trigger_level(0);
	static UTL_GDT_PROPERTY *gdt_trigger_hysteresis(0);
	static UTL_GDT_PROPERTY *gdt_trigger_filter_type(0);
	static UTL_GDT_PROPERTY *gdt_trigger_filter_frequency(0);
	static UTL_GDT_PROPERTY *gdt_trigger_maximum_range(0);
	static UTL_GDT_PROPERTY *gdt_trigger_minimum_range(0);
	static UTL_GDT_PROPERTY *gdt_trigger_connect_path(0);
	static UTL_GDT_PROPERTY *gdt_trigger_direct_pin(0);

	// Start and Stop Comparator values 
	static UTL_GDT_PROPERTY *gdt_start_comparator_threshold(0);
	static UTL_GDT_PROPERTY *gdt_stop_comparator_threshold(0);

	static UTL_GDT_OPERATION *gdt_initialize(0);
	static UTL_GDT_OPERATION *gdt_start(0);
	static UTL_GDT_OPERATION *gdt_read(0);
}

//-------------------------------------------------------------------------------------------------
// UTL_TMU_GDT_Instrument
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure from the XML files when such a file is selected.
//
int UTL_TMU_GDT_Instrument::Initialize ()   
{
	// Create and register properties by specifying an ID, name, type, 
	// units, editable flag and optional tool tip and property check flags.
	//

//UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
	RegisterProperty (TMU_GDT_PR_RESULTS, gdt_results = new UTL_GDT_PROPERTY ("Results",                GDT_PROPERTY_TYPE_FLOAT,    "",    false,   "Results from last measurement" ));
//measure setup
	RegisterProperty (TMU_GDT_PR_MEASURE_TYPE, gdt_measurement_type = new UTL_GDT_PROPERTY ("Measurement Type",           GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Measurement Type"    ));
	RegisterProperty (TMU_GDT_PR_MEASURE_MODE, gdt_measure_mode = new UTL_GDT_PROPERTY ("Measure Mode",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Voltage or Current"  ));
	RegisterProperty (TMU_GDT_PR_MEASURING_PULSE_COUNT, gdt_pulses_count = new UTL_GDT_PROPERTY ("Pulses Count",     	GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Number of pulses which should be measured in the MeasureFrequencyByCount"   , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_SAMPLES, gdt_samples_in_measurement = new UTL_GDT_PROPERTY ("Samples in Measurement",     GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Total Number of samples in a Measurement" ));
	RegisterProperty (TMU_GDT_PR_MUX_MODE, gdt_mux_mode = new UTL_GDT_PROPERTY ("Mux Mode",                   GDT_PROPERTY_TYPE_ENUM,     NULL,  false,   "Mux Mode"             , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_PRESCALER, gdt_value_of_prescaler = new UTL_GDT_PROPERTY ("Value of Prescaler",         GDT_PROPERTY_TYPE_UINT,     NULL,  false,   "Value of prescaler"   , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_DIGITIZE_MODE, gdt_digitize_mode = new UTL_GDT_PROPERTY ("Digitize Mode", GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Absolute or Relative" , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_EXPECTED_FREQ, gdt_expected_frequency = new UTL_GDT_PROPERTY ("Expected Frequency",         GDT_PROPERTY_TYPE_FLOAT,    "Hz",  true,    "Defines Mux Mode and Prescaler" , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_MEASURE_SIMULATED_VALUE, gdt_simulated_value = new UTL_GDT_PROPERTY ("Simulated Value",		GDT_PROPERTY_TYPE_DOUBLE,	NULL,	true,	"Value to use for simulated reading" ) );
	RegisterProperty (TMU_GDT_PR_TIMEOUT, gdt_timeout = new UTL_GDT_PROPERTY ("Timeout",        GDT_PROPERTY_TYPE_DOUBLE,  "s",  true, "Timeout (0 to disable timeout)" ) );
	RegisterProperty (TMU_GDT_PR_TIMEOUT_LAMP, gdt_timeout_lamp = new UTL_GDT_PROPERTY ("Timeout Lamp",   GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"timeout occurred if red" ) );
//trigger
	RegisterProperty (TMU_GDT_PR_TRIGGER_TYPE, gdt_trigger_type = new UTL_GDT_PROPERTY ("Trigger Type",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Type" ));
	RegisterProperty (TMU_GDT_PR_EVENT_SKIP, gdt_events_to_skip = new UTL_GDT_PROPERTY ("Events to Skip",         	GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Total Number of events to skip in a Measurement" ));
	RegisterProperty (TMU_GDT_PR_TIME_DELAY, gdt_time_delay = new UTL_GDT_PROPERTY ("Time Delay",                 GDT_PROPERTY_TYPE_DOUBLE,   "s",   true,    "Time delay for a measurement" ));
	RegisterProperty (TMU_GDT_PR_SYNC_REF, gdt_sync_name = new UTL_GDT_PROPERTY ("Sync Name",           GDT_PROPERTY_TYPE_STRING,   NULL,  true,    "SyncRef for Measure Trigger " ));

//freq counter
	RegisterProperty (TMU_GDT_PR_PULSE_COUNT,  gdt_pulse_count = new UTL_GDT_PROPERTY ("Pulse Count",                GDT_PROPERTY_TYPE_UINT,    "",    false,    "Pulse Count " ));
	RegisterProperty (TMU_GDT_PR_RESOLUTION,   gdt_resolution = new UTL_GDT_PROPERTY ("Resolution",                 GDT_PROPERTY_TYPE_FLOAT,    "Hz",    false,    "Resolution"   ));
	RegisterProperty (TMU_GDT_PR_GATE_TIME,    gdt_gate_time = new UTL_GDT_PROPERTY ("Gate Time",                  GDT_PROPERTY_TYPE_FLOAT,    "s",    false,    "Gate Time"    ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_MODE, gdt_trigger_mode = new UTL_GDT_PROPERTY ("Trigger Mode",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Mode" ));

//Start path
	RegisterProperty (TMU_GDT_PR_START_EDGE, gdt_start_edge = new UTL_GDT_PROPERTY ("Start Edge",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Edge"                 , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_DIGITAL_SEL, gdt_start_digital_selection = new UTL_GDT_PROPERTY ("Start Digital Selection",    GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
	RegisterProperty (TMU_GDT_PR_START_DIGITAL_COMPARATOR, gdt_start_digital_comparator = new UTL_GDT_PROPERTY ("Start Digital Comparator",   GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Comparator"           , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_DIGITAL_PIN, gdt_start_digital_pin = new UTL_GDT_PROPERTY ("Start Digital Pin", GDT_PROPERTY_TYPE_STRING,   NULL,  true,    "Digital Pin  "              , PROP_CHECK_OFF ));

	RegisterProperty (TMU_GDT_PR_START_DIRECT_SEL, gdt_start_direct_selection = new UTL_GDT_PROPERTY ("Start Direct Selection",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
	RegisterProperty (TMU_GDT_PR_START_DIRECT_COMPARATOR, gdt_start_direct_comparator = new UTL_GDT_PROPERTY ("Start Direct Comparator",    GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Comparator"           , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_DIRECT_PIN, gdt_start_direct_pin = new UTL_GDT_PROPERTY ("Start Direct Pin",           GDT_PROPERTY_TYPE_STRING,   NULL,  true,    "Direct Pin  "               , PROP_CHECK_OFF ));

	RegisterProperty (TMU_GDT_PR_START_THRESHOLD, gdt_start_level = new UTL_GDT_PROPERTY ("Start Level",                GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Level"                , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_HYSTERESIS, gdt_start_hysteresis = new UTL_GDT_PROPERTY ("Start Hysteresis",           GDT_PROPERTY_TYPE_DOUBLE,    "",    true,    "Start Hysteresis"           , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_FILTER_TYPE, gdt_start_filter_type = new UTL_GDT_PROPERTY ("Start Fitler Type",          GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Fitler Type"          , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_FILTER_FREQUENCY, gdt_start_filter_frequency = new UTL_GDT_PROPERTY ("Start Filter Frequency",     GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Filter Frequency"     , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_RANGE_MAX, gdt_start_maximum_range = new UTL_GDT_PROPERTY ("Start Maximum Range",        GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Maximum Range"        , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_RANGE_MIN, gdt_start_minimum_range = new UTL_GDT_PROPERTY ("Start Minimum Range",        GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Minimum Range"        , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_START_CONNECT_PATH, gdt_start_connect_path = new UTL_GDT_PROPERTY ("Start Connect Path",         GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Connect Path"         , PROP_CHECK_OFF ));

//Stop path
	RegisterProperty (TMU_GDT_PR_STOP_EDGE,  gdt_stop_edge = new UTL_GDT_PROPERTY ("Stop Edge",                 GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Edge"                  , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_SEL, gdt_stop_digital_selection = new UTL_GDT_PROPERTY ("Stop Digital Selection",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
	RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, gdt_stop_digital_comparator = new UTL_GDT_PROPERTY ("Stop Digital Comparator", GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Comparator"            , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_PIN, gdt_stop_digital_pin = new UTL_GDT_PROPERTY ("Stop Digital Pin",          GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Digital Pin  "              , PROP_CHECK_OFF ));

	RegisterProperty (TMU_GDT_PR_STOP_DIRECT_SEL, gdt_stop_direct_selection = new UTL_GDT_PROPERTY ("Stop Direct Selection",      GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
	RegisterProperty (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, gdt_stop_direct_comparator = new UTL_GDT_PROPERTY ("Stop Direct Comparator",     GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Comparator"            , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_DIRECT_PIN, gdt_stop_direct_pin = new UTL_GDT_PROPERTY ("Stop Direct Pin",            GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Direct Pin  "               , PROP_CHECK_OFF ));

	RegisterProperty (TMU_GDT_PR_STOP_THRESHOLD, gdt_stop_level = new UTL_GDT_PROPERTY ("Stop Level",                 GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Level"                 , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_HYSTERESIS, gdt_stop_hysteresis = new UTL_GDT_PROPERTY ("Stop Hysteresis",            GDT_PROPERTY_TYPE_DOUBLE,    "",    true,    "Stop Hysteresis"            , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_FILTER_TYPE, gdt_stop_filter_type = new UTL_GDT_PROPERTY ("Stop Fitler Type",           GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Fitler Type"           , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_FILTER_FREQUENCY, gdt_stop_filter_frequency = new UTL_GDT_PROPERTY ("Stop Filter Frequency",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Filter Frequency"      , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_RANGE_MAX, gdt_stop_maximum_range = new UTL_GDT_PROPERTY ("Stop Maximum Range",         GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Maximum Range"         , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_RANGE_MIN, gdt_stop_minimum_range = new UTL_GDT_PROPERTY ("Stop Minimum Range",         GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Minimum Range"         , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_STOP_CONNECT_PATH, gdt_stop_connect_path = new UTL_GDT_PROPERTY ("Stop Connect Path",          GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Connect Path"          , PROP_CHECK_OFF ));

//Trig path
	RegisterProperty (TMU_GDT_PR_TRIGGER_EDGE, gdt_trigger_edge = new UTL_GDT_PROPERTY ("Trigger Edge",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Edge"               , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_DIGITAL_SEL, gdt_trigger_digital_selection = new UTL_GDT_PROPERTY ("Trigger Digital Selection",  GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
	RegisterProperty (TMU_GDT_PR_TRIGGER_DIGITAL_PIN, gdt_trigger_digital_pin = new UTL_GDT_PROPERTY ("Trigger Digital Pin",        GDT_PROPERTY_TYPE_STRING,   NULL,  true,   "Digital Pin  "              , PROP_CHECK_OFF ));

	RegisterProperty (TMU_GDT_PR_TRIGGER_DIRECT_SEL, gdt_trigger_direct_selection = new UTL_GDT_PROPERTY ("Trigger Direct Selection",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
	RegisterProperty (TMU_GDT_PR_TRIGGER_THRESHOLD, gdt_trigger_level = new UTL_GDT_PROPERTY ("Trigger Level",              GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Level"              , PROP_CHECK_OFF )); 
	RegisterProperty (TMU_GDT_PR_TRIGGER_HYSTERESIS, gdt_trigger_hysteresis = new UTL_GDT_PROPERTY ("Trigger Hysteresis",         GDT_PROPERTY_TYPE_DOUBLE,    "",    true,    "Trigger Hysteresis"         , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_FILTER_TYPE, gdt_trigger_filter_type = new UTL_GDT_PROPERTY ("Trigger Fitler Type",        GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Fitler Type"        , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, gdt_trigger_filter_frequency = new UTL_GDT_PROPERTY ("Trigger Filter Frequency",   GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Filter Frequency"   , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_RANGE_MAX, gdt_trigger_maximum_range = new UTL_GDT_PROPERTY ("Trigger Maximum Range",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Maximum Range"      , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_RANGE_MIN, gdt_trigger_minimum_range = new UTL_GDT_PROPERTY ("Trigger Minimum Range",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Minimum Range"      , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_CONNECT_PATH, gdt_trigger_connect_path = new UTL_GDT_PROPERTY ("Trigger Connect Path",       GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Connect Path"       , PROP_CHECK_OFF ));
	RegisterProperty (TMU_GDT_PR_TRIGGER_DIRECT_PIN, gdt_trigger_direct_pin = new UTL_GDT_PROPERTY ("Trigger Direct Pin",         GDT_PROPERTY_TYPE_STRING,   NULL,  true,   "Direct Pin  "               , PROP_CHECK_OFF ));

// Start and Stop Comparator values 
	RegisterProperty (TMU_GDT_PR_START_COMPARATOR_THRESHOLD, gdt_start_comparator_threshold = new UTL_GDT_PROPERTY ("Start Comparator Threshold", GDT_PROPERTY_TYPE_DOUBLE,   "V",  true,    "Comparator Threshold  "));
	RegisterProperty (TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD, gdt_stop_comparator_threshold = new UTL_GDT_PROPERTY ("Stop Comparator Threshold", GDT_PROPERTY_TYPE_DOUBLE,   "V",  true,    "Comparator Threshold  "));

	// To fix the Valgrind memory leak issue, the pointers to the following UTL_GDT_OPERATION objects
	// that are not NULL must be deleted before reassigning to the new object.

    // TODO: Deleting these pointers will cause some GDTs to crash on program load.
    // The static variables in use here are in the base class. There are multiple derived classes. So this code
    // will be run multiple times. By deleting these members you are deleting objects actively in use by the
    // GDT infrastructure and the code will crash.
	// if (gdt_initialize != NULL) delete gdt_initialize;
	RegisterOperation (TMU_GDT_OP_INITIALIZE,   gdt_initialize = new UTL_GDT_OPERATION ( "Initialize" ));
	// if (gdt_start != NULL) delete gdt_start;
	RegisterOperation (TMU_GDT_OP_MEASURE_START, gdt_start = new UTL_GDT_OPERATION ( "Start"      ));
	// if (gdt_read != NULL) delete gdt_read;
	RegisterOperation (TMU_GDT_OP_MEASURE_READ,  gdt_read = new UTL_GDT_OPERATION ( "Read"       ));

#if 0		//	intended as an example only

	// Create and register graphic tags.
	//
	RegisterGraphicTag (TMU_GDT_TAG_TEXT1, new UTL_GDT_GRAPHIC_TAG ( "TEXT1", true, COLOR_BLACK ) ); // name, visible, color

#endif
	InitializeSpecific();		//	defined by each physical driver GDT instrument
	return 0;
}

//------------------------------------------------------------------------------------------------------------
//                                   Initialize Specific
//------------------------------------------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////////
//
//	Following is not intended to be instantiated or used as this is a generic instrument and 
//	GDT instruments are created from physical instruments. This is here as an example only.
//
//	Note : Call to GetHardwareType() should fail as generic drivers do not have hardware types.
//
void UTL_TMU_GDT_Instrument::InitializeSpecific( void )
{
	const   char    *xmlFile = "TMU_general.xml" ;

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( TMU_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_TMU_Link", xmlFile, "TMU", GetHardwareType() ) ); 

	//	register the all possible enum values for this physical GDT instrument

	//	Measure type enums
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  0,  "TMU_MEASURE_FREQUENCY",        TMU_MEASURE_FREQUENCY );    
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  1,  "TMU_MEASURE_DUTY_CYCLE",       TMU_MEASURE_DUTY_CYCLE );           
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  2,  "TMU_MEASURE_PERIOD",           TMU_MEASURE_PERIOD );           
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  3,  "TMU_MEASURE_DELAY",            TMU_MEASURE_DELAY );        
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  4,  "TMU_MEASURE_RISE_TIME",        TMU_MEASURE_RISE_TIME );    
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  5,  "TMU_MEASURE_FALL_TIME",        TMU_MEASURE_FALL_TIME );            
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  6,  "TMU_MEASURE_DIGITIZED",        TMU_MEASURE_DIGITIZED );            
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  7,  "TMU_MEASURE_PULSE_WIDTH",      TMU_MEASURE_PULSE_WIDTH );      
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  8,  "TMU_MEASURE_FREQUENCY_COUNTER",TMU_MEASURE_FREQUENCY_COUNTER );
	//	Measure mode enums
	LoadEnum( TMU_GDT_PR_MEASURE_MODE,  0,  "TMU_MEASURE_VOLTAGE",  TMU_MEASURE_VOLTAGE );  
	LoadEnum( TMU_GDT_PR_MEASURE_MODE,  1,  "TMU_MEASURE_CURRENT",  TMU_MEASURE_CURRENT );  

	//	digitize mode enums
	LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,     0,  "TMU_DIGITIZE_ABSOLUTE",  TMU_DIGITIZE_ABSOLUTE );  
	LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,     1,  "TMU_DIGITIZE_RELATIVE",  TMU_DIGITIZE_RELATIVE );  

	//	trigger type enums
	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  0,  "TMU_TRIGGER_IMMEDIATE",  TMU_TRIGGER_IMMEDIATE );  
	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  1,  "TMU_TRIGGER_ON_PIN",     TMU_TRIGGER_ON_PIN );
	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  2,  "TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );

	//	trigger mode enums
	LoadEnum( TMU_GDT_PR_TRIGGER_MODE,  0,  "TMU_TRIGGER_NOW",  TMU_TRIGGER_NOW );  
	LoadEnum( TMU_GDT_PR_TRIGGER_MODE,  1,  "TMU_TRIGGER_START",TMU_TRIGGER_START );

	//start edge enums
	LoadEnum( TMU_GDT_PR_START_EDGE,    0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
	LoadEnum( TMU_GDT_PR_START_EDGE,    1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//start digital comparator enums
	LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,  0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
	LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,  1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

	//start direct comparator enums
	LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
	LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

	//start filter  enums
	LoadEnum( TMU_GDT_PR_START_FILTER_TYPE,     0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
	LoadEnum( TMU_GDT_PR_START_FILTER_TYPE,     1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//start connect  enums
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );


	//stop edge enums
	LoadEnum( TMU_GDT_PR_STOP_EDGE,     0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
	LoadEnum( TMU_GDT_PR_STOP_EDGE,     1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//stop digital comparator enums
	LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
	LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

	//stop direct comparator enums
	LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
	LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );

	//stop filter  enums
	LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE,  0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
	LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE,  1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//stop connect  enums
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );


	//trigger edge enums
	LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
	LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//trigger filter  enums
	LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE,   0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
	LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE,   1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//trigger connect  enums
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );

}

//extern void GetAssociatedPins(const PinM& pin, PinM& StartPin,  PinM& StopPin,  PinM& TrigPin);
//bool FindIndexOfPin(const PinM& pin, const utl_IPinML& TestPins, const utl_IPinML& RefPins, const utl_IPinML& TrigPins, SITE& site, int& pinIdx)
bool UTL_TMU_GDT_Instrument::FindIndexOfPin(const PinM& pin, const PinML& TestPins, const PinML& RefPins, const PinML& TrigPins, SITE& site, int& pinIdx) 
    {
    
    PinML temp_ml; 
    StringS pname, myPname;
    utl_IPinMLIter    testpiter, refpiter, trigpiter;
    
    if (TestPins.GetNumPins() > 0)
        {
        // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
        if (TestPins.Valid())
            {
            const utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        
            for (testpiter = iTestPins.Begin(); !testpiter.End() ;  testpiter++ )
                {
#ifdef TMU_GDT_DEBUG
                printf("Inside FindIndexOfPin \n");
#endif
                temp_ml = UTL_GetPinMLFromPgid((*testpiter).GetPgid());
                if ((temp_ml.GetNumPins() > 0))
                    {
                    pname = temp_ml[0].GetName();
                    }
#ifdef TMU_GDT_DEBUG
                printf("Inside FindIndexOfPin TestPinName =");
                pname.Print();
                printf("      Inside FindIndexOfPin PinName =");
#endif
                myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
                myPname.Print();
                printf("\n");
#endif
                if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                    {
                    site     = (*testpiter).GetSite();
                    pinIdx   = (*testpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                    printf("start pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                    return true;
                    }                   
                }
            }
        }

   
   if (RefPins.GetNumPins() > 0)
       {
       // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
       if (RefPins.Valid())
           {
           const utl_IPinML iRefPins = UTL_GetInternalPinML(RefPins);
           
           for (refpiter = iRefPins.Begin(); !refpiter.End() ;  refpiter++ )
               {
               temp_ml = UTL_GetPinMLFromPgid((*refpiter).GetPgid());
               if ((temp_ml.GetNumPins() > 0))
                   {
                   pname = temp_ml[0].GetName();
                   }
#ifdef TMU_GDT_DEBUG
               printf("Inside FindIndexOfPin RefPinName =");
               pname.Print();
               printf("      Inside FindIndexOfPin PinName =");
#endif
               myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
               myPname.Print();
               printf("\n");
#endif
               
               if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                   {
                   site     = (*refpiter).GetSite();
                   pinIdx   = (*refpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                   printf("ref pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                   return true;
                   }
               
               }
           }
       }


   if (TrigPins.GetNumPins() > 0)
       {
       // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
       if (TrigPins.Valid())
           {
           const utl_IPinML iTrigPins = UTL_GetInternalPinML(TrigPins);
           
           for (trigpiter = iTrigPins.Begin(); !trigpiter.End() ;  trigpiter++ )
               {
               temp_ml = UTL_GetPinMLFromPgid((*trigpiter).GetPgid());
               if ((temp_ml.GetNumPins() > 0))
                   {
                   pname = temp_ml[0].GetName();
                   }
#ifdef TMU_GDT_DEBUG
               printf("Inside FindIndexOfPin TrigPinName =");
               pname.Print();
               printf("      Inside FindIndexOfPin PinName =");
#endif
               myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
               myPname.Print();
               printf("\n");		
#endif
               if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                   {
                   site     = (*trigpiter).GetSite();
                   pinIdx   = (*trigpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                   printf("trig pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                   return true;
                   }
               
               }
           }
       }
#ifdef TMU_GDT_DEBUG
   printf("nothing found \n");
#endif
   return false;
   
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
//------------------------------------------------------------------------------------------------------------
//                                   Get Properties
//------------------------------------------------------------------------------------------------------------
void UTL_TMU_GDT_Instrument::GetProperties (const PinML& pins)
{
#ifdef TMU_GDT_DEBUG
	printf("Inside GetProperties \n");
#endif
	// Read the data from the driver and pass it to GDT only for the 
	// properties that are valid for the current XML/HW type:
	//

	int npins = pins.GetNumPins();
	int idx;

	FloatM SimVal = 0.0;
	//	Results
	// 

	if (PropertyExists(TMU_GDT_PR_MEASURE_MODE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_MEASURE_MODE exists <%d>\n", TMU_GDT_PR_MEASURE_MODE);
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_MODE, pins, UTL::TMU.GetMeasureMode(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_MEASURE_MODE doesnt exist!  \n");
#endif
	}


	if (PropertyExists(TMU_GDT_PR_MEASURE_TYPE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_MEASURE_TYPE exists <%d>\n", TMU_GDT_PR_MEASURE_TYPE);   
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins, UTL::TMU.GetMeasurementType(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_MEASURE_TYPE doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_SAMPLES))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_SAMPLES exists <%d>\n", TMU_GDT_PR_SAMPLES);
#endif
		SetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, pins, UTL::TMU.GetMeasureSamples(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_SAMPLES doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_TIMEOUT))
	{
		FloatM1D tmo( npins, (float)(UTL::TMU.GetTimeout()) );
		SetPropertyValueFloatM1D (TMU_GDT_PR_TIMEOUT, pins, tmo );
	}

	/*if (PropertyExists(TMU_GDT_PR_EXPECTED_FREQ))
	{
#ifdef TMU_GDT_DEBUG
		printf( "   TMU_GDT_PR_EXPECTED_FREQ exists <%d>\n", TMU_GDT_PR_EXPECTED_FREQ);
#endif
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_EXPECTED_FREQ doesnt exist!\n");
#endif
	}*/

	if (PropertyExists(TMU_GDT_PR_MUX_MODE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_MUX_MODE exists <%d>\n", TMU_GDT_PR_MUX_MODE);
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_MUX_MODE, pins, UTL::TMU.GetMuxMode(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_MUX_MODE doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_PRESCALER))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_PRESCALER exists <%d>\n", TMU_GDT_PR_PRESCALER);
#endif
		SetPropertyValueUnsignedM1D (TMU_GDT_PR_PRESCALER, pins, UTL::TMU.GetPrescaler(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_PRESCALER doesnt exist!\n");
#endif
	}


	if (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_DIGITIZE_MODE exists <%d>\n", TMU_GDT_PR_DIGITIZE_MODE);
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, pins, UTL::TMU.GetDigitizeMode(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_DIGITIZE_MODE doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_TRIGGER_TYPE exists <%d>\n", TMU_GDT_PR_TRIGGER_TYPE);
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, pins, UTL::TMU.GetTriggerType(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_TRIGGER_TYPE doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_EVENT_SKIP))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_EVENT_SKIP exists <%d>\n", TMU_GDT_PR_EVENT_SKIP);
#endif
		SetPropertyValueUnsignedM1D (TMU_GDT_PR_EVENT_SKIP, pins, UTL::TMU.GetTriggerEventDelay(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_EVENT_SKIP doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_TIME_DELAY))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_TIME_DELAY exists <%d>\n", TMU_GDT_PR_TIME_DELAY);
#endif
		SetPropertyValueFloatM1D (TMU_GDT_PR_TIME_DELAY, pins, UTL::TMU.GetTriggerTimeDelay(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_TIME_DELAY doesnt exist!\n");
#endif
	}

	if (PropertyExists (TMU_GDT_PR_SYNC_REF))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_SYNC_REF exists <%d>\n", TMU_GDT_PR_SYNC_REF);
#endif
		SetPropertyValueStringM1D (TMU_GDT_PR_SYNC_REF, pins, UTL::TMU.GetTriggerSyncRef(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_SYNC_REF doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_TRIGGER_MODE))
	{
#ifdef TMU_GDT_DEBUG
		printf( "    TMU_GDT_PR_TRIGGER_MODE exists <%d>\n", TMU_GDT_PR_TRIGGER_MODE);
#endif
		SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_MODE, pins, UTL::TMU.GetTriggerMode(pins));
	} else
	{
#ifdef TMU_GDT_DEBUG
		printf( " TMU_GDT_PR_TRIGGER_MODE doesnt exist!\n");
#endif
	}

	if (PropertyExists(TMU_GDT_PR_MEASURING_PULSE_COUNT))
	{
	}

	TMUMeasureTypeM1D measType = UTL::TMU.GetMeasurementType(pins);
	TMUTriggerTypeM1D TriggerType = UTL::TMU.GetTriggerType(pins);
	// Check if specific properties have new values for the given pin, then modify the data or the state of the related properties 
	// accordigly. If a property does not exist for the given pin  PropertyHasNewValue should return false.
	//
	// Here we need to get the TestPins, Reference Pins and Trigger pins so we can update the corresponding properties.
	// retrieve start stop and trig for current pin PinM StartPin, StopPin, TrigPin;
	// GetAssociatedPins(pin, StartPin, StopPin, TrigPin);
	// 
	// 
    PinML StopPins = PinML(pins);
    PinML StartPins = PinML(pins);
	if ( PropertyExists (TMU_GDT_PR_MEASURE_TYPE) )
		for ( idx = 0; idx < npins; idx++)
		{
			TMUMeasureTypeS measurementType =
						(UTL::TMU_MEASURE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pins[idx] );
			if( measurementType == TMU_MEASURE_DELAY)
			{
				PinM refPin = UTL::TMU.GetMeasureRefPin( pins[idx] );
				if( refPin != UTL_VOID )
					StartPins[idx] = refPin;
			}
		}

	PinML tmpTrigPins = UTL_VOID;
	
	TMUTriggerTypeS triggerType = UTL_VOID;
	if( PropertyExists (TMU_GDT_PR_TRIGGER_TYPE))
	{
		for ( idx = 0; idx < npins; idx++)
		{	
			triggerType = (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE,pins[idx]);
			PinM trigPin = UTL::TMU.GetMeasureTriggerPin( pins[idx] );
			if (triggerType == TMU_TRIGGER_ON_PIN && trigPin != UTL_VOID)
				tmpTrigPins += trigPin;
			else
				tmpTrigPins += pins[idx];
		}
	}
	else
		tmpTrigPins = pins;

	PinML TrigPins = UTL_VOID;
	for ( idx = 0; idx < npins; idx++)
	{	
		PinM trigPin = UTL::TMU.GetMeasureTriggerPin( pins[idx] );
		if( trigPin != UTL_VOID )
			TrigPins += trigPin;
		else
			TrigPins += tmpTrigPins[idx];
	}
	//if(TrigPins.GetNumPins() <= 0 ) TrigPins = pins;

 
//**********************
//	start path
//**********************
	if (PropertyExists(TMU_GDT_PR_START_EDGE))
	{ SetPropertyValueIntM1D (TMU_GDT_PR_START_EDGE, pins, UTL::TMU.GetStartEdge(pins)); } 

	if (PropertyExists(TMU_GDT_PR_START_DIGITAL_SEL))
	{//  SetPropertyValueIntM1D (TMU_GDT_PR_START_DIGITAL_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
	} 

	if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR))
	{ SetPropertyValueIntM1D (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pins, UTL::TMU.GetStartComparator(pins)); } 

	if (PropertyExists(TMU_GDT_PR_START_DIRECT_SEL))
	{ //SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_SEL, pins, UTL::TMU.GetSomething(pins)); 
	}

//if direct path measurement
	//this property depends on the comparater value
	//check to see if the direct path is selected if its digital ignore this:
	if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
	{ SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_COMPARATOR, pins, UTL::TMU.GetStartComparator(pins)); } 


	if (PropertyExists(TMU_GDT_PR_START_FILTER_TYPE))
	{ SetPropertyValueIntM1D (TMU_GDT_PR_START_FILTER_TYPE, pins, UTL::TMU.GetFilterType(StartPins)); } 


	if (PropertyExists(TMU_GDT_PR_START_FILTER_FREQUENCY))
	{ SetPropertyValueFloatM1D (TMU_GDT_PR_START_FILTER_FREQUENCY, pins, UTL::TMU.GetFilterFrequency(StartPins)); } 


	if (PropertyExists(TMU_GDT_PR_START_RANGE_MAX))
	{ SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MAX, pins, UTL::TMU.GetRangeMax(StartPins)); } 


	if (PropertyExists(TMU_GDT_PR_START_RANGE_MIN))
	{ SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MIN, pins, UTL::TMU.GetRangeMin(StartPins)); } 

	if (PropertyExists(TMU_GDT_PR_START_CONNECT_PATH))
	{ SetPropertyValueIntM1D (TMU_GDT_PR_START_CONNECT_PATH, pins, UTL::TMU.GetConnectPath(StartPins)); } 


//**********************
//	stop path
//**********************
	if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_EDGE, pins, UTL::TMU.GetStopEdge(pins));} 

	if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_SEL))
	{  //SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIGITAL_SEL, pins, ??  ); 
    }
	if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_SEL))
	{  //SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_SEL, pins, ??  ); 
	} 
	if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pins, UTL::TMU.GetStopComparator(pins)); } 

	//check to see if the direct path is selected if its digital ignore this:
	if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pins, UTL::TMU.GetStopComparator(pins)); }

	if (PropertyExists(TMU_GDT_PR_STOP_FILTER_TYPE))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_FILTER_TYPE, pins, UTL::TMU.GetFilterType(pins)); } 

	if (PropertyExists(TMU_GDT_PR_STOP_FILTER_FREQUENCY))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_FILTER_FREQUENCY, pins, UTL::TMU.GetFilterFrequency(pins)); } 


	if (PropertyExists(TMU_GDT_PR_STOP_RANGE_MAX))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MAX, pins, UTL::TMU.GetRangeMax(pins)); } 

	if (PropertyExists(TMU_GDT_PR_STOP_RANGE_MIN))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MIN, pins, UTL::TMU.GetRangeMin(pins)); } 


	if (PropertyExists(TMU_GDT_PR_STOP_CONNECT_PATH))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_CONNECT_PATH, pins, UTL::TMU.GetConnectPath(pins)); } 



//**********************
// trigger path
//**********************
	if (PropertyExists(TMU_GDT_PR_TRIGGER_EDGE))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_EDGE, pins, UTL::TMU.GetTriggerEdge(pins)); } 

	if (PropertyExists(TMU_GDT_PR_TRIGGER_DIRECT_SEL))
	{ // SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_DIGITAL_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
	} 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_DIRECT_SEL))
	{ //  SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_DIRECT_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
	} 

		//check to see if the direct path is selected if its digital ignore this:
		//is trigger voh or vol and select the correct threshold
		// trigger always defaults to VOH we need to use the trigger pin to get this information.
	if (PropertyExists(TMU_GDT_PR_TRIGGER_THRESHOLD))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_THRESHOLD, pins, UTL::TMU.GetVoh(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_HYSTERESIS))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_HYSTERESIS, pins, UTL::TMU.GetVohHysteresis(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_FILTER_TYPE))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_FILTER_TYPE, pins, UTL::TMU.GetFilterType(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pins, UTL::TMU.GetFilterFrequency(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MAX))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MAX, pins, UTL::TMU.GetRangeMax(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MIN))
	{  SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MIN, pins, UTL::TMU.GetRangeMin(TrigPins)); } 


	if (PropertyExists(TMU_GDT_PR_TRIGGER_CONNECT_PATH))
	{  SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_CONNECT_PATH, pins, UTL::TMU.GetConnectPath(TrigPins)); } 


// /////////////////////////////////////////////////////////////////
// ////////////////////////////////////////////////////////////////


	// We read all the properties of those pins and store them here
	//properties that a dependent on these pins are:
	// Edge Selection Start Stop and Trigger
	// Comparator Selection Start and Stop  and separate for digital or direct path
	// Pin Name Start Stop and Trigger    separate for digital or direct path
	// The following are only for direct path selections and should blank or disconcted if not direct path
	// Filter and its frequency
	// Hysteresis
	// Threshold
	// Path
	// Range



//properties that are dependent on other property values
  TMUEdgeTypeM1D StartEdge         = UTL_VOID;
  TMUComparatorM1D StartComparator = UTL_VOID;
  FloatM1D StartVohThres           = UTL_VOID;
  FloatM1D StartVohHyst = UTL_VOID;

  FloatM1D ExpectedFrequency(npins, 0);
  IntM1D measureType = GetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins);
  if (PropertyExists(TMU_GDT_PR_EXPECTED_FREQ))
  {
	  ExpectedFrequency = GetPropertyValueFloatM1D (TMU_GDT_PR_EXPECTED_FREQ, pins);

	  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	  {
		  for (int pIdx = 0; pIdx < npins; pIdx++)
		  {
			  //checking for QTMP expected frequency range
			  if ((ExpectedFrequency[*siter][pIdx] < 0 || ExpectedFrequency[*siter][pIdx] > 1.8e+8) && (GetHardwareType() == 87/*QTMP*/))
				  ExpectedFrequency[*siter][pIdx] = 0.0;
		  }
	  }
	}

  if (PropertyExists(TMU_GDT_PR_START_EDGE))
  {
	  StartEdge = UTL::TMU.GetStartEdge(StartPins);
	  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	  {
		  for (int pIdx = 0; pIdx < npins; pIdx++)
		  {
			  switch((UTL::TMU_MEASURE_TYPE)measureType[*siter][pIdx])
			  {
					case TMU_MEASURE_RISE_TIME:
					{
						StartEdge[ *siter ][ pIdx ] = TMU_RISING_EDGE;
						break;
					}
					case TMU_MEASURE_FALL_TIME:
					{
						StartEdge[ *siter ][ pIdx ] = TMU_FALLING_EDGE;
						break;
					}
			  }
		  }
	  }
  }
  if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR ) || PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
  {
	  StartComparator = UTL::TMU.GetStartComparator(StartPins); //get from cache in case of TMU_MEASURE_PULSE_WIDTH or TMU_MEASURE_DELAY
	  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	  {
		  for (int pIdx = 0; pIdx < npins; pIdx++)
		  {
			  switch((UTL::TMU_MEASURE_TYPE)measureType[*siter][pIdx])
			  {
					case TMU_MEASURE_FREQUENCY:
					{
						StartComparator[ *siter ][ pIdx ] = TMU_CMP_HIGH;
						break;
					}
					case TMU_MEASURE_RISE_TIME:
					{
						StartComparator[ *siter ][ pIdx ] = TMU_CMP_LOW;
						break;
					}
					case TMU_MEASURE_FALL_TIME:
					{
						StartComparator[ *siter ][ pIdx ] = TMU_CMP_HIGH;
						break;
					}
				}
		  }
	  }
  }
  if (PropertyExists(TMU_GDT_PR_START_THRESHOLD ))  StartVohThres = UTL::TMU.GetVoh(StartPins);
  if (PropertyExists(TMU_GDT_PR_START_HYSTERESIS ))  StartVohHyst = UTL::TMU.GetVohHysteresis(StartPins);
  FloatM1D StartVolThres = UTL_VOID;
  FloatM1D StartVolHyst  = UTL_VOID;           
  if (PropertyExists(TMU_GDT_PR_START_THRESHOLD ))  StartVolThres = UTL::TMU.GetVol(StartPins);
  if (PropertyExists(TMU_GDT_PR_START_HYSTERESIS ))  StartVolHyst = UTL::TMU.GetVolHysteresis(StartPins);

  TMUEdgeTypeM1D StopEdge         = UTL_VOID;  //not pin specific
  TMUComparatorM1D StopComparator = UTL_VOID;
  FloatM1D StopVohThres           = UTL_VOID;
  FloatM1D StopVohHyst  = UTL_VOID;       	  
  if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
  {
	  StopEdge = UTL::TMU.GetStopEdge(StopPins);
	  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	  {
		  for (int pIdx = 0; pIdx < npins; pIdx++)
		  {
			  switch((UTL::TMU_MEASURE_TYPE)measureType[*siter][pIdx])
			  {
					case TMU_MEASURE_RISE_TIME:
					{
						StopEdge[ *siter ][ pIdx ] = TMU_RISING_EDGE;
						break;
					}
					case TMU_MEASURE_FALL_TIME:
					{
						StopEdge[ *siter ][ pIdx ] = TMU_FALLING_EDGE;
						break;
					}
			  }
		  }
	  }
  }
  if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR ) || PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
  {
	  StopComparator = UTL::TMU.GetStopComparator(StopPins); //get from cache in case of TMU_MEASURE_PULSE_WIDTH or TMU_MEASURE_DELAY
	  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	  {
		  for (int pIdx = 0; pIdx < npins; pIdx++)
		  {
			  switch((UTL::TMU_MEASURE_TYPE)measureType[*siter][pIdx])
			  {
					case TMU_MEASURE_FREQUENCY:
					{
						StopComparator[ *siter ][ pIdx ] = TMU_CMP_HIGH;
						break;
					}
					case TMU_MEASURE_RISE_TIME:
					{
						StopComparator[ *siter ][ pIdx ] = TMU_CMP_HIGH;
						break;
					}
					case TMU_MEASURE_FALL_TIME:
					{
						StopComparator[ *siter ][ pIdx ] = TMU_CMP_LOW;
						break;
					}
				}
		  }
	  }
  }
  if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD ))  StopVohThres = UTL::TMU.GetVoh(StopPins);
  if (PropertyExists(TMU_GDT_PR_STOP_HYSTERESIS ))  StopVohHyst = UTL::TMU.GetVohHysteresis(StopPins);

  FloatM1D StopVolThres  = UTL_VOID;
  FloatM1D StopVolHyst  = UTL_VOID;           
  if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD ))  StopVolThres = UTL::TMU.GetVol(StopPins);
  if (PropertyExists(TMU_GDT_PR_STOP_HYSTERESIS ))  StopVolHyst = UTL::TMU.GetVolHysteresis(StopPins);


  FloatM1D TrigFilterFreq, TrigThres, TrigHyst, TrigRangeMax, TrigRangeMin;
  if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MAX )) 		 TrigRangeMax   = UTL::TMU.GetRangeMax(TrigPins);
  if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MIN )) 		 TrigRangeMin   = UTL::TMU.GetRangeMin(TrigPins); 
  if (PropertyExists(TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY ))  TrigFilterFreq = UTL::TMU.GetFilterFrequency(TrigPins);
  if (PropertyExists(TMU_GDT_PR_TRIGGER_THRESHOLD )) 		 TrigThres 		= UTL::TMU.GetVtrig(TrigPins);
  if (PropertyExists(TMU_GDT_PR_TRIGGER_HYSTERESIS )) 		 TrigHyst 		= UTL::TMU.GetVtrigHysteresis(TrigPins);
  
  StringS startPinName, stopPinName, trigPinName;

   if (StartPins.GetNumPins() > 0)  {
      startPinName = StartPins[0].GetName();
	  #ifdef TMU_GDT_DEBUG
      printf("startPinName =");
	  startPinName.Print();	  
	  #endif
   }

	if (StopPins.GetNumPins() > 0)  {
      stopPinName = StopPins[0].GetName();
	  #ifdef TMU_GDT_DEBUG
      printf("stopPinName = " );
	  stopPinName.Print();
	  #endif
	}

	if (TrigPins.GetNumPins() > 0)  {
		trigPinName = TrigPins[0].GetName();
	  #ifdef TMU_GDT_DEBUG
      printf("trigPinName = " );
	  trigPinName.Print();
	  #endif
	}

	for (int pIdx = 0; pIdx < npins; pIdx++)
	{	
		if (PropertyExists (TMU_GDT_PR_START_DIRECT_PIN))
		{  SetPropertyValueStringM (TMU_GDT_PR_START_DIRECT_PIN, pins[pIdx], StartPins[pIdx].GetName() );  }
		if (PropertyExists (TMU_GDT_PR_STOP_DIRECT_PIN))
		{  SetPropertyValueStringM (TMU_GDT_PR_STOP_DIRECT_PIN, pins[pIdx], StopPins[pIdx].GetName() );  }
		if (PropertyExists (TMU_GDT_PR_TRIGGER_DIRECT_PIN))
		{  SetPropertyValueStringM (TMU_GDT_PR_TRIGGER_DIRECT_PIN, pins[pIdx], TrigPins[pIdx].GetName() );  }
	}


	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int pIdx = 0; pIdx < npins; pIdx++)
		{	

	int pinIdx = 0;
	SITE mySite = SITE_1;
  	bool pinFound =false;
    //pinFound = FindIndexOfPin( pins[*siter], IStartPins, IStartPins, ITrigPins, mySite, pinIdx);
	pinFound = FindIndexOfPin( pins[pIdx], StartPins, StartPins, TrigPins, mySite, pinIdx);
//printf(" After FindIndex mySite =%d pinIdx = %d \n", mySite, pinIdx );



//In the case of FXTMU we need to check if the digital is selected
//digital path selection
			if (PropertyExists(TMU_GDT_PR_EXPECTED_FREQ))
			{
				SetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ , pIdx, *siter, ExpectedFrequency[*siter][pIdx] );
			}
			if (PropertyExists(TMU_GDT_PR_START_DIGITAL_SEL))
			{
			//	SetPropertyValueIntM (TMU_GDT_PR_START_DIGITAL_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
			}

			if (PropertyExists (TMU_GDT_PR_START_DIGITAL_PIN))
			{ SetPropertyValueStringS (TMU_GDT_PR_START_DIGITAL_PIN, pIdx, *siter, startPinName ); }
//direct path selection
			if (PropertyExists(TMU_GDT_PR_START_DIRECT_SEL))
			{
				//	  SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
			} 
			if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR)) 
				{ SetPropertyValueIntS (TMU_GDT_PR_START_DIRECT_COMPARATOR, pIdx, *siter, StartComparator[ *siter ][ pIdx ]); }

			//if(MeasureMode == voltage)
			if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
			{
				if ( StartComparator[ *siter ][ pIdx ] == TMU_CMP_HIGH  )  //and if the measure type is Voltage!!!!!!!!!!
				{
					if (PropertyExists(TMU_GDT_PR_START_THRESHOLD ))
						{ SetPropertyValueFloatS (TMU_GDT_PR_START_THRESHOLD , pIdx, *siter, StartVohThres[ *siter ][ pIdx ] ); }
					if (PropertyExists(TMU_GDT_PR_START_HYSTERESIS))
						{ SetPropertyValueFloatS (TMU_GDT_PR_START_HYSTERESIS, pIdx, *siter,  StartVohHyst [ *siter ][ pIdx ] ); }

				}
				else
				{
					if (PropertyExists(TMU_GDT_PR_START_THRESHOLD ))
						{ SetPropertyValueFloatS (TMU_GDT_PR_START_THRESHOLD , pIdx, *siter, StartVolThres[ *siter ][ pIdx ] ); }
					if (PropertyExists(TMU_GDT_PR_START_HYSTERESIS))
						{ SetPropertyValueFloatS (TMU_GDT_PR_START_HYSTERESIS, pIdx, *siter,  StartVolHyst [ *siter ][ pIdx ] ); }
				}
			}

			if (PropertyExists(TMU_GDT_PR_START_EDGE))
				{ SetPropertyValueIntS (TMU_GDT_PR_START_EDGE, pIdx, *siter, StartEdge[ *siter ][ pIdx ]); }

//In the case of FXTMU we need to check if the digital is selected
//digital path selection
			if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_SEL))
			{
			//	SetPropertyValueIntM (TMU_GDT_PR_STOP_DIGITAL_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
			}

			if (PropertyExists (TMU_GDT_PR_STOP_DIGITAL_PIN))
			{ SetPropertyValueStringS (TMU_GDT_PR_STOP_DIGITAL_PIN, pIdx, *siter, stopPinName); }
//direct path selection
			if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_SEL))
			{
				//	  SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_SEL, pins, UTL::TMU.GetSomething(pins)); //how do i determine if its a digital pin
			} 
			if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR)) 
				{ SetPropertyValueIntS (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pIdx, *siter, StopComparator[ *siter ][ pIdx ] ); }

			if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
			{
				if ( StopComparator[ *siter ][ pIdx ] == TMU_CMP_HIGH  )
				{
					if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD ))
						{ SetPropertyValueFloatS (TMU_GDT_PR_STOP_THRESHOLD , pIdx, *siter, StopVohThres[ *siter ][ pIdx ] ); }
					if (PropertyExists(TMU_GDT_PR_STOP_HYSTERESIS))
						{ SetPropertyValueFloatS (TMU_GDT_PR_STOP_HYSTERESIS, pIdx, *siter,  StopVohHyst [ *siter ][ pIdx ] ); }

				}
				else
				{
					if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD ))
						{ SetPropertyValueFloatS (TMU_GDT_PR_STOP_THRESHOLD , pIdx, *siter, StopVolThres[ *siter ][ pIdx ] ); }
					if (PropertyExists(TMU_GDT_PR_STOP_HYSTERESIS))
						{ SetPropertyValueFloatS (TMU_GDT_PR_STOP_HYSTERESIS, pIdx, *siter,  StopVolHyst [ *siter ][ pIdx ] ); }
				}
			}

			if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
				{ SetPropertyValueIntS (TMU_GDT_PR_STOP_EDGE, pIdx, *siter, StopEdge[ *siter ][ pIdx ]); }

			if (PropertyExists(TMU_GDT_PR_TRIGGER_THRESHOLD )) 
				{ SetPropertyValueFloatS (TMU_GDT_PR_TRIGGER_THRESHOLD , pIdx, *siter, TrigThres[ *siter ][ pIdx ] ); }
			if (PropertyExists(TMU_GDT_PR_TRIGGER_HYSTERESIS)) 
				{ SetPropertyValueFloatS (TMU_GDT_PR_TRIGGER_HYSTERESIS, pIdx, *siter,  TrigHyst [ *siter ][ pIdx ] ); }
   
			if (PropertyExists (TMU_GDT_PR_TRIGGER_DIRECT_PIN))
			{
			   SetPropertyValueStringS (TMU_GDT_PR_TRIGGER_DIRECT_PIN, pIdx, *siter, trigPinName); 
			}
//Check to see if its a digital pin
			if (PropertyExists (TMU_GDT_PR_TRIGGER_DIGITAL_PIN))
			{
			   SetPropertyValueStringS (TMU_GDT_PR_TRIGGER_DIGITAL_PIN, pIdx, *siter, trigPinName); 
			}
		}
	}

}

//------------------------------------------------------------------------------------------------------------
//                                   Check Properties
//------------------------------------------------------------------------------------------------------------
// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
//
void UTL_TMU_GDT_Instrument::CheckProperties (const PinM& pin)
{   
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties 
	// accordingly. If a property does not exist for the given pin 
	// PropertyHasNewValue should return false.


#ifdef TMU_GDT_DEBUG
	printf("Inside CheckProperties \n");
#endif
	TMUMeasureTypeM measType = UTL::TMU.GetMeasurementType(pin);
	TMUTriggerTypeM TriggerType = UTL::TMU.GetTriggerType(pin);
//CheckProperties is used for properties that depend on another proerty ie in a fxtmu if the digital is selected
// we set the digital relay closed and open the direct path as well as setting all the corresponding properties
// 
}



//------------------------------------------------------------------------------------------------------------
//                                   Apply Properties
//------------------------------------------------------------------------------------------------------------
// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation, 
// hence the use of the macro.
//
void UTL_TMU_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding 
	// properties exist and if any of them have new values, call the 
	// statement.
#ifdef TMU_GDT_DEBUG
	printf("Inside ApplyProperties \n");
#endif

        // Let the driver know not to update the ref and trig pins
        CurrentTmuPinsFromGDT = true;

//Pins specific API will require us to figure out which pins are start stop and trigger and pass the corresponding pin to the API

	// Here we need to get the TestPins, Reference Pins and Trigger pins so we can update the corresponding properties.
	//retrieve start stop and trig for current pin
	//PinM StartPin, StopPin, TrigPin;
	//GetAssociatedPins(pin, StartPin, StopPin, TrigPin);
	// 
	// 
	bool pinFound = false;
        int pinIdx = 0;
        SiteIter siter = ActiveSites.Begin();
	SITE mySite = *siter;
        PinML StopPins = PinML(pin);
        PinML StartPins = PinML(pin);

	PinML TrigPins = PinML(pin); 
	//if(TrigPins.GetNumPins() <= 0 ) TrigPins = PinML(pin);
	
    pinFound = FindIndexOfPin( pin, StartPins, StopPins, TrigPins, mySite, pinIdx);

/* 
#define		UTL_GDT_SYNTAX0( func ) 				func(  )
#define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
#define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )
*/


/////////////////////////////////////////////////////////////////
// ////////////////////////////////////////////////////////////////



// we need to get the comparator so when we go to set the threshold or hysteresis we know which api to call VOL or VOH.
 // TMUComparatorM1D  StartComparator = UTL::TMU.GetStartComparator(StartPins);
 // TMUComparatorM1D  StopComparator = UTL::TMU.GetStopComparator(StopPins);
 // TMUMeasureModeM1D measurementMode = UTL::TMU.GetMeasureMode(StartPins);

  bool isDirectStartPin = true;
  bool isDirectStopPin  = true;
  bool isDirectTrigPin  = true;

  TMUComparatorM  StartComparator; 
  TMUComparatorM  StopComparator; 

  if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR ))
      {
      isDirectStartPin  = false;
      StartComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pin);
      }
      
  if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
      {
      isDirectStartPin  = true;
      StartComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
      }

  if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR ))
      {
      isDirectStopPin  = false;
      StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pin);
      }
      
  if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
      {
      isDirectStopPin  = true;
      StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
      }




//   if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR ) || PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
//   {
// 	  if(isDirectStartPin) StartComparator = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
// 	  else StartComparator = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pin);
// 	  if(isDirectStopPin) StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
// 	  else StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pin);
//   }

// 
// 
// The following is based on pin type.  
// 
// TMU_GDT_PR_STOP_DIGITAL_SEL, TMU_GDT_PR_STOP_DIRECT_SEL
// TMU_GDT_PR_STOP_DIGITAL_PIN, TMU_GDT_PR_STOP_DIRECT_PIN
// /*
//there has got to be an easier way to do this!!
/*
	PinML temp_ml = UTL_GetPinMLFromPgid((*testpiter).GetPgid());		// returns a system built pin group for the PinM
	if (temp_ml.Valid() && (temp.GetNumPins() > 0)) {
		StringS pname = temp_ml[0].GetName();
	}
*/


  // SPR 143581: Optimized by the way
  // default value for the TMU.SetRange API is TMU_MEASURE_VOLTAGE
	TMUMeasureModeS measurementMode = TMU_MEASURE_VOLTAGE;
	if ( PropertyExists (TMU_GDT_PR_MEASURE_MODE) )
	{
		measurementMode = (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
		if ( PropertyHasNewValue (TMU_GDT_PR_MEASURE_MODE, pin) )
		{
#ifdef TMU_GDT_DEBUG_APPLY
			printf ( "\t  Measure Type : %d \n", measureMode.GetScalarValue() );
#endif

			UTL_GDT_SYNTAX2 (UTL::TMU.SetMeasureMode, pin, measurementMode );
		}
	}

	// SPR 143581: In case TMU_GDT_PR_MEASURE_TYPE exists and measurementType == TMU_MEASURE_DELAY
	// we should set correct StartPin (RefPin)
	TMUMeasureModeS 	startMeasureMode 	= measurementMode;
	TMUMeasureTypeS 	measurementType 	= UTL_VOID;
	if ( PropertyExists (TMU_GDT_PR_MEASURE_TYPE) )
	{
		measurementType = (UTL::TMU_MEASURE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pin);
#ifdef TMU_GDT_DEBUG_APPLY
		IntM	MeasureType =	GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pin);
		printf ( "\t  MeasureType  : %d  \n", MeasureType.GetScalarValue() );
#endif
		if( measurementType == TMU_MEASURE_DELAY)
		{
			if( PropertyExists ( TMU_GDT_PR_START_DIRECT_PIN ) &&
					PropertyHasNewValue ( TMU_GDT_PR_START_DIRECT_PIN, pin) )
				StartPins = PinML(GetPropertyValueStringS ( TMU_GDT_PR_START_DIRECT_PIN, pin) );
			else
			{
				PinML refPin = PinML( UTL::TMU.GetMeasureRefPin( pin ) );
				if( refPin != UTL_VOID )
					StartPins = refPin;
			}
			if ( PropertyExists (TMU_GDT_PR_MEASURE_MODE) )
				startMeasureMode = UTL::TMU.GetMeasureMode( StartPins ).GetScalarValue();
		}
	}

	//SPR144035
	TMUTriggerTypeS triggerType = UTL_VOID;
	if( PropertyExists (TMU_GDT_PR_TRIGGER_TYPE))
	{
		triggerType = (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin);
		if (triggerType == TMU_TRIGGER_ON_PIN){
			if( PropertyExists (TMU_GDT_PR_TRIGGER_DIRECT_PIN ) &&
					PropertyHasNewValue ( TMU_GDT_PR_TRIGGER_DIRECT_PIN, pin) )
					TrigPins = PinML(GetPropertyValueStringS ( TMU_GDT_PR_TRIGGER_DIRECT_PIN, pin) );
			else
			{
				PinML trigPin = PinML( UTL::TMU.GetMeasureTriggerPin( pin ) );
				if(trigPin != UTL_VOID )
					TrigPins = trigPin;
			}
		}
			
	}	
//**********************
//	start path
//**********************
  if(isDirectStartPin) //we need to check to see if there is a digital pin vs direct, if its digital we do not set these properties
  {
	if ( PropertyExists (TMU_GDT_PR_START_RANGE_MAX) && PropertyExists (TMU_GDT_PR_START_RANGE_MIN) )
	{
		if ( PropertyHasNewValue (TMU_GDT_PR_START_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_START_RANGE_MIN, pin) )
		{
			FloatM maxRange = GetPropertyValueFloatS(TMU_GDT_PR_START_RANGE_MAX , pin);
			FloatM minRange = GetPropertyValueFloatS(TMU_GDT_PR_START_RANGE_MIN , pin);
#ifdef TMU_GDT_DEBUG_APPLY
			printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d \n", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
#endif

			UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, StartPins, maxRange, minRange, startMeasureMode );
		}
	}


  //********    TMU_GDT_PR_START_THRESHOLD TMU_GDT_PR_START_HYSTERESIS 
  	if ( PropertyExists (TMU_GDT_PR_START_THRESHOLD)  && PropertyExists (TMU_GDT_PR_START_HYSTERESIS) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_START_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_START_THRESHOLD, pin) )
  		{
  			FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pin);
  			FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_START_HYSTERESIS, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
  #endif
  			if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StartComparator.GetScalarValue())UTL_GDT_SYNTAX3 (UTL::TMU.SetVoh, StartPins, thres, hyst);
  				else UTL_GDT_SYNTAX3 (UTL::TMU.SetVol, StartPins, thres, hyst);
  			}
/* //hyst not supported for current
  			else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetIoh, StartPins, thres, hyst);
  				else UTL_GDT_SYNTAX3 (UTL::TMU.SetIol, StartPins, thres, hyst);
  			}
*/
  		}
  	}


  //********    TMU_GDT_PR_START_THRESHOLD 
  	else if (PropertyExists (TMU_GDT_PR_START_THRESHOLD)) //VIS16 has threshold but not hystersis
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_START_THRESHOLD, pin) )
  		{
  			FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
  #endif
  			if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetVoh, StartPins, thres);
  				else UTL_GDT_SYNTAX2 (UTL::TMU.SetVol, StartPins, thres);
  			}
  			else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetIoh, StartPins, thres);
  				else UTL_GDT_SYNTAX2 (UTL::TMU.SetIol, StartPins, thres);
  			}
  		}
  	}

  //********    TMU_GDT_PR_START_CONNECT_PATH  
  	if ( PropertyExists (TMU_GDT_PR_START_CONNECT_PATH))
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_START_CONNECT_PATH, pin) )
  		{
  			IntS connectPath = GetPropertyValueIntS(TMU_GDT_PR_START_CONNECT_PATH, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
  #endif
  			UTL_GDT_SYNTAX2 (UTL::TMU.Connect, StartPins, (UTL::TMU_CONNECT_PATH)GetPropertyValueIntS(TMU_GDT_PR_START_CONNECT_PATH, pin) );
  		}
  	}


  //********    TMU_GDT_PR_START_FILTER_TYPE   TMU_GDT_PR_START_FILTER_FREQUENCY 

  //********    TMU_GDT_PR_START_CONNECT_PATH  
  	if ( PropertyExists (TMU_GDT_PR_START_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_START_FILTER_FREQUENCY) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_START_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_START_FILTER_FREQUENCY, pin) )
  		{
  			IntS filterType = GetPropertyValueIntS(TMU_GDT_PR_START_FILTER_TYPE, pin);
  			FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_START_FILTER_FREQUENCY, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
  #endif
  			UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, StartPins, (UTL::TMU_FILTER_TYPE)GetPropertyValueIntS(TMU_GDT_PR_START_FILTER_TYPE, pin), freq );
  		}
  	}
  }//check for if direct pin

  	if ( PropertyExists (TMU_GDT_PR_START_COMPARATOR_THRESHOLD) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_START_COMPARATOR_THRESHOLD, pin))
  		{
  			FloatM startThres = GetPropertyValueFloatS(TMU_GDT_PR_START_COMPARATOR_THRESHOLD, pin);
			if( TMU_CMP_HIGH == StartComparator.GetScalarValue())
				UTL_GDT_SYNTAX2 (UTL::DIGITAL.SetVoh, StartPins, startThres);
			else 
				UTL_GDT_SYNTAX2 (UTL::DIGITAL.SetVol, StartPins, startThres);
    	}
  	}

//**********************
//	stop path
//**********************
   if(isDirectStopPin) //we need to check to see if there is a digital pin vs direct, if its digital we do not set these properties
    {
  	if ( PropertyExists (TMU_GDT_PR_STOP_RANGE_MAX) && PropertyExists (TMU_GDT_PR_STOP_RANGE_MIN) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_STOP_RANGE_MIN, pin) )
  		{
  			FloatM maxRange = GetPropertyValueFloatS(TMU_GDT_PR_STOP_RANGE_MAX , pin);
  			FloatM minRange = GetPropertyValueFloatS(TMU_GDT_PR_STOP_RANGE_MIN , pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
  #endif

  			UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, StopPins, maxRange, minRange, measurementMode );
  		}
  	}

  //********    TMU_GDT_PR_STOP_THRESHOLD TMU_GDT_PR_STOP_HYSTERESIS 
  	if ( PropertyExists (TMU_GDT_PR_STOP_THRESHOLD)  && PropertyExists (TMU_GDT_PR_STOP_HYSTERESIS) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_STOP_THRESHOLD, pin) )
  		{
  			FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pin);
  			FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_STOP_HYSTERESIS, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
  #endif
  			if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetVoh, StopPins, thres, hyst);
  				else UTL_GDT_SYNTAX3 (UTL::TMU.SetVol, StopPins, thres, hyst);
  			}
/*hyst not supported for current
			else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetIoh, StopPins, thres, hyst);
  				else UTL_GDT_SYNTAX3 (UTL::TMU.SetIol, StopPins, thres, hyst);
 			}
*/
  		}
  	}
  //********    TMU_GDT_PR_STOP_THRESHOLD 
  	else if (PropertyExists (TMU_GDT_PR_STOP_THRESHOLD)) //VIS16 has threshold but not hystersis
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_THRESHOLD, pin) )
  		{
  			FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
  #endif
  			if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetVoh, StopPins, thres);
  				else UTL_GDT_SYNTAX2 (UTL::TMU.SetVol, StopPins, thres);
  			}
  			else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
  			{
  				if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetIoh, StopPins, thres);
  				else UTL_GDT_SYNTAX2 (UTL::TMU.SetIol, StopPins, thres);
  			}

  		}
  	}

  //********    TMU_GDT_PR_STOP_CONNECT_PATH  
  	if ( PropertyExists (TMU_GDT_PR_STOP_CONNECT_PATH))
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_CONNECT_PATH, pin) )
  		{
  			TMUConnectPathS connectPath =
  					(TMUConnectPathS) GetPropertyValueIntS(TMU_GDT_PR_STOP_CONNECT_PATH, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
  #endif
  			UTL_GDT_SYNTAX2 (UTL::TMU.Connect, StopPins, connectPath );
  		}
  	}


  //********    TMU_GDT_PR_STOP_FILTER_TYPE   TMU_GDT_PR_STOP_FILTER_FREQUENCY 
  	if ( PropertyExists (TMU_GDT_PR_STOP_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_STOP_FILTER_FREQUENCY) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_STOP_FILTER_FREQUENCY, pin) )
  		{
  			TMUFilterTypeS filterType = (TMUFilterTypeS) GetPropertyValueIntS(TMU_GDT_PR_STOP_FILTER_TYPE, pin);
  			FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_STOP_FILTER_FREQUENCY, pin);
  #ifdef TMU_GDT_DEBUG_APPLY
  			printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
  #endif
  			UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, StopPins, filterType, freq );
  		}
  	}
   }//if direct pin

  	if ( PropertyExists (TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD) )
  	{
  		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD, pin))
  		{
  			FloatM stopThres = GetPropertyValueFloatS(TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD, pin);
			if( TMU_CMP_HIGH == StopComparator.GetScalarValue())
				UTL_GDT_SYNTAX2 (UTL::DIGITAL.SetVoh, StartPins, stopThres);
			else 
				UTL_GDT_SYNTAX2 (UTL::DIGITAL.SetVol, StartPins, stopThres);
    	}
  	}


//**********************
//	trig path
//**********************

	if(isDirectTrigPin)
	{
		if ( PropertyExists (TMU_GDT_PR_TRIGGER_RANGE_MAX) && PropertyExists (TMU_GDT_PR_TRIGGER_RANGE_MIN) )
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_TRIGGER_RANGE_MIN, pin) )
			{
	
//				IntS   measureMode = GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
				FloatM maxRange    = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_RANGE_MAX , pin);
				FloatM minRange    = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_RANGE_MIN , pin);
	  #ifdef TMU_GDT_DEBUG_APPLY
				printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
	  #endif
	
				UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, TrigPins, maxRange, minRange, measurementMode );
//				UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, TrigPins, maxRange, minRange,  (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin) );
			}
		}
	
	
	  // we need to get the comparator so when we go to set the threshold or hysteresis we know which api to call VOL or VOH.
	
	  //********    TMU_GDT_PR_TRIGGER_THRESHOLD TMU_GDT_PR_TRIGGER_HYSTERESIS 
		if ( PropertyExists (TMU_GDT_PR_TRIGGER_THRESHOLD)  && PropertyExists (TMU_GDT_PR_TRIGGER_HYSTERESIS) )
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_THRESHOLD, pin) )
			{
				FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_THRESHOLD, pin);
				FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_HYSTERESIS, pin);
	  #ifdef TMU_GDT_DEBUG_APPLY
				printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
	  #endif
				if( PropertyExists (TMU_GDT_PR_TRIGGER_HYSTERESIS)) UTL_GDT_SYNTAX3 (UTL::TMU.SetVtrig, TrigPins, thres, hyst);
				else UTL_GDT_SYNTAX2 (UTL::TMU.SetVtrig, TrigPins, thres);

			}
		}
		//********    TMU_GDT_PR_TRIGGER_THRESHOLD 
		else if (PropertyExists (TMU_GDT_PR_TRIGGER_THRESHOLD)) //VIS16 has threshold but not hystersis
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_THRESHOLD, pin) )
			{
				FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_THRESHOLD, pin);
	  #ifdef TMU_GDT_DEBUG_APPLY
				printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
	  #endif
				UTL_GDT_SYNTAX2 (UTL::TMU.SetVtrig, TrigPins, thres);
			}
		}
	
	  //********    TMU_GDT_PR_TRIGGER_CONNECT_PATH  
		if ( PropertyExists (TMU_GDT_PR_TRIGGER_CONNECT_PATH))
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin) )
			{
				IntS connectPath = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin);
	  #ifdef TMU_GDT_DEBUG_APPLY




				printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
	  #endif
				UTL_GDT_SYNTAX2 (UTL::TMU.Connect, TrigPins, (UTL::TMU_CONNECT_PATH)GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin) );
			}
		}
	
	
	  //********    TMU_GDT_PR_TRIGGER_FILTER_TYPE   TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY 
	
	  //********    TMU_GDT_PR_TRIGGER_CONNECT_PATH  
		if ( PropertyExists (TMU_GDT_PR_TRIGGER_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY) )
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pin) )
			{
				IntS filterType = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin);
				FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pin);
	  #ifdef TMU_GDT_DEBUG_APPLY
				printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
	  #endif
				UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, TrigPins, (UTL::TMU_FILTER_TYPE)GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin), freq );
			}
		}
	
	}//if direct pin

//
// if the trigger type changes to sync ref we need to update and call the setTrigger with sync ref
//

	if ( PropertyExists (TMU_GDT_PR_TRIGGER_TYPE) )
	{
		IntS	trigType =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin);
		if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin)  )
		{
			if ( trigType == TMU_TRIGGER_IMMEDIATE )
			{
				UTL_GDT_SYNTAX3 (UTL::TMU.SetTrigger,  pin, TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin)  );
			}
		}

		if( PropertyExists (TMU_GDT_PR_SYNC_REF))
		{
			if (PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_SYNC_REF, pin)) // TMU_GDT_PR_SYNC_REF  
			{
				if( trigType == TMU_TRIGGER_ON_SYNCREF )
				{
	
					StringS	syncRef = GetPropertyValueStringS (TMU_GDT_PR_SYNC_REF, pin);
	#ifdef TMU_GDT_DEBUG_APPLY
				//cout << "\t\tSyncRef : " << syncRef << "\n";
	#endif
					UTL_GDT_SYNTAX3 (UTL::TMU.SetTrigger,  TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin),  GetPropertyValueStringS (TMU_GDT_PR_SYNC_REF, pin) );
				}
			}
		}
		if( PropertyExists (TMU_GDT_PR_TRIGGER_EDGE))
		{
			if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_EDGE, pin) )
			{
	#ifdef TMU_GDT_DEBUG_APPLY
				IntS	trigType =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin);
				IntS	triggerEdge =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_EDGE, pin);
				printf ( "\t  trigType  : %d  triggerEdge : %d \n", trigType.GetScalarValue(), triggerEdge.GetScalarValue() );
	#endif
				if( trigType == TMU_TRIGGER_ON_PIN )
					UTL_GDT_SYNTAX4 (UTL::TMU.SetTrigger,  pin, TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin) ,  (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_EDGE, pin) );

			}
		}
	}


	if ( PropertyExists (TMU_GDT_PR_TIME_DELAY) )
	{
		if ( PropertyHasNewValue (TMU_GDT_PR_TIME_DELAY, pin) )
		{

#ifdef TMU_GDT_DEBUG_APPLY
			FloatM	TimeDelay =	GetPropertyValueFloatS (TMU_GDT_PR_TIME_DELAY, pin);

			printf ( "\t  TimeDelay  : %f  \n", TimeDelay.GetScalarValue() );
#endif

			UTL_GDT_SYNTAX2 (UTL::TMU.SetTriggerTimeDelay, TrigPins, GetPropertyValueFloatS (TMU_GDT_PR_TIME_DELAY, pin) );
		}
	}


	if ( PropertyExists (TMU_GDT_PR_EVENT_SKIP) )
	{
		if ( PropertyHasNewValue (TMU_GDT_PR_EVENT_SKIP, pin) )
		{

#ifdef TMU_GDT_DEBUG_APPLY
			IntM	eventSkip =	GetPropertyValueUnsignedS (TMU_GDT_PR_EVENT_SKIP, pin);

			printf ( "\t  eventSkip  : %d  \n", eventSkip.GetScalarValue() );
#endif
			UTL_GDT_SYNTAX2 (UTL::TMU.SetTriggerEventDelay, TrigPins, GetPropertyValueUnsignedS (TMU_GDT_PR_EVENT_SKIP, pin) );
		}
	}



//**********************
//	Measurement level
//**********************

  UnsignedM		samples 		= UTL_VOID;
  TMUMuxModeS		muxMode 		= UTL_VOID;
  TMUDigitizeModeS      digitizeMode 		= UTL_VOID;
  UnsignedM		prescaler 		= UTL_VOID;
  UnsignedS             prescalerS = 0;
  TMUEdgeTypeS          startEdge 		= UTL_VOID;
  TMUEdgeTypeS          stopEdge 		= UTL_VOID;
  FloatM                ExpectedFrequency 	= UTL_VOID;
  TMUDelayDirectionS    delayDirection   	= UTL_VOID;
 
  UnsignedM			 PulseCount 		= UTL_VOID;
	// TMU_GDT_PR_SAMPLES, 
  	if ( PropertyExists (TMU_GDT_PR_SAMPLES) )
  	{
		samples =	(GetPropertyValueUnsignedS (TMU_GDT_PR_SAMPLES, pin)); 
  		if ( PropertyHasNewValue (TMU_GDT_PR_SAMPLES, pin) )
  		{  
  #ifdef TMU_GDT_DEBUG_APPLYs
  			printf ( "\t  samples  : %d  \n", samples.GetScalarValue() );
  #endif
  		}
  	}
	//prescaler and mux mode are determiined based on the expected frequency that is passed in.
	// do we need to show the expected frequency?
	// the presecaler is digital only where the mux mode is for FXTMP and QTMP digital and direct

	// TMU_GDT_PR_MUX_MODE, 
  	if ( PropertyExists (TMU_GDT_PR_MUX_MODE) )
  	{
   		muxMode = (UTL::TMU_MUX_MODE)GetPropertyValueIntS (TMU_GDT_PR_MUX_MODE, pin);
  		if ( PropertyHasNewValue (TMU_GDT_PR_MUX_MODE, pin) )
  		{  
  #ifdef TMU_GDT_DEBUG_APPLY
			IntM	mode =	GetPropertyValueIntS (TMU_GDT_PR_MUX_MODE, pin);
  			printf ( "\t  Mux Mode  : %d  \n", mode.GetScalarValue() );
  #endif
  		}
  	}

	// TMU_GDT_PR_PRESCALER, 
  	if ( PropertyExists (TMU_GDT_PR_PRESCALER) )
  	{
   			prescalerS =	GetPropertyValueIntS (TMU_GDT_PR_PRESCALER, pin);  
                        prescaler = prescalerS;
  		if ( PropertyHasNewValue (TMU_GDT_PR_PRESCALER, pin) )
  		{ 
  #ifdef TMU_GDT_DEBUG_APPLYs
  			printf ( "\t  prescaler  : %d  \n", prescaler.GetScalarValue() );
  #endif
  		}
  	}

	if (PropertyExists(TMU_GDT_PR_TIMEOUT))
	{
		if ( PropertyHasNewValue (TMU_GDT_PR_TIMEOUT, pin) )
		{
			UTL_GDT_SYNTAX1( UTL::TMU.SetTimeout, GetPropertyValueFloatS (TMU_GDT_PR_TIMEOUT, pin) );
		}
	}

	// TMU_GDT_PR_EXPECTED_FREQ, 
  	if ( PropertyExists (TMU_GDT_PR_EXPECTED_FREQ) )
            {
            ExpectedFrequency = GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin);
            if ( PropertyHasNewValue (TMU_GDT_PR_EXPECTED_FREQ, pin) )
  		{  
#ifdef TMU_GDT_DEBUG_APPLY
                FloatM	efreq =	GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin);
                printf ( "\t  Expected Frequency  : %f  \n", efreq.GetScalarValue() );
#endif
  		}
            else // Calculate the expected frequency from the current mux & prescaler values
                {
                // Figure out the Expected Frequency based on the Mux and Prescaler settings.
                // Set the Exp Frequency to 0 for invalid settings
#define INVALID_EXP_FREQUENCY 0.0
                
                if (prescalerS == 0)
                    ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 10e+6 : 30e+6;
                else if (prescalerS == 1)
                    ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? INVALID_EXP_FREQUENCY : 50e+6;
                else if (prescalerS == 2)
                    ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? INVALID_EXP_FREQUENCY : 70e+6;
                else if (prescalerS == 3)
                    ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 90e+6 : INVALID_EXP_FREQUENCY;
                else if (prescalerS == 4)
                    ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 110e+6 : INVALID_EXP_FREQUENCY;
                else
                    ExpectedFrequency = INVALID_EXP_FREQUENCY;
                
                }
            }


	// TMU_GDT_PR_DIGITIZE_MODE, 
  	if ( PropertyExists (TMU_GDT_PR_DIGITIZE_MODE) )
  	{
   			digitizeMode = (UTL::TMU_DIGITIZE_MODE)GetPropertyValueIntS (TMU_GDT_PR_DIGITIZE_MODE, pin);  
  		if ( PropertyHasNewValue (TMU_GDT_PR_DIGITIZE_MODE, pin) )
  		{
  #ifdef TMU_GDT_DEBUG_APPLYs
			IntM	mode =	GetPropertyValueIntS (TMU_GDT_PR_DIGITIZE_MODE, pin);
  			printf ( "\t  digitizeMode  : %d  \n", mode.GetScalarValue() );
  #endif 
  		}
  	}


//edge selection is not digital direct specific and measurement types may adjust but here we read them in

	if ( PropertyExists (TMU_GDT_PR_START_EDGE) )
	{
		startEdge = (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_START_EDGE, pin);
		if ( PropertyHasNewValue (TMU_GDT_PR_START_EDGE, pin) )
		{
#ifdef TMU_GDT_DEBUG_APPLY
			IntM	startedge =	GetPropertyValueIntS (TMU_GDT_PR_START_EDGE, pin);
			printf ( "\t  startedge  : %d  \n", startedge.GetScalarValue() );
#endif
		}
	}


	if ( PropertyExists (TMU_GDT_PR_STOP_EDGE) )
	{
		stopEdge = (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_STOP_EDGE, pin);
		if ( PropertyHasNewValue (TMU_GDT_PR_STOP_EDGE, pin) )
		{
#ifdef TMU_GDT_DEBUG_APPLY
			IntM	stopedge =	GetPropertyValueIntS (TMU_GDT_PR_STOP_EDGE, pin);
			printf ( "\t  stopedge  : %d  \n", stopedge.GetScalarValue() );
#endif
		}
	}

// TMU_GDT_PR_PULSE_COUNT
// TMU_GDT_PR_RESOLUTION
// TMU_GDT_PR_GATE_TIME
// TMU_GDT_PR_TRIGGER_MODE

//we have StartComparator StopComparator
// here based on the measurement we can set the following properties 
//  I need to rely on the physical driver to update the cache correctly so that the gdt will corectly show the changes

		switch(measurementType.GetScalarValue())  // TMU_GDT_PR_MEASURE_TYPE
		{

			case TMU_MEASURE_FREQUENCY:
			{
				UTL_GDT_SYNTAX4 (UTL::TMU.SetFrequencyMeasure, StartPins, GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin), startEdge, samples );
				//                        SetFrequencyMeasure (const PinM&  pin , const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
			break;
			}
	
			case TMU_MEASURE_DUTY_CYCLE:
			{
				UTL_GDT_SYNTAX4 (UTL::TMU.SetDutyCycleMeasure, StartPins, ExpectedFrequency, startEdge, samples );
				//                        SetDutyCycleMeasure (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage); 
			break;
			}
	
			case TMU_MEASURE_PERIOD:
			{
				UTL_GDT_SYNTAX4 (UTL::TMU.SetPeriodMeasure, StartPins, GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin), startEdge, samples );
				//                        SetPeriodMeasure (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage); 
			break;
			}
	
			case TMU_MEASURE_DELAY:
			{
				UTL_GDT_SYNTAX8 (UTL::TMU.SetDelayMeasure, StopPins, StartPins, startEdge, StartComparator.GetScalarValue(), stopEdge, StopComparator.GetScalarValue(), delayDirection, samples );
				//SetDelayMeasure (const PinM&  pin ,  const PinM & refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
     			//                 const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&  Samples)
			break;
			}
	
			case TMU_MEASURE_RISE_TIME:
			{
				UTL_GDT_SYNTAX2 (UTL::TMU.SetRiseTimeMeasure, StartPins, samples );
				//SetRiseTimeMeasure (const PinML& pins, const UnsignedM1D& Samples);  
			break;
			}
	
			case TMU_MEASURE_FALL_TIME:
			{
				UTL_GDT_SYNTAX2 (UTL::TMU.SetFallTimeMeasure, StartPins, samples );
				 //SetFallTimeMeasure (const PinM&  pin , const UnsignedM&  Samples);  

			break;
			}
	
			case TMU_MEASURE_DIGITIZED:
			{
				UTL_GDT_SYNTAX5 (UTL::TMU.SetDigitizeMeasure, StartPins, ExpectedFrequency, samples, startEdge,  digitizeMode );
				//SetDigitizeMeasure (const PinM & pin , const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);   
			break;
			}
	
	
			case TMU_MEASURE_PULSE_WIDTH:
			{
				UTL_GDT_SYNTAX5  (UTL::TMU.SetPulseWidthMeasure, StartPins, startEdge, StartComparator.GetScalarValue(), StopComparator.GetScalarValue(), samples );
				//SetPulseWidthMeasure (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, 
     			//                      const TMUComparatorS&  StopComparator, const UnsignedM&   Samples);	
			break;
			}
	
	
			case TMU_MEASURE_FREQUENCY_COUNTER:
			{
				//where can we get the pulse count,  expected etc.   Do we allow them to put it on the GDT?  If so how do we differentiate between input and results
				//there are only measure APIs so is this done when we hit start and here all we need to do is update cache?


				//MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM1D& SimulatedValue); 
				// 
				//MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
                                               //const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);

				//MeasureFrequencyByCount (const PinML& pins, const PatternBurst& Burst, const UnsignedM1D& PulseCount, const FloatM1D& Expected, 
                                           //const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);

				//MeasureFrequencyByCount (const PinML& pins, const Pattern& Pattrn, const StringS& StartLabel, const UnsignedM1D& PulseCount,
                                           //const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D&   SimulatedValue);

				FloatM1D	results;
				int			npins = StartPins.GetNumPins();
				FloatM1D 	simValue( npins, 0.0 );
				UTL_GDT_SYNTAX5  (UTL::TMU.MeasureFrequencyByCount,
						StartPins, GetPropertyValueUnsignedS (TMU_GDT_PR_MEASURING_PULSE_COUNT, pin),
						GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin),
						results, simValue );
				for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
					for( int pIdx = 0; pIdx < npins; pIdx++ )
						SetPropertyValueFloatS( TMU_GDT_PR_RESULTS,   pIdx, *siter, results[ *siter ][ pIdx ] );
	
			break;
			}


		}

        // Let the driver know apply properties is done.
        CurrentTmuPinsFromGDT = false;


}// apply properties



//------------------------------------------------------------------------------------------------------------
//                                   Do Operation
//------------------------------------------------------------------------------------------------------------

// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//
void UTL_TMU_GDT_Instrument::DoOperation (const PinML& pins, int operation)
    {
#ifdef TMU_GDT_DEBUG
    printf("Inside DoOperation \n");
#endif
    
    int	        npins = pins.GetNumPins();

    UnsignedM1D samples(npins, 0);
    if ( PropertyExists (TMU_GDT_PR_SAMPLES) )
        samples = (GetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, pins)); 

    IntM1D		measType( npins, 0 );
    SiteIter	siter = ActiveSites.Begin();
    measType = GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pins[ 0 ] );
    
    switch (operation)
	{
	case TMU_GDT_OP_INITIALIZE:
            {	
            UTL::TMU.Initialize (pins);
            break;
            }//case TMU_GDT_OP_INITIALIZE
            
	case TMU_GDT_OP_MEASURE_START:
            {			
            UTL::TMU.Start (pins);
            break;
            }// case TMU_GDT_OP_MEASURE_START:
            
            
	case TMU_GDT_OP_MEASURE_READ:
            {
            //need the switch to get the proper units
            FloatM1D simValue( npins, 0.0 );
            
			if ( PropertyExists( TMU_GDT_PR_MEASURE_SIMULATED_VALUE ) )
			{
				for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
				{
					for( int pIdx = 0; pIdx < npins; pIdx++ )
					{
						simValue[ *siter ][ pIdx ] = GetPropertyValueFloatS( TMU_GDT_PR_MEASURE_SIMULATED_VALUE, pins[ pIdx ]);
					}
				}
			}

            if(measType == TMU_MEASURE_FREQUENCY )
                {     
                simValue.SetUnits( "Hz" ); 
                }
            else if 	(measType == TMU_MEASURE_DUTY_CYCLE )
                {
                simValue.SetUnits( "" ); 
                }
            else
                {  
                simValue.SetUnits( "S" );
                }
            
            if( measType == TMU_MEASURE_FREQUENCY_COUNTER )
                {
                if(PropertyExists (TMU_GDT_PR_PULSE_COUNT) &&
                   PropertyExists (TMU_GDT_PR_GATE_TIME) &&
                   PropertyExists (TMU_GDT_PR_RESOLUTION))
                    {
                    UnsignedM1D	resultsPulse;
                    FloatM1D	  resultsGate, resultsRes ;
                    UnsignedM1D simValuePulse( npins, 0  );
                    FloatM1D    simValueGate( npins, 0.0 );
                    FloatM1D    simValueRes( npins,  0.0 );
                    simValueGate.SetUnits( "S" );
                    UTL::TMU.ReadPulseCount (pins, resultsPulse, simValuePulse);
                    UTL::TMU.ReadGateTime   (pins, resultsGate,  simValueGate);
                    UTL::TMU.ReadResolution (pins, resultsRes,   simValueRes); 
                    for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                        {
                        for( int pIdx = 0; pIdx < npins; pIdx++ )
                            {		
                            SetPropertyValueFloatS( TMU_GDT_PR_PULSE_COUNT, pIdx, *siter, resultsPulse[ *siter ][ pIdx ] );
                            SetPropertyValueFloatS( TMU_GDT_PR_GATE_TIME,   pIdx, *siter, resultsGate[ *siter ][ pIdx ] );
                            SetPropertyValueFloatS( TMU_GDT_PR_RESOLUTION,  pIdx, *siter, resultsRes[ *siter ][ pIdx ] );
                            }
                        }
                    }
                }  //if( TMU_MEASURE_FREQUENCY_COUNTER ==  measType )
            
            if(PropertyExists (TMU_GDT_PR_RESULTS))
            {
            	SetPropertyValueBoolM1D (TMU_GDT_PR_TIMEOUT_LAMP, pins, TMU.Wait(pins)); //turn the lamp to "RED" when a timeout occurs

                // M1D Measurements
                if ((measType == TMU_MEASURE_FREQUENCY) ||
                    (measType == TMU_MEASURE_DUTY_CYCLE) ||
                    (measType == TMU_MEASURE_PERIOD))
                {
                    FloatM1D	results;
                    UTL::TMU.ReadMeasureAverage(pins, results, simValue);
                    SetPropertyValueFloatM1D ( TMU_GDT_PR_RESULTS, pins, results );
                }
                // M2D Measurements
                else if ((measType == TMU_MEASURE_DIGITIZED) || (samples > 1))
                {
                    FloatM2D	results2D;
                    UTL::TMU.ReadMeasureSamples(pins, results2D, simValue);
                    SetPropertyValueFloatM1D ( TMU_GDT_PR_RESULTS, pins, results2D[0] );
                }
                else  // Rise/Fall Delay or Pulse Width and samples = 1
                {
                    FloatM1D	results;
                    UTL::TMU.ReadMeasureAverage(pins, results, simValue);
                    SetPropertyValueFloatM1D ( TMU_GDT_PR_RESULTS, pins, results );
                }
            }
            
            
            break;
            }//case TMU_GDT_OP_MEASURE_READ
            
	}//switch stmt on operation
    
    } // DoOperation



