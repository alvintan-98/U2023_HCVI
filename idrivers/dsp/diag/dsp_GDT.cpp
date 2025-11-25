///////////////////////////////////////////////////////////////////////////////
//
//	DSP GDT Instrument Class
//
//  TODO LIST:
//    Add in dynamic loading of enumerations for waveform names and sequence
//    names into the SAME drop down box. We'll show the waveform type
//    (sequence) in the type control.
//    We must be able to determine if there's a selected/prepared waveform for
//    a Pin and load the drop down box with that waveform's name
//      How do we read DZ mode so we can update GDT?
//
//  FUTURE TODO LIST:
//    Need to add GUI for sequences (drop list of names, plus fields for
//    wavelets listed below Name, NotInPhase, JumpToWave, LoopCount,
//    ExtraSamples, Flag, FlagValue, EnableMarkers, JumpMode
//
///////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"

#define NO_SELECTED_WAVEFORM            "------------------------"
#define NO_SELECTED_WAVELET             NO_SELECTED_WAVEFORM
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

//#define TRACE_DSP_GDT		1               // Define to enable GDT tracing, don't define to disable GDT tracing

// The syntax generation macros were moved to UnisonGDTSupport.h 


//-----------------------------------------------------------------------------
// Helper function that sets editability of control.  Currently it's set to do a non-pin based
// call to UTL_GDT_Instrument::SetEditable, but it should be changed to pin based when
// that core function is working in UTL_GDT_Instrument.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::SetEditable(int prop_id, const PinML& pins, const BoolM& state)
{
  SetPropertyEditable(prop_id, state[UTL_SiteInfo::GetFirstActiveSite()]);
}

//-----------------------------------------------------------------------------
// Helper function that sets editability of control.  Currently it's set to do a non-pin based
// call to UTL_GDT_Instrument::SetEditable, but it should be changed to pin based when
// that core function is working in UTL_GDT_Instrument.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::SetEditable(int prop_id, int pinIdx, int siteNum, bool state)
{
    SetPropertyEditable(prop_id, state);
}

//-----------------------------------------------------------------------------
// Creates the GDT properties. The enumerated lists are supposed to be loaded by the GDT infrastructure 
// from the physical drivers that will be responsible for the XML files when such a file is selected. 
// Registration of GDT properties requires an ID, name, type, units, editable flag and optional tool 
// tip and property check flags.
//-----------------------------------------------------------------------------
int DSP_GDT_Instrument::Initialize()	
{
    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::Initialize()...\n");
   	#endif
		
    // Connection setup properties
	RegisterProperty(DSP_GDT_PR_CONNECT_MODE_DUT,		        new UTL_GDT_PROPERTY("Connect Mode DUT",        GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select a connection mode for use when DUT is used", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_MODE_COAX1,		        new UTL_GDT_PROPERTY("Connect Mode COAX1",      GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select a connection mode for use when COAX1 is used", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_MODE_COAX2,		        new UTL_GDT_PROPERTY("Connect Mode COAX2",      GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select a connection mode for use when COAX2 is used", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_MODE_COAX3,		        new UTL_GDT_PROPERTY("Connect Mode COAX3",      GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select a connection mode for use when COAX3 is used", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_MODE_LOOPBACK,          new UTL_GDT_PROPERTY("Connect Mode Loopback",   GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select a connection mode for use when loopback is used", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_METHOD,				    new UTL_GDT_PROPERTY("Connect Method",			GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select add to allow multiple simultaneous connections", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_CONNECT_DZ,				        new UTL_GDT_PROPERTY("Connect DZ",	            GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select DZ mode", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_RELAY_DSP_TO_DUT,  	            new UTL_GDT_PROPERTY("Relay DSP to DUT",        GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to connect DSP to DUT, open to disconnect this path", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_RELAY_DSP_TO_COAX1,			    new UTL_GDT_PROPERTY("Relay DSP to COAX1",      GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to connect DSP to COAX1, open to disconnect this path", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_RELAY_DSP_TO_COAX2,			    new UTL_GDT_PROPERTY("Relay DSP to COAX2",      GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to connect DSP to COAX2, open to disconnect this path", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_RELAY_DSP_TO_COAX3,			    new UTL_GDT_PROPERTY("Relay DSP to COAX3",      GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to connect DSP to COAX3, open to disconnect this path", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_RELAY_LOOPBACK, 			    new UTL_GDT_PROPERTY("Relay Loopback",          GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to create Loopback connection", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_RELAY_DSP_TO_ABUS,				new UTL_GDT_PROPERTY("Relay DSP to ABUS",       GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	READ_ONLY,	"Shows status of DSP to ABUS connection", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_RELAY_ABUS_TO_DUT,				new UTL_GDT_PROPERTY("Relay DUT to ABUS",       GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close to connect DUT to ABUS, open to disconnect this path", PROP_CHECK_ON));

    // DUT Impedance property (AWGHSB/SWG only)
  RegisterProperty(DSP_GDT_PR_DUT_IMPEDANCE, new UTL_GDT_PROPERTY("DUT Impedance", GDT_PROPERTY_TYPE_FLOAT, "Ohms", WRITEABLE, "Enter impedance value (resolves to hardware setting)", PROP_CHECK_OFF));

    // Gain properties (AWGHSB/SWG only)
	RegisterProperty(DSP_GDT_PR_ANALOG_GAIN,			        new UTL_GDT_PROPERTY("Analog Gain", 			GDT_PROPERTY_TYPE_FLOAT,	NO_UNITS,	WRITEABLE,	"Enter analog gain value", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_DIGITAL_GAIN,			        new UTL_GDT_PROPERTY("Digital Gain", 			GDT_PROPERTY_TYPE_FLOAT,	NO_UNITS,	WRITEABLE,	"Enter digital gain value", PROP_CHECK_OFF));

    // Configuration property (DCTM only)
	RegisterProperty(DSP_GDT_PR_CONFIGURATION,					new UTL_GDT_PROPERTY("Configuration", 			GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select configuration", PROP_CHECK_OFF));

    // Resolution property (Diamond instruments only)
	RegisterProperty(DSP_GDT_PR_RESOLUTION,					    new UTL_GDT_PROPERTY("Resolution", 			    GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select resolution mode", PROP_CHECK_OFF));

    // Offset mode property
  RegisterProperty(DSP_GDT_PR_OFFSET_MODE, new UTL_GDT_PROPERTY("Offset Mode", GDT_PROPERTY_TYPE_ENUM, NO_UNITS, WRITEABLE, "Select Common Mode offset mode", PROP_CHECK_ON));
  RegisterProperty(DSP_GDT_PR_OFFSET,      new UTL_GDT_PROPERTY("Offset",      GDT_PROPERTY_TYPE_FLOAT, "V", WRITEABLE, "Common Mode Offset DAC value to use for waveform", PROP_CHECK_OFF));

    // Clock properties
	RegisterProperty(DSP_GDT_PR_CLOCK_SOURCE,					new UTL_GDT_PROPERTY("Clock Source",			GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select where clock will be sourced from", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_CLOCK_SOURCE_SYNCREF,			new UTL_GDT_PROPERTY("Clock Source SyncRef",	GDT_PROPERTY_TYPE_STRING,	NO_UNITS,	WRITEABLE,	"Enter syncref that describes where clock will be sourced from", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_CLOCK_REFERENCE,			    new UTL_GDT_PROPERTY("Clock Reference",	        GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select which clock reference to use", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_RESOLVED_CLOCK_FREQ,	        new UTL_GDT_PROPERTY("Resolved Clock Freq",	    GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    READ_ONLY,	"Resolved clock frequency setting in hardware", PROP_CHECK_OFF));

    // Output clock property (HR instruments only)
	RegisterProperty(DSP_GDT_PR_OUTPUT_CLOCK_MODE,				new UTL_GDT_PROPERTY("Output Clock Mode",       GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select mode for output clock", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_OUTPUT_CLOCK_FREQ,				new UTL_GDT_PROPERTY("Output Clock Freq",       GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    WRITEABLE,	"Enter frequency of output clock", PROP_CHECK_OFF));
	//	RegisterProperty(DSP_GDT_PR_RELAY_OUTPUT_CLOCK,		        new UTL_GDT_PROPERTY("Relay Output Clock",      GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close relay to enable output clock", PROP_CHECK_OFF));

    // Decimation properties
	RegisterProperty(DSP_GDT_PR_DECIMATION,			            new UTL_GDT_PROPERTY("Decimation",	            GDT_PROPERTY_TYPE_UINT,	    NO_UNITS,	READ_ONLY,	"Decimation ratio", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_DIVIDER,			            new UTL_GDT_PROPERTY("Divider",                 GDT_PROPERTY_TYPE_UINT,	    NO_UNITS,	READ_ONLY,	"Divider value", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_POINT_CLOCK_DIVIDER,			new UTL_GDT_PROPERTY("PointClockDivider",       GDT_PROPERTY_TYPE_UINT,	    NO_UNITS,	READ_ONLY,	"Point Clock Divider value", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY,new UTL_GDT_PROPERTY("Reference Frequency",    GDT_PROPERTY_TYPE_FLOAT,    "Hz",       READ_ONLY,      "Sample Clock Reference Frequency", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_DIGITAL_FILTER,                 new UTL_GDT_PROPERTY("Digital Filter",          GDT_PROPERTY_TYPE_FLOAT,    "Hz",       READ_ONLY, "Digital Filter Cutoff Frequency", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_DOWN_DIGITAL_FILTER,            new UTL_GDT_PROPERTY("Decimation Digital Filter",GDT_PROPERTY_TYPE_FLOAT,   "Hz",       READ_ONLY, "Decimation Digital Filter Cutoff Frequency", PROP_CHECK_OFF));

    // Interpolation properties
	RegisterProperty(DSP_GDT_PR_INTERPOLATION,			        new UTL_GDT_PROPERTY("Interpolation",	    	GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Enable or disable intepolation mode", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_INTERPOLATION_RATIO,			new UTL_GDT_PROPERTY("Interpolation Ratio",     GDT_PROPERTY_TYPE_UINT,	    NO_UNITS,	WRITEABLE,	"Enter the interpolation ratio to use", PROP_CHECK_OFF));

  // Upconversion properties  (AWGHSB)
    RegisterProperty(DSP_GDT_PR_UPCONVERSION,			        new UTL_GDT_PROPERTY("Upconversion",		    GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Enable or disable upconversion", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_UPCONVERSION_CARRIER,			new UTL_GDT_PROPERTY("Upconvert Carrier",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    WRITEABLE,	"Enter carrier frequency to use for upconversion", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_UPCONVERSION_Q,			        new UTL_GDT_PROPERTY("Q Inversion",		        GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Select Q value to use", PROP_CHECK_OFF));

  // Downconversion properties (DIGHSB)
    RegisterProperty(DSP_GDT_PR_DOWNCONVERSION,			        new UTL_GDT_PROPERTY("Downconversion",		    GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Enable or disable downconversion", PROP_CHECK_ON));
	RegisterProperty(DSP_GDT_PR_DOWNCONVERSION_CARRIER,		    new UTL_GDT_PROPERTY("Downconvert Carrier",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    WRITEABLE,	"Enter carrier frequency to use for downconversion", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_DOWNCONVERSION_IF,			    new UTL_GDT_PROPERTY("IF",	                    GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    WRITEABLE,	"Enter intermediate frequency to use for downconversion", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_DOWNCONVERSION_LO,			    new UTL_GDT_PROPERTY("LO Frequency",	        GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    READ_ONLY,	"Calculated LO given your carrier frequency and IF downconversion", PROP_CHECK_OFF));

    // Low precision properties
    RegisterProperty(DSP_GDT_PR_LOW_PRECISION,			        new UTL_GDT_PROPERTY("Low Precision",	    	GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Enable or disable low precision mode", PROP_CHECK_OFF));

    // Low sampling properties
  RegisterProperty(DSP_GDT_PR_LOW_SAMPLING,            new UTL_GDT_PROPERTY("Low Sampling",           GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  WRITEABLE,  "Enable or disable low sampling mode",                           PROP_CHECK_ON)); 
  
  // Extended mode properties 
  RegisterProperty(DSP_GDT_PR_EXTENDED_FREQ_MODE,      new UTL_GDT_PROPERTY("Extended Mode",          GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  WRITEABLE,  "Enable or disable extended frequency mode",                     PROP_CHECK_ON)); 

    // Trigger properties
    RegisterProperty(DSP_GDT_PR_TRIGGER_START_STATE,			new UTL_GDT_PROPERTY("Start Trigger",		    GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Connect or disconnect start trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_STATE,			    new UTL_GDT_PROPERTY("Step Trigger",		    GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Connect or disconnecte step trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STOP_STATE,			    new UTL_GDT_PROPERTY("Stop Trigger",		    GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Connect or disconnect stop trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_NEXT_STATE,			    new UTL_GDT_PROPERTY("Next Trigger",		    GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Connect or disconnect next trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_GATE_STATE,			    new UTL_GDT_PROPERTY("Gate Trigger",		    GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Connect or disconnect gate trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_START_SOURCE,	        new UTL_GDT_PROPERTY("Start Trigger Source",	GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select source for start trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_SOURCE,	        new UTL_GDT_PROPERTY("Step Trigger Source",	    GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select source for step trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STOP_SOURCE,	        new UTL_GDT_PROPERTY("Stop Trigger Source",	    GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select source for stop trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_NEXT_SOURCE,	        new UTL_GDT_PROPERTY("Next Trigger Source",	    GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select source for next trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_GATE_SOURCE,	        new UTL_GDT_PROPERTY("Gate Trigger Source",	    GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select source for gate trigger", PROP_CHECK_ON));
    RegisterProperty(DSP_GDT_PR_TRIGGER_START_EVENT,			new UTL_GDT_PROPERTY("Start Trigger Event",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select event for start trigger (High, Low, Rising, Falling, Any Edge)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_EVENT,			    new UTL_GDT_PROPERTY("Step Trigger Event",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select event for step trigger (High, Low, Rising, Falling, Any Edge)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STOP_EVENT,			    new UTL_GDT_PROPERTY("Stop Trigger Event",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select event for stop trigger (High, Low, Rising, Falling, Any Edge)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_NEXT_EVENT,			    new UTL_GDT_PROPERTY("Next Trigger Event",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select event for next trigger (High, Low, Rising, Falling, Any Edge)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_GATE_EVENT,			    new UTL_GDT_PROPERTY("Gate Trigger Event",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select event for gate trigger (High, Low, Rising, Falling, Any Edge)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_START_SYNCREF,		    new UTL_GDT_PROPERTY("Start Trigger SyncRef",	GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	WRITEABLE,	"Enter SyncRef string when start trigger has a source of SyncBus", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_SYNCREF,		    new UTL_GDT_PROPERTY("Step Trigger SyncRef",	GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	WRITEABLE,	"Enter SyncRef string when step trigger has a source of SyncBus", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STOP_SYNCREF,		    new UTL_GDT_PROPERTY("Stop Trigger SyncRef",	GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	WRITEABLE,	"Enter SyncRef string when stop trigger has a source of SyncBus", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF,		    new UTL_GDT_PROPERTY("Next Trigger SyncRef",	GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	WRITEABLE,	"Enter SyncRef string when next trigger has a source of SyncBus", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_GATE_SYNCREF,		    new UTL_GDT_PROPERTY("Gate Trigger SyncRef",	GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	WRITEABLE,	"Enter SyncRef string when gate trigger has a source of SyncBus", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_INTERNAL_TRIGGER,	new UTL_GDT_PROPERTY("Step Internal Triggers",	GDT_PROPERTY_TYPE_UINT,     NO_UNITS,	WRITEABLE,	"Enter value for internal triggers", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_STEP_INTERNAL_PERIOD,   new UTL_GDT_PROPERTY("Step Internal Period",	GDT_PROPERTY_TYPE_FLOAT,    "S",	    WRITEABLE,	"Enter value for internal trigger period", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_TRIGGER_DELAY,		            new UTL_GDT_PROPERTY("Trigger Delay",	        GDT_PROPERTY_TYPE_FLOAT,    "S",	    WRITEABLE,	"Trigger delay value", PROP_CHECK_OFF));

    // Static DC output property (relay selects between signal or DC output)
    RegisterProperty(DSP_GDT_PR_STATIC_DC_VALUE,                new UTL_GDT_PROPERTY("Static DC Output Value",  GDT_PROPERTY_TYPE_FLOAT,	"V",	    WRITEABLE,	"Enter a value to enable a static DC output instead of AC signal", PROP_CHECK_OFF));

    // Function property
    RegisterProperty(DSP_GDT_PR_FUNCTION,                       new UTL_GDT_PROPERTY("Function",                GDT_PROPERTY_TYPE_ENUM,	    NO_UNITS,	WRITEABLE,	"Select DC or AC functionality", PROP_CHECK_OFF));

    // Sequencer flag property
    RegisterProperty(DSP_GDT_PR_SEQUENCER_FLAGS,                new UTL_GDT_PROPERTY("Sequencer Flags",         GDT_PROPERTY_TYPE_UINT,	    NO_UNITS,	WRITEABLE,	"Sequencer flags as a hexadecimal value", PROP_CHECK_OFF));

    // Marker properties (no marker data even for load since waveforms in Unison don't hold data so where would data come from?)
    RegisterProperty(DSP_GDT_PR_MARKER1,                        new UTL_GDT_PROPERTY("Marker 1",                GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,	WRITEABLE,	"Check to enable marker", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_MARKER2,                        new UTL_GDT_PROPERTY("Marker 2",                GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Check to enable marker", PROP_CHECK_OFF));

    // Waveform properties
  RegisterProperty(DSP_GDT_PR_WAVEFORM_NAME,           new UTL_GDT_PROPERTY("Waveform Name",          GDT_PROPERTY_TYPE_ENUM,     NO_UNITS,  WRITEABLE,  "Lists all valid waveforms defined for instrument",                PROP_CHECK_ON)); 
    RegisterProperty(DSP_GDT_PR_WAVEFORM_TYPE,		            new UTL_GDT_PROPERTY("Waveform Type",	        GDT_PROPERTY_TYPE_ENUM,   	NO_UNITS,	READ_ONLY,	"Indicates type of waveform selected", PROP_CHECK_OFF));

    // Resolved waveform settings in hardware (blank unless we have a selected and prepared waveform)
	RegisterProperty(DSP_GDT_PR_RESOLVED_RANGE,	                new UTL_GDT_PROPERTY("Resolved Range",		    GDT_PROPERTY_TYPE_FLOAT,    "V",	    READ_ONLY,	"Resolved range setting in hardware", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_RESOLVED_FILTER_FREQ,	        new UTL_GDT_PROPERTY("Resolved Filter Frequency",	GDT_PROPERTY_TYPE_FLOAT,"Hz",	    READ_ONLY,	"Resolved filter frequency setting in hardware", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_RESOLVED_SAMPLE_RATE,           new UTL_GDT_PROPERTY("Resolved Sample Rate",    GDT_PROPERTY_TYPE_FLOAT,    "Hz",	    READ_ONLY,	"Resolved sample rate setting in hardware", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_HARDWARE_RANGE,	                new UTL_GDT_PROPERTY("Hardware Range",		    GDT_PROPERTY_TYPE_FLOAT,    "V",	    READ_ONLY,	"Range setting in hardware", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_HARDWARE_FILTER_FREQ,	        new UTL_GDT_PROPERTY("Hardware Filter Frequency",	GDT_PROPERTY_TYPE_FLOAT,"Hz",	    READ_ONLY,	"Filter frequency setting in hardware", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_HARDWARE_SAMPLE_RATE,           new UTL_GDT_PROPERTY("Hardware Sample Rate",    GDT_PROPERTY_TYPE_FLOAT,    "Hz",	    READ_ONLY,	"Sample rate setting in hardware", PROP_CHECK_OFF));

    // Status properties
    RegisterProperty(DSP_GDT_PR_STATUS,                         new UTL_GDT_PROPERTY("Status",                  GDT_PROPERTY_TYPE_STRING,   NO_UNITS,	READ_ONLY,	"Instrument status", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_OVERRANGE,			            new UTL_GDT_PROPERTY("Over Range",	            GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	READ_ONLY,	"True if digitized data exceeded range of instrument", PROP_CHECK_OFF));

	// Waveform properties
	RegisterProperty(DSP_GDT_PR_WAVEFORM_RANGE,			        new UTL_GDT_PROPERTY("Range",			        GDT_PROPERTY_TYPE_FLOAT,	"V",	    READ_ONLY,	"Range to use for waveform (resolves to preset HW value)", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_WAVEFORM_FILTER_TYPE,			new UTL_GDT_PROPERTY("Filter",		        	GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	READ_ONLY,	"Select type of filter to use", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_WAVEFORM_FILTER_FREQ,			new UTL_GDT_PROPERTY("Filter Frequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    READ_ONLY,	"Low pass filter frequency (resolves to preset HW value)", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_WAVEFORM_POINTS,				new UTL_GDT_PROPERTY("Points",			        GDT_PROPERTY_TYPE_UINT,		NO_UNITS,	READ_ONLY,	"Total number of points in waveform", PROP_CHECK_OFF));
  	RegisterProperty(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE,    		new UTL_GDT_PROPERTY("Sample Rate",             GDT_PROPERTY_TYPE_FLOAT,    "Hz",       READ_ONLY,  "Sample rate for waveform (resolves to HW calculated final value)",PROP_CHECK_OFF)); 
	RegisterProperty(DSP_GDT_PR_WAVEFORM_LOOP_COUNT,			new UTL_GDT_PROPERTY("Loop Count",				GDT_PROPERTY_TYPE_UINT,		NO_UNITS,	READ_ONLY,	"Number of loops of waveform (0 = repeat forever)", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES,			new UTL_GDT_PROPERTY("UTP Averages",			GDT_PROPERTY_TYPE_UINT,		NO_UNITS,	READ_ONLY,	"Number of averages for waveform", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_WAVEFORM_SEL_OFFSET,			new UTL_GDT_PROPERTY("Selection Offset",	    GDT_PROPERTY_TYPE_UINT,		NO_UNITS,	READ_ONLY,	"Starting sample in selected subset of waveform", PROP_CHECK_OFF));
	RegisterProperty(DSP_GDT_PR_WAVEFORM_SEL_COUNT,		        new UTL_GDT_PROPERTY("Selection Count",		    GDT_PROPERTY_TYPE_UINT,		NO_UNITS,	READ_ONLY,	"Number of samples in selected subset of waveform", PROP_CHECK_OFF));
    RegisterProperty(DSP_GDT_PR_WAVEFORM_BAND_REJECT,			new UTL_GDT_PROPERTY("Band Reject Filter",		GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	READ_ONLY,	"Enable or disable band reject filtering", PROP_CHECK_OFF));

  // sequence specifice properties
  RegisterProperty(DSP_GDT_PR_SEQUENCE_WAVELET_NAME,   new UTL_GDT_PROPERTY("Wavelet Name",           GDT_PROPERTY_TYPE_ENUM,     NO_UNITS,  WRITEABLE,  "Lists all wavelets for selected sequence",                        PROP_CHECK_ON)); 
  RegisterProperty(DSP_GDT_PR_SEQUENCE_REPEAT_COUNT,   new UTL_GDT_PROPERTY("Repeat Count",           GDT_PROPERTY_TYPE_UINT,     NO_UNITS,  READ_ONLY,  "Number of repeats",                                               PROP_CHECK_OFF)); 
  RegisterProperty(DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES,  new UTL_GDT_PROPERTY("Extra Samples",          GDT_PROPERTY_TYPE_UINT,     NO_UNITS,  READ_ONLY,  "extra samples",                                                   PROP_CHECK_OFF)); 
  RegisterProperty(DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL,  new UTL_GDT_PROPERTY("Jump To Label",          GDT_PROPERTY_TYPE_STRING,   NO_UNITS,  READ_ONLY,  "Name of the wavelet to jump to",                                  PROP_CHECK_OFF));   
  RegisterProperty(DSP_GDT_PR_SEQUENCE_JUMP_MODE,      new UTL_GDT_PROPERTY("Jump Mode",              GDT_PROPERTY_TYPE_ENUM,     NO_UNITS,  READ_ONLY,  "Jump Mode",                                                       PROP_CHECK_OFF)); 
  RegisterProperty(DSP_GDT_PR_SEQUENCE_WAVELET_IN_PHASE,      new UTL_GDT_PROPERTY("In Phase",        GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "start the wavelet in phase",                                      PROP_CHECK_OFF)); 
  RegisterProperty(DSP_GDT_PR_SEQUENCE_WAVELET_ENABLE_MARKER, new UTL_GDT_PROPERTY("Marker Enabled",  GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNITS,  READ_ONLY,  "marker is enabled for the wavelet",                               PROP_CHECK_OFF)); 

	// Create and register GDT operations.
	RegisterOperation(DSP_GDT_OP_INITIALIZE,                    new UTL_GDT_OPERATION("Initialize"));
	RegisterOperation(DSP_GDT_OP_START,		                    new UTL_GDT_OPERATION("Start"));
  RegisterOperation(DSP_GDT_OP_PREPARE,                new UTL_GDT_OPERATION("Prepare")); 
	RegisterOperation(DSP_GDT_OP_STOP,		                    new UTL_GDT_OPERATION("Stop"));
  RegisterOperation(DSP_GDT_OP_APPLY_SEQUENCER_FLAGS,  new UTL_GDT_OPERATION("Apply Flags")); 
	RegisterOperation(DSP_GDT_OP_GEN_INTERNAL_TRIGGERS,		    new UTL_GDT_OPERATION("Generate Internal Triggers"));
	RegisterOperation(DSP_GDT_OP_APPLY_STATIC_DC_OUTPUT,		new UTL_GDT_OPERATION("Apply DC"));

	// Call the InitializeSpecific method (will be overridden by derived classes).  This method is 
	// responsible for loading panels and enumerations that are a "superset" of instruments.
	InitializeSpecific();
	
	// All fields of waveforms should be read-only (regardless of pins)
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_RANGE, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_POINTS, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_SEL_COUNT, false);
    SetPropertyEditable(DSP_GDT_PR_WAVEFORM_BAND_REJECT, false);

  SetPropertyEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME,  false);
  SetPropertyEditable(DSP_GDT_PR_SEQUENCE_REPEAT_COUNT,  false);
  SetPropertyEditable(DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES, false);
  SetPropertyEditable(DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL, false);
  SetPropertyEditable(DSP_GDT_PR_SEQUENCE_JUMP_MODE,     false);
  

#ifdef TRACE_DSP_GDT
    printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::Initialize()...\n");
#endif
		
    return 0;
}

//-----------------------------------------------------------------------------
// Creates the "superset" GDT panels and enumerations.  Will be overridden by physical drivers that
// derive from DSP_GDT_Instrument class and implement their own InitializeSpecific to load the
// appropriate GDT panels and enumerations for each physical instrument.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::InitializeSpecific()	
{
}

//-----------------------------------------------------------------------------
// Passes the instrument state to the GDT properties. The PinML that the GDT
// passes is created at run time out of the channels it is interested in.
// They are typically stored in the first active site, but we do not want to
// impose such a limitation. There is a service that can create such a PinML
// out of an array of tester resources. The Pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs. All Pin-based
// instrument Get APIs return M1D types and the GDT property Set APIs should
// accept PinML and M1D types or single-site types along with a Pin index and
// a site. The latter can be used also for non-Pin-based instruments.
// Note that such a call will be made for each hardware type of the Pins of
// interest. This is because each hardware type may imply a different set of
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::GetProperties(const PinML& Pins)
{
    #ifdef TRACE_DSP_GDT
	    printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::GetProperties() with %u pins {", Pins.GetNumPins());
  for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++) {
			printf("%s, ", (const char*)((*pinIter).GetName()));
		}
		printf("}\n");
   	#endif
	
    SiteIter    				siteIter;
	utl_IPinML 					internalPins = UTL_GetInternalPinML(Pins);
    utl_IPinMLIter 				iter;
	bool						atLeastOneConnection = false;

    // For each potential connection path, close relays that have connections (AWG may have more than one relay closed)
  internalPins.DisableInvalidPins();
  for (int idx = (int)DSP_TO_DUT; idx <= (int)DSP_LOOPBACK; ++idx) {
    DSP_CONNECT_PATH path = static_cast<DSP_CONNECT_PATH>(idx);
		
        // Check to ensure that the instrument supports a path before processing it.  If it doesn't support a relay
        // property for the current path in the loop, then no further processing necessary.
    if ((path == DSP_TO_COAX1 && !PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX1)) ||
        (path == DSP_TO_COAX2 && !PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX2)) ||
        (path == DSP_TO_COAX3 && !PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX3)) ||
        (path == DSP_TO_COAX4) ||
        (path == DSP_TO_DUT   && !PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_DUT)) ||
        (path == DSP_TO_ABUS  && !PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_ABUS)) ||
        (path == DSP_ABUS_TO_DUT && !PropertyExists(DSP_GDT_PR_RELAY_ABUS_TO_DUT)) ||
        (path == DSP_LOOPBACK && !PropertyExists(DSP_GDT_PR_RELAY_LOOPBACK)))
      continue;

        // Get the state and mode for this path
    ConnectStateM1D connectState(UTL::DSP.GetConnectState(Pins, path));
        DSPConnectModeM1D	connectMode = UTL::DSP.GetConnectMode(Pins, path);
		
        // Close relays for connection paths where necessary
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
			int 	pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			
            // Is it Pin/site connected for this path?
      bool connected(connectState[site][pinIndex] == CONNECT_ON);
			DSPConnectModeS	mode = connectMode[site][pinIndex];
			
			// Make sure we flag when a connection is made because we need to track case where
			// no active connection is present
			if (connected) 
				atLeastOneConnection = true;
                
            // Set relay and mode for each connection path as required and set mode editability
			// based on connected state.
      if (path == DSP_TO_COAX1 && PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX1)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX1, pinIndex, site, connected);
		if (PropertyExists(DSP_GDT_PR_CONNECT_MODE_COAX1))
                SetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX1, pinIndex, site, mode);
        //SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX1, pinIndex, site, connected);
            }
      else if (path == DSP_TO_COAX2 && PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX2)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX2, pinIndex, site, connected);
		if (PropertyExists(DSP_GDT_PR_CONNECT_MODE_COAX2))
                SetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX2, pinIndex, site, mode);
        //SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX2, pinIndex, site, connected);
            }
      else if (path == DSP_TO_COAX3 && PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX3)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX3, pinIndex, site, connected);
		if (PropertyExists(DSP_GDT_PR_CONNECT_MODE_COAX3))
                SetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX3, pinIndex, site, mode);
        //SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX3, pinIndex, site, connected);
            }
      else if (path == DSP_TO_DUT && PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_DUT)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_DUT, pinIndex, site, connected);
		if (PropertyExists(DSP_GDT_PR_CONNECT_MODE_DUT))
                SetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_DUT, pinIndex, site, mode);
        //SetEditable(DSP_GDT_PR_CONNECT_MODE_DUT, pinIndex, site, connected);
            }
      else if (path == DSP_LOOPBACK && PropertyExists(DSP_GDT_PR_RELAY_LOOPBACK)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_LOOPBACK, pinIndex, site, connected);
		if (PropertyExists(DSP_GDT_PR_CONNECT_MODE_LOOPBACK))
                SetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, pinIndex, site, mode);
        //SetEditable(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, pinIndex, site, connected);
            }
      else if (path == DSP_TO_ABUS && PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_ABUS)) {
                SetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_ABUS, pinIndex, site, connected);
				// NOTE: Has no mode to display, only a relay to indicate connected or not
            }
            else if (path == DSP_ABUS_TO_DUT && PropertyExists(DSP_GDT_PR_RELAY_ABUS_TO_DUT))
        SetPropertyValueBoolS(DSP_GDT_PR_RELAY_ABUS_TO_DUT, pinIndex, site, connected);
		}
	}			
	
    // DZ line
    if (PropertyExists(DSP_GDT_PR_CONNECT_DZ))
		SetPropertyValueIntM1D(DSP_GDT_PR_CONNECT_DZ, Pins, UTL::DSP.GetConnectDZMode(Pins));
	
    // Impedance related properties
    if (PropertyExists(DSP_GDT_PR_DUT_IMPEDANCE))
		SetPropertyValueFloatM1D(DSP_GDT_PR_DUT_IMPEDANCE, Pins, UTL::DSP.GetDUTImpedance(Pins));
	
    // Gain related properties
    if (PropertyExists(DSP_GDT_PR_ANALOG_GAIN))
		SetPropertyValueFloatM1D(DSP_GDT_PR_ANALOG_GAIN, Pins, UTL::DSP.GetGain(Pins, DSPGainTypeS(DSP_ANALOG_GAIN)));
    if (PropertyExists(DSP_GDT_PR_DIGITAL_GAIN))
		SetPropertyValueFloatM1D(DSP_GDT_PR_DIGITAL_GAIN, Pins, UTL::DSP.GetGain(Pins, DSPGainTypeS(DSP_DIGITAL_GAIN)));
	
    // Configuration related properties
    if (PropertyExists(DSP_GDT_PR_CONFIGURATION))
		SetPropertyValueIntM1D(DSP_GDT_PR_CONFIGURATION, Pins, UTL::DSP.GetConfiguration(Pins));

  // Resolution related properties
  if (PropertyExists(DSP_GDT_PR_RESOLUTION)) {
    DSPResolutionM1D resolution(UTL::DSP.GetResolution(Pins));
    SetPropertyValueIntM1D(DSP_GDT_PR_RESOLUTION, Pins, resolution);
    if (PropertyExists(DSP_GDT_PR_DUT_IMPEDANCE)) {
      for (iter = internalPins.Begin(); !iter.End(); ++iter) {
        // there are DIG pins supporting HS
        int pinIndex((*iter).GetPinIndex());
        SITE site((*iter).GetSite());
        bool isEnabled(DSP_RESOLUTION_HS == resolution[site][pinIndex]);
        if (!isEnabled)
          SetPropertyValueFloatS(DSP_GDT_PR_DUT_IMPEDANCE, pinIndex, site, DBL_MAX);
        SetEditable(DSP_GDT_PR_DUT_IMPEDANCE, pinIndex, site, isEnabled);
      }
    }
	}

  if (PropertyExists(DSP_GDT_PR_DIGITAL_FILTER)) {
    FloatM1D digitalFilter(Pins.GetNumPins());
    GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIGITAL_FILTER, Pins, digitalFilter);
    SetPropertyValueFloatM1D(DSP_GDT_PR_DIGITAL_FILTER, Pins, digitalFilter);
  }

  if (PropertyExists(DSP_GDT_PR_DOWN_DIGITAL_FILTER)) {
    FloatM1D digitalFilter(Pins.GetNumPins());
    GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIGITAL_FILTER, Pins, digitalFilter);
    SetPropertyValueFloatM1D(DSP_GDT_PR_DOWN_DIGITAL_FILTER, Pins, digitalFilter);
  }

  // Offset mode related properties. Set states of related relays for the offset mode.  Also, based on current value
  // of the offset mode, set the editable status of the offset value control.
  DSPOffsetModeM1D offsetMode;
  if (PropertyExists(DSP_GDT_PR_OFFSET_MODE)) 
  {
      offsetMode = UTL::DSP.GetOffsetMode(Pins);
      SetPropertyValueIntM1D(DSP_GDT_PR_OFFSET_MODE, Pins, offsetMode);
  }

  if (PropertyExists(DSP_GDT_PR_OFFSET)) 
  {
      FloatM1D offsetValues = UTL::DSP.GetCommonModeOffset(Pins);
      for (iter = internalPins.Begin(); !iter.End(); ++iter) 
      {
	  int  pinIndex((*iter).GetPinIndex());
	  SITE site    ((*iter).GetSite());
	  DSP_OFFSET_MODE mode(offsetMode[site][pinIndex]);
	  SetEditable(DSP_GDT_PR_OFFSET, pinIndex, site, DSP_OFFSET_GROUND != mode && DSP_OFFSET_DUT != mode);
	  SetPropertyValueFloatS(DSP_GDT_PR_OFFSET, pinIndex, site, (DSP_OFFSET_GROUND != mode && DSP_OFFSET_DUT != mode) ? offsetValues[site][pinIndex] : 0.0);
      }
  }

    // Clock source related properties and adjust the editability of the SyncRef property based on clock source.
  if (PropertyExists(DSP_GDT_PR_CLOCK_SOURCE)) {
		IntM1D	clockSource = UTL::DSP.GetClockSource(Pins);
		SetPropertyValueIntM1D(DSP_GDT_PR_CLOCK_SOURCE, Pins, clockSource);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
			bool    isClockSourceSyncBus = (clockSource[(*iter).GetSite()][(*iter).GetPinIndex()] == DSP_CLOCK_SYNCBUS);
			SetEditable(DSP_GDT_PR_CLOCK_SOURCE_SYNCREF, (*iter).GetPinIndex(), (*iter).GetSite(), isClockSourceSyncBus);
		}
    }

    // Clock reference related properties.
	if (PropertyExists(DSP_GDT_PR_CLOCK_REFERENCE))
		SetPropertyValueIntM1D(DSP_GDT_PR_CLOCK_REFERENCE, Pins, UTL::DSP.GetClockReference(Pins));

  // Interpolation related properties.
  if (PropertyExists(DSP_GDT_PR_INTERPOLATION)) {
		BoolM1D	interpolationState = UTL::DSP.GetInterpolationMode(Pins);
		
		SetPropertyValueBoolM1D(DSP_GDT_PR_INTERPOLATION, Pins, interpolationState);
		SetPropertyValueUnsignedM1D(DSP_GDT_PR_INTERPOLATION_RATIO, Pins, UTL::DSP.GetInterpolationRatio(Pins));
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
			bool    isEnabled = (interpolationState[(*iter).GetSite()][(*iter).GetPinIndex()] == true);
			SetEditable(DSP_GDT_PR_INTERPOLATION_RATIO, (*iter).GetPinIndex(), (*iter).GetSite(), isEnabled);
		}
    }

    // Upconversion related properties.
  if (PropertyExists(DSP_GDT_PR_UPCONVERSION)) {
		BoolM1D	upconversionState = UTL::DSP.GetUpconversionMode(Pins);

	SetPropertyValueBoolM1D  (DSP_GDT_PR_UPCONVERSION,         Pins, upconversionState); 
        SetPropertyValueFloatM1D (DSP_GDT_PR_UPCONVERSION_CARRIER, Pins, UTL::DSP.GetCarrier(Pins)); 
        SetPropertyValueIntM1D   (DSP_GDT_PR_UPCONVERSION_Q,       Pins, UTL::DSP.GetQInversion(Pins)); 
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
			bool    isEnabled = (upconversionState[(*iter).GetSite()][(*iter).GetPinIndex()] == true);
            
			SetEditable(DSP_GDT_PR_UPCONVERSION_CARRIER, (*iter).GetPinIndex(), (*iter).GetSite(), isEnabled);
			SetEditable(DSP_GDT_PR_UPCONVERSION_Q, (*iter).GetPinIndex(), (*iter).GetSite(), isEnabled);
		}
    }

    // Downconversion related properties.
  if (PropertyExists(DSP_GDT_PR_DOWNCONVERSION)) {
		BoolM1D	downconversionState = UTL::DSP.GetDownconversionMode(Pins);

	SetPropertyValueBoolM1D  (DSP_GDT_PR_DOWNCONVERSION,         Pins, downconversionState);
        SetPropertyValueFloatM1D (DSP_GDT_PR_DOWNCONVERSION_CARRIER, Pins, UTL::DSP.GetCarrier(Pins)); 
        SetPropertyValueFloatM1D (DSP_GDT_PR_DOWNCONVERSION_IF,      Pins, UTL::DSP.GetIF(Pins)); 
        SetPropertyValueFloatM1D (DSP_GDT_PR_DOWNCONVERSION_LO,      Pins, UTL::DSP.GetLOFrequency(Pins)); 
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
			bool    isEnabled = (downconversionState[(*iter).GetSite()][(*iter).GetPinIndex()] == true);

			SetEditable(DSP_GDT_PR_DOWNCONVERSION_CARRIER, (*iter).GetPinIndex(), (*iter).GetSite(), isEnabled);
			SetEditable(DSP_GDT_PR_DOWNCONVERSION_IF, (*iter).GetPinIndex(), (*iter).GetSite(), isEnabled);
		}
    }

    // Decimation
    if (PropertyExists(DSP_GDT_PR_DECIMATION))
    {
        SetPropertyValueUnsignedM1D(DSP_GDT_PR_DECIMATION, Pins, UTL::DSP.GetDecimationRatio(Pins));
    }

    // Point clock divider
    if (PropertyExists(DSP_GDT_PR_POINT_CLOCK_DIVIDER)) 
	{
      SetPropertyValueUnsignedM1D(DSP_GDT_PR_POINT_CLOCK_DIVIDER, Pins, UTL::DSP.GetPointClockDivider(Pins));
    }
 
    // Low precision properties
	if (PropertyExists(DSP_GDT_PR_LOW_PRECISION))
		SetPropertyValueBoolM1D(DSP_GDT_PR_LOW_PRECISION, Pins, UTL::DSP.GetLowPrecisionMode(Pins));

    // Low sampling properties
	if (PropertyExists(DSP_GDT_PR_LOW_SAMPLING))
		SetPropertyValueBoolM1D(DSP_GDT_PR_LOW_SAMPLING, Pins, UTL::DSP.GetLowSamplingMode(Pins));

    //  Extended frequency mode properties 
    if (PropertyExists(DSP_GDT_PR_EXTENDED_FREQ_MODE) )
    { 
      //        SetPropertyValueBoolM1D(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pins, UTL::DSP.GetLowSamplingMode(Pins)); 
    } 
 
    // Trigger delay property
	if (PropertyExists(DSP_GDT_PR_TRIGGER_DELAY))
		SetPropertyValueFloatM1D(DSP_GDT_PR_TRIGGER_DELAY, Pins, UTL::DSP.GetTriggerDelay(Pins));

    // Trigger state properties
  if (PropertyExists(DSP_GDT_PR_TRIGGER_START_STATE)) {
		IntM1D	triggerState = UTL::DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_START);
		IntM1D	triggerSource = UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_START);
 		
        SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_START_STATE, Pins, triggerState);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
		    int		pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			bool	isConnected = (triggerState[site][pinIndex] == CONNECT_ON);
			bool    isTriggerSyncBus = isConnected && (triggerSource[site][pinIndex] == DSP_TRIGGER_SYNCBUS);
	        SetEditable(DSP_GDT_PR_TRIGGER_START_SOURCE, pinIndex, site, isConnected);
    	    SetEditable(DSP_GDT_PR_TRIGGER_START_EVENT, pinIndex, site, isConnected);
       		SetEditable(DSP_GDT_PR_TRIGGER_START_SYNCREF, pinIndex, site, isTriggerSyncBus);
		}
    }
  if (PropertyExists(DSP_GDT_PR_TRIGGER_STEP_STATE)) {
		IntM1D	triggerState = UTL::DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_STEP);
		IntM1D	triggerSource = UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_STEP);
 		
        SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STEP_STATE, Pins, triggerState);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
		    int		pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			bool	isConnected = (triggerState[site][pinIndex] == CONNECT_ON);
			bool    isTriggerSyncBus = isConnected && (triggerSource[site][pinIndex] == DSP_TRIGGER_SYNCBUS);
	        SetEditable(DSP_GDT_PR_TRIGGER_STEP_SOURCE, pinIndex, site, isConnected);
    	    SetEditable(DSP_GDT_PR_TRIGGER_STEP_EVENT, pinIndex, site, isConnected);
       		SetEditable(DSP_GDT_PR_TRIGGER_STEP_SYNCREF, pinIndex, site, isTriggerSyncBus);
		}
    }
  if (PropertyExists(DSP_GDT_PR_TRIGGER_STOP_STATE)) {
		IntM1D	triggerState = UTL::DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_STOP);
		IntM1D	triggerSource = UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_STOP);
 		
        SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STOP_STATE, Pins, triggerState);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
		    int		pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			bool	isConnected = (triggerState[site][pinIndex] == CONNECT_ON);
			bool    isTriggerSyncBus = isConnected && (triggerSource[site][pinIndex] == DSP_TRIGGER_SYNCBUS);
	        SetEditable(DSP_GDT_PR_TRIGGER_STOP_SOURCE, pinIndex, site, isConnected);
    	    SetEditable(DSP_GDT_PR_TRIGGER_STOP_EVENT, pinIndex, site, isConnected);
       		SetEditable(DSP_GDT_PR_TRIGGER_STOP_SYNCREF, pinIndex, site, isTriggerSyncBus);
		}
    }
  if (PropertyExists(DSP_GDT_PR_TRIGGER_NEXT_STATE)) {
		IntM1D	triggerState = UTL::DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_NEXT);
		IntM1D	triggerSource = UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_NEXT);
 		
        SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_NEXT_STATE, Pins, triggerState);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
		    int		pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			bool	isConnected = (triggerState[site][pinIndex] == CONNECT_ON);
			bool    isTriggerSyncBus = isConnected && (triggerSource[site][pinIndex] == DSP_TRIGGER_SYNCBUS);
	        SetEditable(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, pinIndex, site, isConnected);
    	    SetEditable(DSP_GDT_PR_TRIGGER_NEXT_EVENT, pinIndex, site, isConnected);
       		SetEditable(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF, pinIndex, site, isTriggerSyncBus);
		}
    }
  if (PropertyExists(DSP_GDT_PR_TRIGGER_GATE_STATE)) {
		IntM1D	triggerState = UTL::DSP.GetTriggerConnectState(Pins, DSP_TRIGGER_GATE);
		IntM1D	triggerSource = UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_GATE);
 		
        SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_GATE_STATE, Pins, triggerState);
		
    for (iter = internalPins.Begin(); !iter.End(); iter++) {
		    int		pinIndex = (*iter).GetPinIndex();
			SITE	site = (*iter).GetSite();
			bool	isConnected = (triggerState[site][pinIndex] == CONNECT_ON);
			bool    isTriggerSyncBus = isConnected && (triggerSource[site][pinIndex] == DSP_TRIGGER_SYNCBUS);
	        SetEditable(DSP_GDT_PR_TRIGGER_GATE_SOURCE, pinIndex, site, isConnected);
    	    SetEditable(DSP_GDT_PR_TRIGGER_GATE_EVENT, pinIndex, site, isConnected);
       		SetEditable(DSP_GDT_PR_TRIGGER_GATE_SYNCREF, pinIndex, site, isTriggerSyncBus);
		}
    }
    
    // Trigger source properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_START_SOURCE))
	    SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_START_SOURCE, Pins, UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_START));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STEP_SOURCE))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pins, UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_STEP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STOP_SOURCE))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pins, UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_STOP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_NEXT_SOURCE))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pins, UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_NEXT));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_GATE_SOURCE))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pins, UTL::DSP.GetTriggerSource(Pins, DSP_TRIGGER_GATE));
    
    // Trigger event properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_START_EVENT))
	    SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_START_EVENT, Pins, UTL::DSP.GetTriggerEvent(Pins, DSP_TRIGGER_START));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STEP_EVENT))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STEP_EVENT, Pins, UTL::DSP.GetTriggerEvent(Pins, DSP_TRIGGER_STEP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STOP_EVENT))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_STOP_EVENT, Pins, UTL::DSP.GetTriggerEvent(Pins, DSP_TRIGGER_STOP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_NEXT_EVENT))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_NEXT_EVENT, Pins, UTL::DSP.GetTriggerEvent(Pins, DSP_TRIGGER_NEXT));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_GATE_EVENT))
		SetPropertyValueIntM1D(DSP_GDT_PR_TRIGGER_GATE_EVENT, Pins, UTL::DSP.GetTriggerEvent(Pins, DSP_TRIGGER_GATE));
    
    // Trigger syncref properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_START_SYNCREF))
	    SetPropertyValueStringM1D (DSP_GDT_PR_TRIGGER_START_SYNCREF, Pins, UTL::DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_START));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STEP_SYNCREF))
		SetPropertyValueStringM1D (DSP_GDT_PR_TRIGGER_STEP_SYNCREF, Pins, UTL::DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_STEP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_STOP_SYNCREF))
		SetPropertyValueStringM1D (DSP_GDT_PR_TRIGGER_STOP_SYNCREF, Pins, UTL::DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_STOP));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF))
		SetPropertyValueStringM1D (DSP_GDT_PR_TRIGGER_NEXT_SYNCREF, Pins, UTL::DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_NEXT));
	if (PropertyExists(DSP_GDT_PR_TRIGGER_GATE_SYNCREF))
		SetPropertyValueStringM1D (DSP_GDT_PR_TRIGGER_GATE_SYNCREF, Pins, UTL::DSP.GetTriggerSyncRef(Pins, DSP_TRIGGER_GATE));

    // Overrange property
	if (PropertyExists(DSP_GDT_PR_OVERRANGE))
		SetPropertyValueBoolM1D(DSP_GDT_PR_OVERRANGE, Pins, UTL::DSP.ReadOverrangeFlag(Pins));

    // Status property
	if (PropertyExists(DSP_GDT_PR_STATUS))
	{
		StringM1D channelStatus(Pins.GetNumPins(), "   N/A");
		GetIdriver()->GetPropertyManager()->ReadProperty(UTL_DSP_PR_STATUS, Pins, channelStatus, channelStatus);
		SetPropertyValueStringM1D(DSP_GDT_PR_STATUS, Pins, channelStatus );
	}

    // Function property
	if (PropertyExists(DSP_GDT_PR_FUNCTION))
		SetPropertyValueIntM1D(DSP_GDT_PR_FUNCTION, Pins, UTL::DSP.GetFunction(Pins));

    // Sequencer flags property
	if (PropertyExists(DSP_GDT_PR_SEQUENCER_FLAGS))
	    SetPropertyValueUnsignedM1D(DSP_GDT_PR_SEQUENCER_FLAGS, Pins, UTL::DSP.ReadAllSequencerFlags(Pins));

    // Marker properties
	if (PropertyExists(DSP_GDT_PR_MARKER1))
		SetPropertyValueBoolM1D(DSP_GDT_PR_MARKER1, Pins, UTL::DSP.GetMarkerState(Pins, DSP_MARKER_1));
	if (PropertyExists(DSP_GDT_PR_MARKER2))
		SetPropertyValueBoolM1D(DSP_GDT_PR_MARKER2, Pins, UTL::DSP.GetMarkerState(Pins, DSP_MARKER_2));

  // Static DC property
  if (PropertyExists(DSP_GDT_PR_STATIC_DC_VALUE)) {
    FloatM1D staticDc(Pins.GetNumPins());
    GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_STATIC_DC, Pins, staticDc);
    SetPropertyValueFloatM1D(DSP_GDT_PR_STATIC_DC_VALUE, Pins, staticDc);
  }

  // Resolved hardware settings
  if (PropertyExists(DSP_GDT_PR_RESOLVED_CLOCK_FREQ))
  {
      FloatM1D resolvedConverterRate(Pins.GetNumPins());
      GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_CONVERTER_RATE, Pins, resolvedConverterRate);
      SetPropertyValueFloatM1D(DSP_GDT_PR_RESOLVED_CLOCK_FREQ, Pins, resolvedConverterRate);
  }

	if (PropertyExists(DSP_GDT_PR_HARDWARE_SAMPLE_RATE)) 
	{ 
		FloatM1D sampleRate(Pins.GetNumPins());
		GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_SAMPLE_RATE, Pins, sampleRate);
		SetPropertyValueFloatM1D(DSP_GDT_PR_HARDWARE_SAMPLE_RATE, Pins, sampleRate);
    } 

	if (PropertyExists(DSP_GDT_PR_HARDWARE_FILTER_FREQ)) 
	{ 
		FloatM1D filterFreq(Pins.GetNumPins());
		GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, Pins, filterFreq);
		SetPropertyValueFloatM1D(DSP_GDT_PR_HARDWARE_FILTER_FREQ, Pins, filterFreq);
    } 

	if (PropertyExists(DSP_GDT_PR_HARDWARE_RANGE)) 
	{ 
		FloatM1D range(Pins.GetNumPins());
		GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_RANGE, Pins, range);
		SetPropertyValueFloatM1D(DSP_GDT_PR_HARDWARE_RANGE, Pins, range);
    } 

	// Waveform properties
	GetWaveformProperties(Pins);
	
    #ifdef TRACE_DSP_GDT

        printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::GetProperties()...\n");
   	#endif
}

//-----------------------------------------------------------------------------
// Gets properties related to waveforms
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::GetWaveformProperties(const PinML& Pins)
{
    #ifdef TRACE_DSP_GDT
	    printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::GetWaveformProperties() with %u pins { ", Pins.GetNumPins());
  for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++) {
			printf("%s ", (const char*)((*pinIter).GetName()));
		}
		printf("}\n");
   	#endif
	
	// Return immediately if waveforms don't need to be processed
  if (!PropertyExists(DSP_GDT_PR_WAVEFORM_NAME))
    return;

  UTL_WAVEFORM_MANAGER *dspWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  UTL_CONST_WAVEFORM_MAP_ITERATOR waveformIter;
	
	// Build an array of all waveform names for these Pins and load this array into the corresponding GDT control
	int					i = 0;
    int               numWaveforms = dspWM->GetWaveformCount()+dspWM->GetSequenceCount()+2;// Add extra one for blank needed by GDT 
	StringS1D			waveformNames(numWaveforms);	
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->GetFirstWaveform(waveformIter));
  UTL_DSP_WAVEFORM *selectedWaveform = NULL;

  waveformNames[i++] = NO_SELECTED_WAVEFORM; 

  while (waveform) {
    waveformNames[i++] = waveform->GetName();
    waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->GetNextWaveform(waveformIter));
  }
	
    // use this string of dashes as the divider between waveforms and sequences
    waveformNames[i++] = NO_SELECTED_WAVEFORM; 
   
    UTL_CONST_SEQUENCE_MAP_ITERATOR iSeq;
    UTL_DSP_SEQUENCE*           sequence = (UTL_DSP_SEQUENCE*)(dspWM->GetFirstSequence(iSeq));
    UTL_DSP_SEQUENCE*           selectedSequence = NULL; 
    while (sequence)
    {
        waveformNames[i++] = sequence->GetName();
	sequence = (UTL_DSP_SEQUENCE*)(dspWM->GetNextSequence(iSeq));
    }
    
	#ifdef TRACE_DSP_GDT

  for (i=0; i<numWaveforms; i++) {
       	printf("TRACE[DSP_GDT]=> Loading waveform named '%s' as enumeration in choice control...\n", (const char*)(waveformNames[i]));
	}
   	#endif
		
	LoadEnums(DSP_GDT_PR_WAVEFORM_NAME, waveformNames);
		StringS selectedWaveformName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pins[0]);

    StringM1D     waveformSelected(Pins.GetNumPins(), StringM(selectedWaveformName));
		SetPropertyValueStringM1D(DSP_GDT_PR_WAVEFORM_NAME, Pins, waveformSelected); 
   
#ifdef TRACE_DSP_GDT 
    	printf("TRACE[DSP_GDT]=> Initially selected waveform = '%s'\n", (const char*)selectedWaveformName);
   	#endif

    // For each selected waveform, check each of the Pins on that selected waveform for a resource that matches
    // a resource in the GDT property's Pins.  If there's a match, then the selected waveform has been selected
    // for those GDT property Pins.  Therefore, set the GDT property value for waveform to this waveform's name
    // and type and then update each of the resolved settings.
    
    UTL_CONST_SEQUENCE_ITERATOR iVSeq;
    sequence = (UTL_DSP_SEQUENCE*)(dspWM->GetFirstSelectedSequence(iVSeq)); 
     
    if ( sequence )
    {   
        //  if sequence is chosen, load enums for wavelet names
        if ( PropertyExists (DSP_GDT_PR_SEQUENCE_WAVELET_NAME) )
	{
	    // wavelet selection menu is deactivated when waveform is selected
	    SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pins, true);

	    int       waveletCount = sequence->GetWaveletCount();
	    StringS1D waveletNames(waveletCount);
	    for (int idx = 0; idx < waveletCount; idx++)
	    {
	        UTL_DSP_WAVELET* waveletPtr = dynamic_cast<UTL_DSP_WAVELET*>(sequence->GetWavelet(idx));
		DSPSequenceSetupStruct waveletSetup   = waveletPtr->GetSettings();
		waveletNames[idx] = waveletSetup.WaveformName;
	    }
	    LoadEnums(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, waveletNames); 
	}

        // Update values in controls for selected waveforms 
        while (sequence) 
        {
            StringS         sequenceName(sequence->GetName()); 
            utl_IPinML      sequencePins = UTL_GetInternalPinML(sequence->GetSelectedPins()); 
            utl_IPinMLIter  sequencePinsIter; 
             
            // Get the "per pin/site" properties from DSP hardware  
            for (sequencePinsIter = sequencePins.Begin(); !sequencePinsIter.End(); sequencePinsIter++) 
            { 
                utl_IPinML      gdtPins = UTL_GetInternalPinML(Pins); // the GetProperty Pins 
                utl_IPinMLIter  gdtPinsIter; 
                 
                for (gdtPinsIter = gdtPins.Begin(); !gdtPinsIter.End(); gdtPinsIter++) 
                { 
                    if ((*sequencePinsIter).GetResource() == (*gdtPinsIter).GetResource()) 
                    { 
                        int     pinIndex = (*gdtPinsIter).GetPinIndex(); 
                        SITE    site = (*gdtPinsIter).GetSite(); 
                         
                        SetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, pinIndex, site, sequenceName); 
                         
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_RANGE)) 
                        { 
                            FloatM1D    range = UTL::DSP.GetRange(sequenceName, Pins); 
                            if (range != UTL_VOID) 
                            { 
                                SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_RANGE, pinIndex, site, range[site][pinIndex]); 
                            } 
                        } 
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_FILTER_FREQ)) 
                        { 
                            FloatM1D    filterFreq = UTL::DSP.GetFilterFrequency(sequenceName, Pins); 
                            if (filterFreq != UTL_VOID) 
                            { 
                                SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_FILTER_FREQ, pinIndex, site, filterFreq[site][pinIndex]); 
                            } 
                        } 
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_SAMPLE_RATE)) 
                        { 
                            FloatM1D    sampleRate = UTL::DSP.GetSampleRate(sequenceName, Pins); 
                            if (sampleRate != UTL_VOID) 
                            { 
                                SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_SAMPLE_RATE, pinIndex, site, sampleRate[site][pinIndex]); 
                            } 
                        } 
                         
                        // Get the "per pin" properties from waveform itself 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE)) 
                        { 
                            SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_RANGE, pinIndex, site, (sequence->GetRange())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE)) 
                        { 
                            SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, pinIndex, site, sequence->GetFilter()); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ)) 
                        { 
                            SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, pinIndex, site, (sequence->GetFilterFrequency())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE)) 
                        { 
                            SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, pinIndex, site, (sequence->GetSampleRate())[SITE_1]); 
                        } 
#if 0
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS)) 
                        { 
                            SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_POINTS, pinIndex, site, (waveform->GetPoints())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT)) 
                        { 
                            SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, pinIndex, site, (waveform->GetLoopCount())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES)) 
                        { 
                            SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, pinIndex, site, (waveform->GetUTPAverages())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET)) 
                        { 
                            SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, pinIndex, site, (waveform->GetSelectionStartOffset())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT)) 
                        { 
                            SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_COUNT, pinIndex, site, (waveform->GetSelectionCount())[SITE_1]); 
                        } 
                        if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT)) 
                        { 
                            SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_BAND_REJECT, pinIndex, site, (waveform->GetBandRejectFilter())[SITE_1]); 
                        } 
#endif
                        selectedSequence = sequence; 
                    } 
                } 
            } 
             
            // Next selected waveform (if we didn't already find one for these pins) 
            if (selectedSequence == NULL) 
            { 
                sequence = (UTL_DSP_SEQUENCE*)(dspWM->GetNextSelectedSequence(iVSeq)); 
            } 
            else 
            { 
                sequence = NULL;      // Break out of loop since we already found our waveform 
            } 
        }
    }
    else
    {
        if (GetIdriver()->GetProperty(UTL_DSP_PR_WAVEFORM_NAME))
        {
            StringM1D waveformNames(Pins.GetNumPins(), "");
            GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_WAVEFORM_NAME, Pins, waveformNames);
            utl_IPinML pins(UTL_GetInternalPinML(Pins));
            utl_IPinMLIter pinIter;
            utl_IRDataM1DIter<SV_STRING> waveformItr(waveformNames, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->FindWaveform(*waveformItr));
                if (waveform)
                {
                    PinML const &intersectPins(Pins * waveform->GetPins());
                    if (intersectPins.GetNumPins())
                    {
                        StringS waveformName(waveform->GetName());

                        utl_IPinML pins(UTL_GetInternalPinML(intersectPins));
                        pins.DisableInvalidPins();

                        FloatM1D range = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_RANGE))
                            range = UTL::DSP.GetRange(waveformName, intersectPins);

                        FloatM1D filterFreq = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_FILTER_FREQ))
                            filterFreq = UTL::DSP.GetFilterFrequency(waveformName, intersectPins);

                        FloatM1D refFreq = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY))
                        {
                            refFreq.Resize(intersectPins.GetNumPins());
                            GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, intersectPins, refFreq);
                        }

                        UnsignedM1D divider = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_DIVIDER))
                        {
                            divider.Resize(intersectPins.GetNumPins());
                            //DSP.GetPointClockDivider() is only supported by Dighsb - do not use below
                            //SetPropertyValueUnsignedM1D(DSP_GDT_PR_DIVIDER, Pins, UTL::DSP.GetPointClockDivider(Pins));
                            //use this instead; retrieve the value directly from the property manager
                            GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIVIDER_VALUE, intersectPins, divider);
                        }

                        FloatM1D digitalFilter = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_DIGITAL_FILTER))
                        {
                            digitalFilter.Resize(intersectPins.GetNumPins());
                            GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIGITAL_FILTER, intersectPins, digitalFilter);
                        }

                        FloatM1D sampleRate = UTL_VOID;
                        if (PropertyExists(DSP_GDT_PR_RESOLVED_SAMPLE_RATE))
                            sampleRate = UTL::DSP.GetSampleRate(waveformName, intersectPins);

                        utl_IPinML gdtPins = UTL_GetInternalPinML(Pins);  // the GetProperty Pins
                        gdtPins.DisableInvalidPins();
                        utl_IPinMLIter gdtPinsIter;

                        for (gdtPinsIter = gdtPins.Begin(); !gdtPinsIter.End(); gdtPinsIter++)
                        {
                            int pinIndex = (*gdtPinsIter).GetPinIndex();
                            SITE site = (*gdtPinsIter).GetSite();
                            for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr)
                            {
                                if ((*pinItr).GetResource() == (*gdtPinsIter).GetResource())
                                {
                                    int index = (*pinItr).GetPinIndex();
                                    SetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, pinIndex, site, waveformName);

                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_TYPE))
                                    {
                                        const UTL_DSP_ARBITRARY_WAVEFORM *arbitraryWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
                                        bool isComplex(arbitraryWaveform != NULL && arbitraryWaveform->IsComplex());
                                        SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_TYPE, pinIndex, site, isComplex ? UTL_COMPLEX : UTL_REAL);
                                    }

                                    if (range != UTL_VOID)
                                        SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_RANGE, pinIndex, site, range[site][index]);
                                    if (filterFreq != UTL_VOID)
                                        SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_FILTER_FREQ, pinIndex, site, filterFreq[site][index]);
                                    if (refFreq != UTL_VOID)
                                        SetPropertyValueFloatS(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, pinIndex, site, refFreq[site][index]);
                                    if (divider != UTL_VOID)
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_DIVIDER, pinIndex, site, divider[site][index]);
                                    if (digitalFilter != UTL_VOID)
                                        SetPropertyValueFloatS(DSP_GDT_PR_DIGITAL_FILTER, pinIndex, site, digitalFilter[site][index]);
                                    if (sampleRate != UTL_VOID)
                                        SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_SAMPLE_RATE, pinIndex, site, sampleRate[site][index]);

                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE))
                                        SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_RANGE, pinIndex, site, (waveform->GetRange())[site]);
                                    int filterType = (int) (waveform->GetFilter());
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE))
                                    {
                                        SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, pinIndex, site, filterType);
                                    }
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ))
                                    {
                                        if (filterType == 0)   // bypass - not applicable
                                        {
                                            SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, pinIndex, site, 0.0);
                                        }
                                        else                   // low pass filter - display filter frequency
                                        {
                                            FloatS filterFreq((waveform->GetFilterFrequency())[site]);
                                            if (filterFreq == 0.0)
                                                filterFreq = DBL_MAX;
                                            SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, pinIndex, site, filterFreq);
                                        }
                                    }
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS))
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_POINTS, pinIndex, site, (waveform->GetPoints())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))
                                        SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, pinIndex, site, (waveform->GetSampleRate())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT))
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, pinIndex, site, (waveform->GetLoopCount())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES))
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, pinIndex, site, (waveform->GetUTPAverages())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET))
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, pinIndex, site, (waveform->GetSelectionStartOffset())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT))
                                        SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_COUNT, pinIndex, site, (waveform->GetSelectionCount())[site]);
                                    if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT))
                                        SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_BAND_REJECT, pinIndex, site, waveform->GetBandRejectFilter());
                                }
                            }
                        }
                        selectedWaveform = waveform;
                    }
                }
            }
        }
        else
        {
            UTL_CONST_WAVEFORM_ITERATOR vwaveIter;
            waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->GetFirstSelectedWaveform(vwaveIter));
            while (waveform)
            {
                StringS waveformName(waveform->GetName());
                PinML const &intersectPins(Pins * waveform->GetSelectedPins());
                if (intersectPins.GetNumPins())
                {
                    utl_IPinML pins(UTL_GetInternalPinML(intersectPins));
                    pins.DisableInvalidPins();
                    FloatM1D range = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_RESOLVED_RANGE))
                        range = UTL::DSP.GetRange(waveformName, intersectPins);
                    FloatM1D filterFreq = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_RESOLVED_FILTER_FREQ))
                        filterFreq = UTL::DSP.GetFilterFrequency(waveformName, intersectPins);
                    FloatM1D refFreq = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY))
                    {
                        refFreq.Resize(intersectPins.GetNumPins());
                        GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, intersectPins, refFreq);
                    }
                    UnsignedM1D divider = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_DIVIDER))
                    {
                        divider.Resize(intersectPins.GetNumPins());
                        GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIVIDER_VALUE, intersectPins, divider);
                    }
                    FloatM1D digitalFilter = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_DIGITAL_FILTER))
                    {
                        digitalFilter.Resize(intersectPins.GetNumPins());
                        GetIdriver()->GetPropertyManager()->GetProperty(UTL_DSP_PR_DIGITAL_FILTER, intersectPins, digitalFilter);
                    }
                    FloatM1D sampleRate = UTL_VOID;
                    if (PropertyExists(DSP_GDT_PR_RESOLVED_SAMPLE_RATE))
                        sampleRate = UTL::DSP.GetSampleRate(waveformName, intersectPins);
                    utl_IPinML gdtPins = UTL_GetInternalPinML(Pins);  // the GetProperty Pins
                    gdtPins.DisableInvalidPins();
                    utl_IPinMLIter gdtPinsIter;
                    for (gdtPinsIter = gdtPins.Begin(); !gdtPinsIter.End(); gdtPinsIter++)
                    {
                        int pinIndex = (*gdtPinsIter).GetPinIndex();
                        SITE site = (*gdtPinsIter).GetSite();
                        for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr)
                        {
                            if ((*pinItr).GetResource() == (*gdtPinsIter).GetResource())
                            {
                                int index = (*pinItr).GetPinIndex();
                                SetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, pinIndex, site, waveformName);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_TYPE))
                                {
                                    const UTL_DSP_ARBITRARY_WAVEFORM *arbitraryWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
                                    bool isComplex(arbitraryWaveform != NULL && arbitraryWaveform->IsComplex());
                                    SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_TYPE, pinIndex, site, isComplex ? UTL_COMPLEX : UTL_REAL);
                                }
                                if (range != UTL_VOID)
                                    SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_RANGE, pinIndex, site, range[site][index]);
                                if (filterFreq != UTL_VOID)
                                    SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_FILTER_FREQ, pinIndex, site, filterFreq[site][index]);
                                if (refFreq != UTL_VOID)
                                    SetPropertyValueFloatS(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, pinIndex, site, refFreq[site][index]);
                                if (divider != UTL_VOID)
                                    SetPropertyValueUnsignedS(DSP_GDT_PR_DIVIDER, pinIndex, site, divider[site][index]);
                                if (digitalFilter != UTL_VOID)
                                    SetPropertyValueFloatS(DSP_GDT_PR_DIGITAL_FILTER, pinIndex, site, digitalFilter[site][index]);
                                if (sampleRate != UTL_VOID)
                                    SetPropertyValueFloatS(DSP_GDT_PR_RESOLVED_SAMPLE_RATE, pinIndex, site, sampleRate[site][index]);
                                // Get the "per pin" properties from waveform itself
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE))
                                  SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_RANGE, pinIndex, site, (waveform->GetRange())[site]);
                                int filterType = (int) (waveform->GetFilter());
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE))
                                {
                                    SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, pinIndex, site, filterType);
                                }
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ)) 
                                {
                                    if (filterType == 0)   // bypass - not applicable
                                    {
                                        SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, pinIndex, site, 0.0);
                                    }
                                    else                   // low pass filter - display filter frequency 
                                    {
                                        FloatS filterFreq((waveform->GetFilterFrequency())[site]);
                                        if (filterFreq == 0.0)
                                            filterFreq = DBL_MAX;
                                        SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, pinIndex, site, filterFreq);
                                    }
                                }
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS))
                                  SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_POINTS, pinIndex, site, (waveform->GetPoints())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))
                                  SetPropertyValueFloatS(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, pinIndex, site, (waveform->GetSampleRate())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT))
                                  SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, pinIndex, site, (waveform->GetLoopCount())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES))
                                  SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, pinIndex, site, (waveform->GetUTPAverages())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET))
                                  SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, pinIndex, site, (waveform->GetSelectionStartOffset())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT))
                                  SetPropertyValueUnsignedS(DSP_GDT_PR_WAVEFORM_SEL_COUNT, pinIndex, site, (waveform->GetSelectionCount())[site]);
                                if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT))
                                  SetPropertyValueIntS(DSP_GDT_PR_WAVEFORM_BAND_REJECT, pinIndex, site, waveform->GetBandRejectFilter());
                    
                                selectedWaveform = waveform;
                                break;
                            }
                        }
                    }
                }

                if (!selectedWaveform)
                        waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->GetNextSelectedWaveform(vwaveIter));
                else
                        waveform = NULL;	// Break out of loop since we already found our waveform
            }
        }
    }
    // If no waveform is selected, then update the waveform properties to show that
    if ((selectedWaveform == NULL) && (selectedSequence == NULL) )
    { 
        if (PropertyExists(DSP_GDT_PR_WAVEFORM_NAME)) 
				SetPropertyValueStringM1D(DSP_GDT_PR_WAVEFORM_NAME, Pins, StringM1D(Pins.GetNumPins(), NO_SELECTED_WAVEFORM));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE))
      //SetPropertyValueStringM1D(DSP_GDT_PR_WAVEFORM_RANGE, Pins, StringM1D(Pins.GetNumPins(), ""));
		    	SetPropertyValueFloatM1D(DSP_GDT_PR_WAVEFORM_RANGE, Pins, FloatM1D(Pins.GetNumPins(), 0.0));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE))
				SetPropertyValueIntM1D(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pins, IntM1D(Pins.GetNumPins(), -1));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ))
      SetPropertyValueFloatM1D(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pins, FloatM1D(Pins.GetNumPins(), DBL_MAX));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS))
		    	SetPropertyValueUnsignedM1D(DSP_GDT_PR_WAVEFORM_POINTS, Pins, UnsignedM1D(Pins.GetNumPins(), 0));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))
		    	SetPropertyValueFloatM1D(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pins, FloatM1D(Pins.GetNumPins(), 0.0));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT))
		    	SetPropertyValueUnsignedM1D(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pins, IntM1D(Pins.GetNumPins(), 1));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES))
		    	SetPropertyValueUnsignedM1D(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pins, IntM1D(Pins.GetNumPins(), 1));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET))
		    	SetPropertyValueUnsignedM1D(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pins, IntM1D(Pins.GetNumPins(), 0));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT))
		    	SetPropertyValueUnsignedM1D(DSP_GDT_PR_WAVEFORM_SEL_COUNT, Pins, IntM1D(Pins.GetNumPins(), -1));
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT))
		    	SetPropertyValueIntM1D(DSP_GDT_PR_WAVEFORM_BAND_REJECT, Pins, IntM1D(Pins.GetNumPins(), -1));
    if (PropertyExists(DSP_GDT_PR_RESOLVED_RANGE))
      SetPropertyValueFloatM1D(DSP_GDT_PR_RESOLVED_RANGE, Pins, FloatM1D(Pins.GetNumPins(), 0.0));
    if (PropertyExists(DSP_GDT_PR_RESOLVED_FILTER_FREQ))
      SetPropertyValueFloatM1D(DSP_GDT_PR_RESOLVED_FILTER_FREQ, Pins, FloatM1D(Pins.GetNumPins(), DBL_MAX));
    if (PropertyExists(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY))
      SetPropertyValueFloatM1D(DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, Pins, FloatM1D(Pins.GetNumPins(), 0.0));
    if (PropertyExists(DSP_GDT_PR_DIVIDER))
      SetPropertyValueUnsignedM1D(DSP_GDT_PR_DIVIDER, Pins, UnsignedM1D(Pins.GetNumPins(), 1));
    if (PropertyExists(DSP_GDT_PR_DIGITAL_FILTER))
      SetPropertyValueFloatM1D(DSP_GDT_PR_DIGITAL_FILTER, Pins, FloatM1D(Pins.GetNumPins(), DBL_MAX));
    if (PropertyExists(DSP_GDT_PR_RESOLVED_SAMPLE_RATE))
      SetPropertyValueFloatM1D(DSP_GDT_PR_RESOLVED_SAMPLE_RATE, Pins, FloatM1D(Pins.GetNumPins(), 0.0));
	}

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::GetWaveformProperties()...\n");
   	#endif
}


//-----------------------------------------------------------------------------
// This method is used to handle situations where user changes to one control affect the values or
// visibility state of other controls.  For example, a mutually exclusive set of relays...closing
// one should force the others open.  Another example could be a drop down list control that's only
// enabled or visible when a relay is closed that corresponds to it's usage.
//
// NOTE: If a property does not exist for the given Pin PropertyHasNewValue returns false.
//
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::CheckProperties(const PinM& Pin)
{
    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::CheckProperties()...\n");
   	#endif
	
    bool    isTriggerConnected;
    utl_IPinML 					internalPins = UTL_GetInternalPinML(Pin);
    utl_IPinMLIter 				iter;
	
    // Only allow connect mode to be enabled if it's corresponding relay is closed.
  /*if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX1, Pin))
        SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX1, Pin, BoolM(GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX1, Pin)));
  else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX2, Pin))
        SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX2, Pin, BoolM(GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX2, Pin)));
  else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX3, Pin))
        SetEditable(DSP_GDT_PR_CONNECT_MODE_COAX3, Pin, BoolM(GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX3, Pin)));
  else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_DUT, Pin))
        SetEditable(DSP_GDT_PR_CONNECT_MODE_DUT, Pin, BoolM(GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_DUT, Pin)));
  else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_LOOPBACK, Pin))
        SetEditable(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, Pin, BoolM(GetPropertyValueBoolS(DSP_GDT_PR_RELAY_LOOPBACK, Pin)));
  */

  // Make common mode value editable only if offset mode is internal or dut_ref
  if (PropertyHasNewValue(DSP_GDT_PR_OFFSET_MODE, Pin)) 
  {
      DSPOffsetModeS mode(static_cast<DSPOffsetModeS>(GetPropertyValueIntS(DSP_GDT_PR_OFFSET_MODE, Pin)));

      if (DSP_OFFSET_GROUND != mode && DSP_OFFSET_DUT != mode)
      {
          SetEditable(DSP_GDT_PR_OFFSET, Pin, true);
      }
      else
      {
          for (iter = internalPins.Begin(); !iter.End(); ++iter)
          {
              int  pinIndex((*iter).GetPinIndex());
              SITE site    ((*iter).GetSite());
              SetPropertyValueFloatS(DSP_GDT_PR_OFFSET, pinIndex, site, 0.0);
          }
          SetEditable(DSP_GDT_PR_OFFSET, Pin, false);
      }
  }

    // Make the clock source sync ref control editable only if clock source is SyncBus.
  if (PropertyHasNewValue(DSP_GDT_PR_CLOCK_SOURCE, Pin)) {
    bool isEditable((DSPClockSourceS)GetPropertyValueIntS(DSP_GDT_PR_CLOCK_SOURCE, Pin) == DSP_CLOCK_SYNCBUS);
        SetEditable(DSP_GDT_PR_CLOCK_SOURCE_SYNCREF, Pin, BoolM(isEditable));
    }

    // START Trigger
    // Make the source and event controls editable only if trigger is connected.  Additionally,
    // make the sync ref control editable only if the trigger source is sync bus.
	isTriggerConnected = (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON);
  if (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_STATE, Pin) || PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin)) {
        SetEditable(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin, BoolM(isTriggerConnected));
        SetEditable(DSP_GDT_PR_TRIGGER_START_EVENT, Pin, BoolM(isTriggerConnected));
		bool    isTriggerSyncBus = isTriggerConnected && ((DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin) == DSP_TRIGGER_SYNCBUS);
        SetEditable(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin, BoolM(isTriggerSyncBus));
    }

    // STEP Trigger
    // Make the source and event controls editable only if trigger is connected.  Additionally,
    // make the sync ref control editable only if the trigger source is sync bus.
	isTriggerConnected = (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STEP_STATE, Pin) == (int)CONNECT_ON);
  if (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_STATE, Pin) || PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pin)) {
        SetEditable(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pin, BoolM(isTriggerConnected));
        SetEditable(DSP_GDT_PR_TRIGGER_STEP_EVENT, Pin, BoolM(isTriggerConnected));
		bool    isTriggerSyncBus = isTriggerConnected && ((DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pin) == DSP_TRIGGER_SYNCBUS);
        SetEditable(DSP_GDT_PR_TRIGGER_STEP_SYNCREF, Pin, BoolM(isTriggerSyncBus));
    }

    // STOP Trigger
    // Make the source and event controls editable only if trigger is connected.  Additionally,
    // make the sync ref control editable only if the trigger source is sync bus.
	isTriggerConnected = (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STOP_STATE, Pin) == (int)CONNECT_ON);
  if (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_STATE, Pin) || PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pin)) {
        SetEditable(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pin, BoolM(isTriggerConnected));
        SetEditable(DSP_GDT_PR_TRIGGER_STOP_EVENT, Pin, BoolM(isTriggerConnected));
		bool    isTriggerSyncBus = isTriggerConnected && ((DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pin) == DSP_TRIGGER_SYNCBUS);
        SetEditable(DSP_GDT_PR_TRIGGER_STOP_SYNCREF, Pin, BoolM(isTriggerSyncBus));
    }

    // NEXT Trigger
    // Make the source and event controls editable only if trigger is connected.  Additionally,
    // make the sync ref control editable only if the trigger source is sync bus.
	isTriggerConnected = (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_NEXT_STATE, Pin) == (int)CONNECT_ON);
  if (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_STATE, Pin) || PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pin)) {
        SetEditable(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pin, BoolM(isTriggerConnected));
        SetEditable(DSP_GDT_PR_TRIGGER_NEXT_EVENT, Pin, BoolM(isTriggerConnected));
		bool    isTriggerSyncBus = isTriggerConnected && ((DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pin) == DSP_TRIGGER_SYNCBUS);
        SetEditable(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF, Pin, BoolM(isTriggerSyncBus));
    }

    // GATE Trigger
    // Make the source and event controls editable only if trigger is connected.  Additionally,
    // make the sync ref control editable only if the trigger source is sync bus.
	isTriggerConnected = (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_GATE_STATE, Pin) == (int)CONNECT_ON);
  if (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_STATE, Pin) || PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pin)) {
        SetEditable(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pin, BoolM(isTriggerConnected));
        SetEditable(DSP_GDT_PR_TRIGGER_GATE_EVENT, Pin, BoolM(isTriggerConnected));

		bool    isTriggerSyncBus = isTriggerConnected && ((DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pin) == DSP_TRIGGER_SYNCBUS);
        SetEditable(DSP_GDT_PR_TRIGGER_GATE_SYNCREF, Pin, BoolM(isTriggerSyncBus));
    }

    // Make the interpolation ratio control editable only if interpolation is enabled.
  if (PropertyHasNewValue(DSP_GDT_PR_INTERPOLATION, Pin)) {
		bool    interpolationEnabled = GetPropertyValueBoolS(DSP_GDT_PR_INTERPOLATION, Pin);
		SetEditable(DSP_GDT_PR_INTERPOLATION_RATIO, Pin, BoolM(interpolationEnabled));
    }

    // Make the carrier and Q controls editable only if upconversion is enabled.
  if (PropertyHasNewValue(DSP_GDT_PR_UPCONVERSION, Pin)) {
		bool    upconversionEnabled = GetPropertyValueBoolS(DSP_GDT_PR_UPCONVERSION, Pin);

        SetEditable(DSP_GDT_PR_UPCONVERSION_CARRIER, Pin, BoolM(upconversionEnabled));
        SetEditable(DSP_GDT_PR_UPCONVERSION_Q, Pin, BoolM(upconversionEnabled));
    }

    // Make the carrier and IF controls editable only if downconversion is enabled.
  if (PropertyHasNewValue(DSP_GDT_PR_DOWNCONVERSION, Pin)) {
		bool    downconversionEnabled = GetPropertyValueBoolS(DSP_GDT_PR_DOWNCONVERSION, Pin);

        SetEditable(DSP_GDT_PR_DOWNCONVERSION_CARRIER, Pin, BoolM(downconversionEnabled));
        SetEditable(DSP_GDT_PR_DOWNCONVERSION_IF, Pin, BoolM(downconversionEnabled));
        SetEditable(DSP_GDT_PR_DOWNCONVERSION_LO,      Pin, BoolM(downconversionEnabled)); 

    } 

    // Low sampling properties 'checked', uncheck extended mode
    if (PropertyExists(DSP_GDT_PR_LOW_SAMPLING) && PropertyHasNewValue(DSP_GDT_PR_LOW_SAMPLING, Pin)) 
    { 
        bool    lowSamplingChecked = GetPropertyValueBoolS(DSP_GDT_PR_LOW_SAMPLING, Pin); 

        if (PropertyExists(DSP_GDT_PR_EXTENDED_FREQ_MODE) && lowSamplingChecked)
        { 
	    SetPropertyValueBoolM(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pin, BoolM(false));
        } 
    } 

    // Extended Frequency Mode properties 'checked', uncheck low sampling 
    if (PropertyExists(DSP_GDT_PR_EXTENDED_FREQ_MODE) && PropertyHasNewValue(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pin)) 
    { 
        bool    extendedFreqChecked = GetPropertyValueBoolS(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pin); 

        if (PropertyExists(DSP_GDT_PR_EXTENDED_FREQ_MODE) && extendedFreqChecked)
        { 
	    SetPropertyValueBoolM(DSP_GDT_PR_LOW_SAMPLING, Pin, BoolM(false));
        } 
    } 


    // When a waveform is selected, update all of the waveform parameters accordingly
  if (PropertyHasNewValue(DSP_GDT_PR_WAVEFORM_NAME, Pin)) {
        // The GDT controls corresponding to a waveform's data, as well as the Prepare Operation button, 
 
        StringS                 waveformName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pin); 
        UTL_WAVEFORM_MANAGER*   dspWM    = UTL_WAVEFORM_MANAGER::GetDSPInstance(); 
        UTL_DSP_WAVEFORM*       waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(dspWM->FindWaveform(waveformName)); 
        UTL_DSP_SEQUENCE*       sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(dspWM->FindSequence(waveformName)); 

	if ( sequence )
	{
	    if ( PropertyExists (DSP_GDT_PR_SEQUENCE_WAVELET_NAME) )
	    {
	        // wavelet selection menu is deactivated when waveform is selected
	        SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, true);

		int       waveletCount = sequence->GetWaveletCount();
		StringS1D waveletNames(waveletCount);
		for (int idx = 0; idx < waveletCount; idx++)
		{
		    UTL_DSP_WAVELET* waveletPtr = dynamic_cast<UTL_DSP_WAVELET*>(sequence->GetWavelet(idx));
		    DSPSequenceSetupStruct waveletSetup   = waveletPtr->GetSettings();
		    waveletNames[idx] = waveletSetup.WaveformName;
		}
		LoadEnums(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, waveletNames); 
	    }

            // Get values that must be obtained from the waveform itself (values that don't require prepare) 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE)) 
            { 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_RANGE, Pin,  sequence->GetRange()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ))   
            { 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pin, sequence->GetFilterFrequency()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))   
            { 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pin, sequence->GetSampleRate()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET)) 
            { 
	        SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pin, FloatM(0));
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS)) 
            { 
                SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_POINTS, Pin, IntM(0)); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE)) 
            { 
                DSPFilterTypeM  filter(sequence->GetFilter()); 
                SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pin, filter); 
            } 

	}
	else if ( waveform )
	{
            // Get values that must be obtained from the waveform itself (values that don't require prepare) 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_RANGE, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_RANGE, Pin,  waveform->GetRange()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ))   
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pin, waveform->GetFilterFrequency()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))   
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pin, waveform->GetSampleRate()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pin, false); 
                SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pin, waveform->GetSelectionStartOffset()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_SEL_COUNT, Pin, false); 
                SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_SEL_COUNT, Pin, waveform->GetSelectionCount()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_BAND_REJECT, Pin, false); 
                SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_BAND_REJECT, Pin, DSPFilterTypeM(waveform->GetBandRejectFilter())); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE)) 
            { 
                DSPFilterTypeM  filter(waveform->GetFilter()); 
                SetEditable(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pin, false); 
                SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pin, filter); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_POINTS, Pin, false); 
                SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_POINTS, Pin, waveform->GetPoints()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, false); 
                SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, waveform->GetLoopCount()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, false); 
                SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, waveform->GetUTPAverages()); 
            } 
	    
	    // wavelet selection menu is deactivated when waveform is selected
            SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, false);
	}
    }

    if (PropertyHasNewValue(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin)) 
    {
        StringS                 sequenceName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pin); 
        StringS                 waveletName  = GetPropertyValueStringS(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin); 
        UTL_WAVEFORM_MANAGER*   dspWM        = UTL_WAVEFORM_MANAGER::GetDSPInstance(); 
        UTL_DSP_SEQUENCE*       sequence     = dynamic_cast<UTL_DSP_SEQUENCE*>(dspWM->FindSequence(sequenceName)); 
	UTL_DSP_WAVELET*        waveletPtr   = dynamic_cast<UTL_DSP_WAVELET*> (sequence->Find(waveletName));
	DSPSequenceSetupStruct  waveletSetup = waveletPtr->GetSettings();

	if (waveletPtr)
	{
	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES))
	    { 
	      SetEditable(DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES, Pin, false); 
	      SetPropertyValueUnsignedM(DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES, Pin, waveletSetup.ExtraSamples);
	    } 

	    if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT)) 
	    { 
	        SetEditable(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, false); 
		SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, waveletSetup.LoopCount);
	    } 

	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_REPEAT_COUNT)) 
	    { 
	        SetEditable(DSP_GDT_PR_SEQUENCE_REPEAT_COUNT, Pin, false); 
		SetPropertyValueUnsignedM(DSP_GDT_PR_SEQUENCE_REPEAT_COUNT, Pin, waveletSetup.RepeatCount);
	    } 
	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL))
	    {
	        SetEditable(DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL, Pin, false); 
		SetPropertyValueStringM(DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL, Pin, waveletSetup.LoopToWavelet);
	    }
	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_JUMP_MODE))
	    {
	        SetEditable(DSP_GDT_PR_SEQUENCE_JUMP_MODE, Pin, false); 
		if ( waveletSetup.JumpMode == DSPJumpModeM(DSP_JUMP_IMMEDIATE) )
  		    SetPropertyValueStringM(DSP_GDT_PR_SEQUENCE_JUMP_MODE, Pin, StringM("DSP_JUMP_IMMEDIATE"));
		else
		    SetPropertyValueStringM(DSP_GDT_PR_SEQUENCE_JUMP_MODE, Pin, StringM("DSP_JUMP_SEAMLESS"));
	    }
	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_WAVELET_IN_PHASE))
	    {
	        SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_IN_PHASE, Pin, false); 
		SetPropertyValueBoolM(DSP_GDT_PR_SEQUENCE_WAVELET_IN_PHASE, Pin, waveletSetup.NotInPhase);
	    }
	    if (PropertyExists(DSP_GDT_PR_SEQUENCE_WAVELET_ENABLE_MARKER))
	    {
	        SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_ENABLE_MARKER, Pin, false); 
		SetPropertyValueBoolM(DSP_GDT_PR_SEQUENCE_WAVELET_ENABLE_MARKER, Pin, waveletSetup.EnableMarkers);
	    }

	}

	if (sequence)
	{
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_RANGE)) 
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_RANGE, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_RANGE, Pin,  sequence->GetRange()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_FREQ))   
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_FILTER_FREQ, Pin, sequence->GetFilterFrequency()); 
            } 
            if (PropertyExists(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE))   
            { 
                SetEditable(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pin, false); 
                SetPropertyValueFloatM(DSP_GDT_PR_WAVEFORM_SAMPLE_RATE, Pin, sequence->GetSampleRate()); 
            } 
	}

#if 0
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_OFFSET)) {
            SetEditable(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pin, true);
                    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_SEL_OFFSET, Pin, dspSequence->GetSelectionStartOffset()); 
        }
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_SEL_COUNT)) {
            SetEditable(DSP_GDT_PR_WAVEFORM_SEL_COUNT, Pin, true);
                    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_SEL_COUNT, Pin, dspSequence->>GetSelectionCount()); 
        }
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_BAND_REJECT)) {
            SetEditable(DSP_GDT_PR_WAVEFORM_BAND_REJECT, Pin, true);
                    SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_BAND_REJECT, Pin, dspSequence->GetBandRejectFilter()); 
        }
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_FILTER_TYPE)) {
            DSPFilterTypeM  filter(dspWaveform->GetFilter());
            SetEditable(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pin, true);
		    SetPropertyValueIntM(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, Pin, filter);
        }
                if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES)) 
                { 
                    SetEditable(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, true); 
                    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, dspWaveform->GetUTPAverages()); 
                } 
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_POINTS)) {
            SetEditable(DSP_GDT_PR_WAVEFORM_POINTS, Pin, true);
		    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_POINTS, Pin, dspWaveform->GetPoints());
        }
    if (PropertyExists(DSP_GDT_PR_WAVEFORM_LOOP_COUNT)) {
            SetEditable(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, true);
		    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_LOOP_COUNT, Pin, dspWaveform->GetLoopCount());
        }
#endif
            
    }

//	    if (PropertyExists(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES))
//	    {
//            SetEditable(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, true);
//		    SetPropertyValueUnsignedM(DSP_GDT_PR_WAVEFORM_UTP_AVERAGES, Pin, xidspWwaveform->GetUTPAverages());
//        }

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::CheckProperties()...\n");
   	#endif
}

//-----------------------------------------------------------------------------
// Checks each GDT property and if that property is supported by the instrument and the GDT property
// has a new value, then write the value of GDT property to instrument via the generic driver API.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::ApplyProperties(const PinM& Pin)
{
    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::ApplyProperties()...\n");
   	#endif
	
    // Resolution related properties
	// NOTE: Handle this first since many other properties for Multiwave instruments depend on this value
    bool isResolutionChanged(false);
    if (PropertyExists(DSP_GDT_PR_RESOLUTION) && PropertyHasNewValue(DSP_GDT_PR_RESOLUTION, Pin)) {
        UTL_GDT_SYNTAX2(UTL::DSP.SetResolution, Pin, (DSPResolutionS)GetPropertyValueIntS(DSP_GDT_PR_RESOLUTION, Pin));
        isResolutionChanged = true;
    }

	// Handle changes to the DSP_TO_COAX1 path
    if (PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX1) && 
      (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX1, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX1, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX1, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX1, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_TO_COAX1), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX1, Pin)), ConnectMethodS(CONNECT_REPLACE));
    else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX1, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_TO_COAX1));
        }

	// Handle changes to the DSP_TO_COAX2 path
    if (PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX2) && 
      (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX2, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX2, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX2, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX2, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_TO_COAX2), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX2, Pin)), ConnectMethodS(CONNECT_REPLACE));
    else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX2, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_TO_COAX2));
        }

	// Handle changes to the DSP_TO_COAX3 path 
    if (PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_COAX3) && 
      (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX3, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX3, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_COAX3, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_COAX3, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_TO_COAX3), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_COAX3, Pin)), ConnectMethodS(CONNECT_REPLACE));
    else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_COAX3, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_TO_COAX3));
        }

	// Handle changes to the DSP_TO_DUT path
    if (PropertyExists(DSP_GDT_PR_RELAY_DSP_TO_DUT) && 
      (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_DUT, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_DUT, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_DSP_TO_DUT, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_DUT, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_DUT, Pin)), ConnectMethodS(CONNECT_REPLACE));
    else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_DSP_TO_DUT, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_TO_DUT));
        }

	// Handle changes to the DSP_LOOPBACK path
    if (PropertyExists(DSP_GDT_PR_RELAY_LOOPBACK) && 
      (PropertyHasNewValue(DSP_GDT_PR_RELAY_LOOPBACK, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_LOOPBACK, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, Pin)), ConnectMethodS(CONNECT_REPLACE));
    else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_LOOPBACK, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_LOOPBACK));
        }

    if (PropertyExists(DSP_GDT_PR_RELAY_ABUS_TO_DUT) && 
  (PropertyHasNewValue(DSP_GDT_PR_RELAY_ABUS_TO_DUT, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_DUT_TO_ABUS, Pin))) {
  if (GetPropertyValueBoolS(DSP_GDT_PR_RELAY_ABUS_TO_DUT, Pin) || PropertyHasNewValue(DSP_GDT_PR_CONNECT_MODE_DUT_TO_ABUS, Pin))
            UTL_GDT_SYNTAX4(UTL::DSP.Connect, Pin, DSPConnectPathS(DSP_ABUS_TO_DUT), DSPConnectModeS(GetPropertyValueIntS(DSP_GDT_PR_CONNECT_MODE_DUT_TO_ABUS, Pin)), ConnectMethodS(CONNECT_REPLACE));
  else if (PropertyHasNewValue(DSP_GDT_PR_RELAY_ABUS_TO_DUT, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.Disconnect, Pin, DSPConnectPathS(DSP_ABUS_TO_DUT));
        }

    // Impedance related properties
    if (PropertyExists(DSP_GDT_PR_DUT_IMPEDANCE) && PropertyHasNewValue(DSP_GDT_PR_DUT_IMPEDANCE, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.SetDUTImpedance, Pin, GetPropertyValueFloatS(DSP_GDT_PR_DUT_IMPEDANCE, Pin));
	
    // Gain related properties
    if (PropertyExists(DSP_GDT_PR_ANALOG_GAIN) && PropertyHasNewValue(DSP_GDT_PR_ANALOG_GAIN, Pin))
        UTL_GDT_SYNTAX3(UTL::DSP.SetGain, Pin, GetPropertyValueFloatS(DSP_GDT_PR_ANALOG_GAIN, Pin), DSPGainTypeS(DSP_ANALOG_GAIN));
    if (PropertyExists(DSP_GDT_PR_DIGITAL_GAIN) && PropertyHasNewValue(DSP_GDT_PR_DIGITAL_GAIN, Pin))
        UTL_GDT_SYNTAX3(UTL::DSP.SetGain, Pin, GetPropertyValueFloatS(DSP_GDT_PR_DIGITAL_GAIN, Pin), DSPGainTypeS(DSP_DIGITAL_GAIN));
	
    // DZ line related properties
    if (PropertyExists(DSP_GDT_PR_CONNECT_DZ) && PropertyHasNewValue(DSP_GDT_PR_CONNECT_DZ, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.ConnectDZ, Pin, (DSPConnectDZModeS)GetPropertyValueIntS(DSP_GDT_PR_CONNECT_DZ, Pin));
	
    // Configuration related properties
    if (PropertyExists(DSP_GDT_PR_CONFIGURATION) && PropertyHasNewValue(DSP_GDT_PR_CONFIGURATION, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.SetConfiguration, Pin, (DSPConfigS)GetPropertyValueIntS(DSP_GDT_PR_CONFIGURATION, Pin));

  // Offset related properties
  if (PropertyExists(DSP_GDT_PR_OFFSET_MODE) && PropertyHasNewValue(DSP_GDT_PR_OFFSET_MODE, Pin))
    UTL_GDT_SYNTAX2(UTL::DSP.SetOffsetMode, Pin, (DSPOffsetModeS)GetPropertyValueIntS(DSP_GDT_PR_OFFSET_MODE, Pin));
  if (PropertyExists(DSP_GDT_PR_STATIC_DC_VALUE) && PropertyHasNewValue(DSP_GDT_PR_STATIC_DC_VALUE, Pin))
    UTL_GDT_SYNTAX2(UTL::DSP.SetStaticDCOutput, Pin, GetPropertyValueFloatS(DSP_GDT_PR_STATIC_DC_VALUE, Pin));
  if (PropertyExists(DSP_GDT_PR_OFFSET) && PropertyHasNewValue(DSP_GDT_PR_OFFSET, Pin))
    UTL_GDT_SYNTAX2(UTL::DSP.SetCommonModeOffset, Pin, GetPropertyValueFloatS(DSP_GDT_PR_OFFSET, Pin));

    // Clock source related properties.
  if (PropertyExists(DSP_GDT_PR_CLOCK_SOURCE) && PropertyHasNewValue(DSP_GDT_PR_CLOCK_SOURCE, Pin)) {
		DSPClockSourceS	clockSource = (DSPClockSourceS)GetPropertyValueIntS(DSP_GDT_PR_CLOCK_SOURCE, Pin);
		
		// The call made is different depending upon the clock source
		if (clockSource == DSP_CLOCK_SYNCBUS)
      UTL_GDT_SYNTAX2(UTL::DSP.SetClockSourceSyncRef, Pin, GetPropertyValueStringS(DSP_GDT_PR_CLOCK_SOURCE_SYNCREF, Pin));
    else
        	UTL_GDT_SYNTAX2(UTL::DSP.SetClockSource, Pin, clockSource);
		}

    // Clock reference related properties.
	if (PropertyExists(DSP_GDT_PR_CLOCK_REFERENCE) && PropertyHasNewValue(DSP_GDT_PR_CLOCK_REFERENCE, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.SetClockReference, Pin, (DSPClockRefS)GetPropertyValueIntS(DSP_GDT_PR_CLOCK_REFERENCE, Pin));

  // Interpolation related properties.
  if (PropertyExists(DSP_GDT_PR_INTERPOLATION) && PropertyHasNewValue(DSP_GDT_PR_INTERPOLATION, Pin)) {
    if (PropertyExists(DSP_GDT_PR_INTERPOLATION_RATIO) && PropertyHasNewValue(DSP_GDT_PR_INTERPOLATION_RATIO, Pin))
    { 
//        UTL_GDT_SYNTAX2(UTL::DSP.SetInterpolationRatio, Pin, GetPropertyValueUnsignedS(DSP_GDT_PR_INTERPOLATION_RATIO, Pin)); 
    } 

    // Interpolation related properties. 
    //    if (PropertyExists(DSP_GDT_PR_INTERPOLATION) && PropertyHasNewValue(DSP_GDT_PR_INTERPOLATION, Pin)) 
        if (GetPropertyValueBoolS(DSP_GDT_PR_INTERPOLATION, Pin))
            UTL_GDT_SYNTAX1(UTL::DSP.EnableInterpolationMode, Pin);
    else
            UTL_GDT_SYNTAX1(UTL::DSP.DisableInterpolationMode, Pin);
        }
	
 
    // Upconversion related properties.
	if (PropertyExists(DSP_GDT_PR_UPCONVERSION) &&
        (PropertyHasNewValue(DSP_GDT_PR_UPCONVERSION, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_UPCONVERSION_CARRIER, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_UPCONVERSION_Q, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_UPCONVERSION, Pin)) {
            #ifdef TRACE_DSP_GDT 
                printf("TRACE[DSP_GDT]=> Enabling upconversion and applying changes to carrier and q inversion mode ..\n"); 
            #endif 
                         
            FloatS          carrier = GetPropertyValueFloatS(DSP_GDT_PR_UPCONVERSION_CARRIER, Pin);
            DSPQInversionS  qMode = (DSPQInversionS)GetPropertyValueIntS(DSP_GDT_PR_UPCONVERSION_Q, Pin);
            UTL_GDT_SYNTAX3(UTL::DSP.EnableUpconversionMode, Pin, carrier, qMode);
        }
        else
            #ifdef TRACE_DSP_GDT 
                printf("TRACE[DSP_GDT]=> Disabling upconversion...\n"); 
            #endif 
                         
            UTL_GDT_SYNTAX1(UTL::DSP.DisableUpconversionMode, Pin);
        }

    // Downconversion related properties.
	if (PropertyExists(DSP_GDT_PR_DOWNCONVERSION) &&
        (PropertyHasNewValue(DSP_GDT_PR_DOWNCONVERSION, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_DOWNCONVERSION_CARRIER, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_DOWNCONVERSION_IF, Pin))) {
    if (GetPropertyValueBoolS(DSP_GDT_PR_DOWNCONVERSION, Pin)) {
            FloatS          carrier = GetPropertyValueFloatS(DSP_GDT_PR_DOWNCONVERSION_CARRIER, Pin);
            FloatS          IF = GetPropertyValueFloatS(DSP_GDT_PR_DOWNCONVERSION_IF, Pin);
            UTL_GDT_SYNTAX3(UTL::DSP.EnableDownconversionMode, Pin, carrier, IF);
        }
        else
            UTL_GDT_SYNTAX1(UTL::DSP.DisableDownconversionMode, Pin);
        }

    // Low precision properties
  if (PropertyExists(DSP_GDT_PR_LOW_PRECISION) && PropertyHasNewValue(DSP_GDT_PR_LOW_PRECISION, Pin)) {
        if (GetPropertyValueBoolS(DSP_GDT_PR_LOW_PRECISION, Pin))
            UTL_GDT_SYNTAX1(UTL::DSP.EnableLowPrecisionMode, Pin);
    else
            UTL_GDT_SYNTAX1(UTL::DSP.DisableLowPrecisionMode, Pin);
        }

    // Low sampling properties
  if (PropertyExists(DSP_GDT_PR_LOW_SAMPLING) && PropertyHasNewValue(DSP_GDT_PR_LOW_SAMPLING, Pin)) {
        if (GetPropertyValueBoolS(DSP_GDT_PR_LOW_SAMPLING, Pin))
            UTL_GDT_SYNTAX1(UTL::DSP.EnableLowSamplingMode, Pin);
    else
            UTL_GDT_SYNTAX1(UTL::DSP.DisableLowSamplingMode, Pin);
        }

    // Extended Frequency Mode properties 
    if (PropertyExists(DSP_GDT_PR_EXTENDED_FREQ_MODE) && PropertyHasNewValue(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pin)) 
    { 
#if 0
        if (GetPropertyValueBoolS(DSP_GDT_PR_EXTENDED_FREQ_MODE, Pin)) 
        { 
            UTL_GDT_SYNTAX1(UTL::DSP.EnableExtendedFrequencyMode, Pin); 
        } 
        else 
        { 
            UTL_GDT_SYNTAX1(UTL::DSP.DisableLowSamplingMode, Pin); 
        } 
#endif
    } 

 
    // Trigger delay property
    if (PropertyExists(DSP_GDT_PR_TRIGGER_DELAY) && PropertyHasNewValue(DSP_GDT_PR_TRIGGER_DELAY, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.SetTriggerDelay, Pin, GetPropertyValueFloatS(DSP_GDT_PR_TRIGGER_DELAY, Pin));
	
#if 1
    // Start trigger properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_START_STATE) &&
        (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_STATE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_EVENT, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin))) {
        DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin);
        DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_EVENT, Pin);

    if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON) {
      if (source == DSP_TRIGGER_SYNCBUS)
        UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_START, GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin), event);
      else if (source == DSP_TRIGGER_DUT)
                UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_START, event);
            }
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_START);
        }
#else

    // Start trigger properties 
    if ( PropertyExists(DSP_GDT_PR_TRIGGER_START_STATE) )
    { 
        if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON) 
	{
            SetEditable(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin, true); 
	}
	else
	{
            SetEditable(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin, false); 
	}

        if ( (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_STATE, Pin)  || 
	      PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin) || 
	      PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_EVENT, Pin)  || 
	      PropertyHasNewValue(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin) ) )
        {

            DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_SOURCE, Pin); 
	    DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_EVENT, Pin); 
 
            if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_START_STATE, Pin) == (int)CONNECT_ON) 
	    { 
	        if (source == DSP_TRIGGER_SYNCBUS) 
		{ 
		    StringS syncRef(GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_START_SYNCREF, Pin)); 
		    UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_START, syncRef, event); 
		} 
		else if (source == DSP_TRIGGER_DUT) 
		{ 
		    UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_START, event); 
		} 
	    } 
	    else 
	    { 
	        UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_START); 
	    } 
	}
    } 

 #endif
    // Step trigger properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_STEP_STATE) &&
        (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_STATE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_EVENT, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STEP_SYNCREF, Pin))) {
        DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STEP_SOURCE, Pin);
        DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STEP_EVENT, Pin);

    if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STEP_STATE, Pin) == (int)CONNECT_ON) {
      if (source == DSP_TRIGGER_SYNCBUS)
        UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_STEP, GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_STEP_SYNCREF, Pin), event);
      else if (source == DSP_TRIGGER_DUT)
                UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_STEP, event);
      else if (source == DSP_TRIGGER_INTERNAL) {
				UnsignedS	triggers(GetPropertyValueUnsignedS(DSP_GDT_PR_TRIGGER_STEP_INTERNAL_TRIGGER, Pin));
				FloatS		period(GetPropertyValueFloatS(DSP_GDT_PR_TRIGGER_STEP_INTERNAL_PERIOD, Pin));
                UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_STEP, triggers, period);
            }
        }
        else
            UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_STEP);
        }

    // Stop trigger properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_STOP_STATE) &&
        (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_STATE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_EVENT, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_TRIGGER_STOP_SYNCREF, Pin))) {
        DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STOP_SOURCE, Pin);
        DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STOP_EVENT, Pin);

    if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_STOP_STATE, Pin) == (int)CONNECT_ON) {
      if (source == DSP_TRIGGER_SYNCBUS)
        UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_STOP, GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_STOP_SYNCREF, Pin), event);
      else if (source == DSP_TRIGGER_DUT)
                UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_STOP, event);
            }
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_STOP);
        }

    // Next trigger properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_NEXT_STATE) &&
        (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_STATE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_EVENT, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF, Pin))) {
        DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_NEXT_SOURCE, Pin);
        DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_NEXT_EVENT, Pin);

    if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_NEXT_STATE, Pin) == (int)CONNECT_ON) {
      if (source == DSP_TRIGGER_SYNCBUS)
        UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_NEXT_SYNCREF, Pin), event);
      else if (source == DSP_TRIGGER_DUT)
                UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_NEXT, event);
            }
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_NEXT);
        }

    // Gate trigger properties
    if (PropertyExists(DSP_GDT_PR_TRIGGER_GATE_STATE) &&
        (PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_STATE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pin) ||
         PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_EVENT, Pin) ||
       PropertyHasNewValue(DSP_GDT_PR_TRIGGER_GATE_SYNCREF, Pin))) {
        DSPTriggerSourceS   source = (DSPTriggerSourceS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_GATE_SOURCE, Pin);
        DSPTriggerEventS    event = (DSPTriggerEventS)GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_GATE_EVENT, Pin);

    if (GetPropertyValueIntS(DSP_GDT_PR_TRIGGER_GATE_STATE, Pin) == (int)CONNECT_ON) {
      if (source == DSP_TRIGGER_SYNCBUS)
        UTL_GDT_SYNTAX4(UTL::DSP.ConnectTrigger, Pin, DSP_TRIGGER_GATE, GetPropertyValueStringS(DSP_GDT_PR_TRIGGER_GATE_SYNCREF, Pin), event);
      else if (source == DSP_TRIGGER_DUT)
                UTL_GDT_SYNTAX3(UTL::DSP.ConnectDUTTrigger, Pin, DSP_TRIGGER_GATE, event);
            }
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisconnectTrigger, Pin, DSP_TRIGGER_GATE);
        }

    // Function property
	if (PropertyExists(DSP_GDT_PR_FUNCTION) && PropertyHasNewValue(DSP_GDT_PR_FUNCTION, Pin))
        UTL_GDT_SYNTAX2(UTL::DSP.SetFunction, Pin, DSPFunctionS(GetPropertyValueIntS(DSP_GDT_PR_FUNCTION, Pin)));

  // Sequencer flags property
  if (PropertyExists(DSP_GDT_PR_SEQUENCER_FLAGS) && PropertyHasNewValue(DSP_GDT_PR_SEQUENCER_FLAGS, Pin)) {
        unsigned flagsValue = GetPropertyValueUnsignedS(DSP_GDT_PR_SEQUENCER_FLAGS, Pin);

        // Set each individual sequencer flag from the "flags" value that contains all flags
    for (unsigned int i=0; i<8; i++) {
            BoolM1D values(1, ((2 << 0) & flagsValue) > 0);
            UTL_GDT_SYNTAX3(UTL::DSP.SetSequencerFlag, Pin, DSPSequencerFlagS(i), values);
        }
    }

    // Marker properties
  if (PropertyExists(DSP_GDT_PR_MARKER1) && PropertyHasNewValue(DSP_GDT_PR_MARKER1, Pin)) {
        if (GetPropertyValueBoolS(DSP_GDT_PR_MARKER1, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.EnableMarker, Pin, DSP_MARKER_1);
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisableMarker, Pin, DSP_MARKER_1);
        }
  if (PropertyExists(DSP_GDT_PR_MARKER2) && PropertyHasNewValue(DSP_GDT_PR_MARKER2, Pin)) {
        if (GetPropertyValueBoolS(DSP_GDT_PR_MARKER2, Pin))
            UTL_GDT_SYNTAX2(UTL::DSP.EnableMarker, Pin, DSP_MARKER_2);
    else
            UTL_GDT_SYNTAX2(UTL::DSP.DisableMarker, Pin, DSP_MARKER_2);
        }

    // When a waveform is selected, do a Select and Prepare on the waveform
  if (PropertyExists(DSP_GDT_PR_WAVEFORM_NAME) && (PropertyHasNewValue(DSP_GDT_PR_WAVEFORM_NAME, Pin) || isResolutionChanged)) {
    StringS waveformName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pin);
    UTL_WAVEFORM_MANAGER *dspWM = UTL_WAVEFORM_MANAGER::GetDSPInstance();
		
		// Don't prepare if it's the "blank" waveform which means user selected "No Selected Waveform"
    if (waveformName != NO_SELECTED_WAVEFORM) {
      UTL_WAVEFORM *waveform = dspWM->FindWaveform(waveformName);
      UTL_SEQUENCE *sequence = dspWM->FindSequence(waveformName);

      if (waveform) {
        		// Select waveform
   				#ifdef TRACE_DSP_GDT
        			printf("TRACE[DSP_GDT]=> Selecting waveform %s for pin %s...\n", (const char*)waveformName, (const char*)Pin.GetName());
					printf("TRACE[DSP_GDT]=> Waveform was defined for pins { ");
        for (PinMLIter pinIter = waveform->GetPins().Begin(); !pinIter.End(); pinIter++) {
						const PinM	pin = (*pinIter);
						printf("%s ", (const char*)pin.GetName());
					}
					printf("}\n");
   				#endif

        		UTL::DSP.Select(waveformName, Pin);
		
		// clear out the wavelet list once the waveform is selcted
		StringS1D waveletNames(1);
		waveletNames[0] = NO_SELECTED_WAVELET;
                LoadEnums(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, waveletNames);
		SetPropertyValueStringM(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, NO_SELECTED_WAVELET);
		SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, false);

                // Prepare waveform 
                #ifdef TRACE_DSP_GDT 
                    printf("TRACE[DSP_GDT]=> Preparing waveform %s...\n", (const char*)waveformName); 
                #endif 

                UTL::DSP.Prepare(); 
            } 
	    else if (sequence)
	    {
                // Select sequence
                #ifdef TRACE_DSP_GDT 
                    printf("TRACE[DSP_GDT]=> Selecting sequence %s for pin %s...\n", (const char*)waveformName, (const char*)Pin.GetName()); 
                    printf("TRACE[DSP_GDT]=> Waveform was defined for pins { "); 
                    for (PinMLIter pinIter = sequence->GetPins().Begin(); !pinIter.End(); pinIter++) 
                    { 
                        const PinM      pin = (*pinIter); 
                        printf("%s ", (const char*)pin.GetName()); 
                    } 
                    printf("}\n"); 
                #endif 

                UTL::DSP.Select(waveformName, Pin); 

                // populate pull down for wavelet
		StringS1D  waveletNames(1+sequence->GetWaveletCount());
                int        idx;
                for (idx = 0; idx < sequence->GetWaveletCount(); idx++)
		{
		    UTL_DSP_WAVELET*         waveletPtr = dynamic_cast<UTL_DSP_WAVELET*> (sequence->GetWavelet(idx));
		    DSPSequenceSetupStruct   waveletSetup = waveletPtr->GetSettings();

      		    waveletNames[idx] = waveletSetup.WaveformName;
		}

                waveletNames[idx] = NO_SELECTED_WAVELET;
                LoadEnums(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, waveletNames);
		SetPropertyValueStringM1D(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, waveletNames);

                // wavelet selection menu is activated
		if ( sequence->GetWaveletCount() )
		{
		    SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, true);
		}
                 
                // Prepare waveform 
                #ifdef TRACE_DSP_GDT 
                    printf("TRACE[DSP_GDT]=> Preparing waveform %s...\n", (const char*)waveformName); 
                #endif 

        		UTL::DSP.Prepare();
			}
      else {
				char	message[512];
				sprintf(message, "Could not find waveform %s", (const char*)waveformName);
				UTL_ReportError(UTL_ERR_INTERNAL, message, Pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
			}
    }
    else {
		
  	    // clear out the wavelet list once the waveform is selcted
	    StringS1D waveletNames(1);
	    waveletNames[0] = NO_SELECTED_WAVELET;
	    LoadEnums(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, waveletNames);
	    SetPropertyValueStringM(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, NO_SELECTED_WAVELET);
	    SetEditable(DSP_GDT_PR_SEQUENCE_WAVELET_NAME, Pin, false);

			// If user requested no waveform selected, then unselect all waveforms
			dspWM->UnselectAll();
      }
    }

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::ApplyProperties()...\n");
   	#endif
}

//-----------------------------------------------------------------------------
// The purpose of this method is to perform an operation on the given Pins. Its naturally called
// for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//-----------------------------------------------------------------------------
void DSP_GDT_Instrument::DoOperation(const PinML& Pins, int Operation)
{
    #ifdef TRACE_DSP_GDT
	    printf("TRACE[DSP_GDT]=> Entering DSP_GDT_Instrument::DoOperation() with %u pins { ", Pins.GetNumPins());
		for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); pinIter++)
    printf("%s ", (const char*)((*pinIter).GetName()));
  printf("}\n");
#endif

  switch (Operation) {
    case DSP_GDT_OP_INITIALIZE:
        UTL::DSP.Initialize(Pins);
        break;

        case DSP_GDT_OP_PREPARE: 
            {
                StringS patternName = GetPropertyValueStringS(DSP_GDT_PR_WAVEFORM_NAME, Pins[0]); 

                #ifdef TRACE_DSP_GDT                                     
                printf("TRACE[DSP_GDT]=> Selecting ");patternName.Print();
                #endif 

                UTL::DSP.Select(patternName, Pins);
                UTL::DSP.Prepare(); 
            }
            break; 
    case DSP_GDT_OP_START:
        UTL::DSP.Start(Pins);
        break;
    case DSP_GDT_OP_STOP:
        UTL::DSP.Stop(Pins);
        break;
    case DSP_GDT_OP_GEN_INTERNAL_TRIGGERS:
        UTL::DSP.GenerateInternalTriggers(Pins);
        break;
  case DSP_GDT_OP_APPLY_STATIC_DC_OUTPUT: {
			int	numPins = Pins.GetNumPins();
			FloatM1D staticDC(numPins, 0.0);
			staticDC.SetUnits("V");

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      for (int pinIndex = 0; pinIndex < numPins; pinIndex++ ) {
					FloatS	value = GetPropertyValueFloatS(DSP_GDT_PR_STATIC_DC_VALUE, Pins[pinIndex]);
					staticDC[*siter][pinIndex] = value;

                        #ifdef TRACE_DSP_GDT 
                        printf("TRACE[DSP_GDT]=> Read back from the panel static value = ");value.Print();
                        printf("TRACE[DSP_GDT]=> Static DC Value %d %d = %lf\n", *siter, pinIndex, staticDC[*siter][pinIndex]);
                        #endif 
                    } 
                } 
                UTL::DSP.SetStaticDCOutput(Pins, staticDC ); 
		}
        break;
    case DSP_GDT_OP_APPLY_SEQUENCER_FLAGS:
        // TODO some time in the future?
        break;
    }

    #ifdef TRACE_DSP_GDT
        printf("TRACE[DSP_GDT]=> Leaving DSP_GDT_Instrument::DoOperation()...\n");
    #endif
}

