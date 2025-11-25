/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	VI GDT Instrument Class
//
//
/////////////////////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"

#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

// The syntax generation macros were moved to UnisonGDTSupport.h 

extern	UTL_WAVEFORM_MANAGER* viWaveformManager;

static	UTL_PROPERTY_MANAGER* viPropertyManager = NULL;

//-------------------------------------------------------------------------------------------------
// UTL_VI_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Creates the GDT properties. The enumerated lists are supposed to be loaded by the GDT infrastructure
// from the physical drivers that will be responsible for the XML files when such a file is selected.
// Registration of GDT properties requires an ID, name, type, units, editable flag and optional tool
// tip and property check flags.
//
//	Note that registering a GDT property here determines if it appears in the spreadsheet but the order is set by the GDT property enum
//
int UTL_VI_GDT_Instrument::Initialize ()
{

#if 0
	printf( "\n *****     Calling  UTL_VI_GDT_Instrument::Initialize ()\n" );
#endif


	//
	//	NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to not.
	//
	//	UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
	//
	// Create and register properties by specifying an ID, name, type,
	// units, editable flag and optional tool tip and property check flags.
	//
	//VI_SERDES ------------------
	RegisterProperty (VI_SERDES_GDT_PR_PPMU_CONNECT,			new UTL_GDT_PROPERTY ("hsio Connect Path",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Voltage or Current PN",		false	) );
	RegisterProperty (VI_SERDES_GDT_PR_CONNECT_RELAY_P,			new UTL_GDT_PROPERTY ("hsio DUT Force Relay P",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Voltage value to force P",		false	) );
	RegisterProperty (VI_SERDES_GDT_PR_CONNECT_RELAY_N,			new UTL_GDT_PROPERTY ("hsio DUT Force Relay N",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Voltage value to force N",		false	) );
	RegisterProperty (VI_SERDES_GDT_PR_FORCE_TYPE,				new UTL_GDT_PROPERTY ("hsio Force Type",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Voltage or Current PN",		true	) );
	RegisterProperty (VI_SERDES_GDT_PR_P_OR_N,					new UTL_GDT_PROPERTY ("hsio PinType",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true, 	"P or N",						true	) );
  RegisterProperty (VI_SERDES_GDT_PR_VCOM,          new UTL_GDT_PROPERTY ("hsio Vcom",            GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Vcom",             true  ) );
  RegisterProperty (VI_SERDES_GDT_PR_VREF,          new UTL_GDT_PROPERTY ("hsio Vref",            GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Vref",             true  ) );
	RegisterProperty (VI_SERDES_GDT_PR_DCL_STATE,				new UTL_GDT_PROPERTY ("hsio DCL state",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"DCL State",					false	) );
	RegisterProperty (VI_SERDES_GDT_PR_PPMU_STATE,				new UTL_GDT_PROPERTY ("hsio PPMU state",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"PPMU State",					false	) );
	RegisterProperty (VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,		new UTL_GDT_PROPERTY ("hsio PPMU Opposite state",	GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"PPMU State",					false	) );
	RegisterProperty (VI_SERDES_GDT_PR_VCOM_STATE,				new UTL_GDT_PROPERTY ("hsio Vcom state",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"VCOM State",					false	) );
	RegisterProperty (VI_SERDES_GDT_PR_COUP_RELAY_P,			new UTL_GDT_PROPERTY ("hsio AcDcCoupRelP",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"AC/DC Coupling P",				false	) );
	RegisterProperty (VI_SERDES_GDT_PR_COUP_RELAY_N,			new UTL_GDT_PROPERTY ("hsio AcDcCoupRelN",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"AC/DC Coupling N",				false	) );
	//insert_graphictag(0, 										new EVD_GDTGraphicTag("PPMU_N", true, 0));
//----------------------------

	RegisterProperty (VI_GDT_PR_FORCE_TYPE,						new UTL_GDT_PROPERTY ("Force Type",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Voltage or Current"  ) );
  RegisterProperty (VI_GDT_PR_VFORCE,             new UTL_GDT_PROPERTY ("Vforce",         GDT_PROPERTY_TYPE_DOUBLE,  "V",  true,   "Voltage value to force" ) );
  RegisterProperty (VI_GDT_PR_VFORCE_RANGE,         new UTL_GDT_PROPERTY ("Vforce Range",     GDT_PROPERTY_TYPE_DOUBLE,  "V",  true,   "Voltage force range to use" ) );
	RegisterProperty (VI_GDT_PR_VFORCE_RELAY,					new UTL_GDT_PROPERTY ("Vforce Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Voltage Force Relay" ) );
  RegisterProperty (VI_GDT_PR_IFORCE,             new UTL_GDT_PROPERTY ("Iforce",         GDT_PROPERTY_TYPE_DOUBLE,  "A",  true,   "Current value to force" ) );
  RegisterProperty (VI_GDT_PR_IFORCE_RANGE,         new UTL_GDT_PROPERTY ("Iforce Range",     GDT_PROPERTY_TYPE_DOUBLE,  "A",  true,   "Current force range to use" ) );
	RegisterProperty (VI_GDT_PR_IFORCE_RELAY,					new UTL_GDT_PROPERTY ("Iforce Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Current Force Relay" ) );

  RegisterProperty (VI_GDT_PR_VCLAMP_MAX,           new UTL_GDT_PROPERTY ("Maximum V Clamp",    GDT_PROPERTY_TYPE_DOUBLE,  "V",  true,   "Maximum voltage for V clamp" ) );
  RegisterProperty (VI_GDT_PR_VCLAMP_MIN,           new UTL_GDT_PROPERTY ("Minimum V Clamp",    GDT_PROPERTY_TYPE_DOUBLE,  "V",  true,   "Minimum voltage for V clamp" ) );
  RegisterProperty (VI_GDT_PR_ICLAMP_MAX,           new UTL_GDT_PROPERTY ("Maximum I Clamp",    GDT_PROPERTY_TYPE_DOUBLE,  "A",  true,   "Maximum current for I clamp" ) );
  RegisterProperty (VI_GDT_PR_ICLAMP_MIN,           new UTL_GDT_PROPERTY ("Minimum I Clamp",    GDT_PROPERTY_TYPE_DOUBLE,  "A",  true,   "Minimum current for I clamp" ) );
	RegisterProperty (VI_GDT_PR_VCLAMP_MAX_RELAY,				new UTL_GDT_PROPERTY ("Max V Clamp Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Max V Clamp Relay" ) );
	RegisterProperty (VI_GDT_PR_VCLAMP_MIN_RELAY,				new UTL_GDT_PROPERTY ("Min V Clamp Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Min V Clamp Relay" ) );
	RegisterProperty (VI_GDT_PR_ICLAMP_MAX_RELAY,				new UTL_GDT_PROPERTY ("Max I Clamp Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Max I Clamp Relay" ) );
	RegisterProperty (VI_GDT_PR_ICLAMP_MIN_RELAY,				new UTL_GDT_PROPERTY ("Min I Clamp Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false, 	"Min I Clamp Relay" ) );

	RegisterProperty (VI_GDT_PR_MEASURE_VALUE,					new UTL_GDT_PROPERTY ("Measurement",			GDT_PROPERTY_TYPE_DOUBLE,	NULL,	false,	"Measurement made" ) );
	RegisterProperty (VI_GDT_PR_LAST_MEASURE_TYPE,				new UTL_GDT_PROPERTY ("Last Measure Type",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Type of last measurement" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_TYPE,					new UTL_GDT_PROPERTY ("Measure Type",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Type of next measurement" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_MODE,					new UTL_GDT_PROPERTY ("Measure Mode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Average or Samples" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_METHOD,					new UTL_GDT_PROPERTY ("Measure Method",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Parallel or Serial" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_VRANGE,					new UTL_GDT_PROPERTY ("Measure Vrange",			GDT_PROPERTY_TYPE_DOUBLE,	"V",	true,	"Voltage range to use for measurement" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_VRELAY,					new UTL_GDT_PROPERTY ("Measure V Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure V Relay" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_HI_VRELAY,				new UTL_GDT_PROPERTY ("Measure HI Sense Relay",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure High Sense Relay" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_LO_VRELAY,				new UTL_GDT_PROPERTY ("Measure LO Sense Relay",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure Low Sense Relay" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_IRANGE,					new UTL_GDT_PROPERTY ("Measure Irange",			GDT_PROPERTY_TYPE_DOUBLE,	"A",	true,	"Current range to use for measurement" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_IRELAY,					new UTL_GDT_PROPERTY ("Measure I Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure I Relay" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_SAMPLES,				new UTL_GDT_PROPERTY ("Measure Samples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of samples in measurement" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_AVERAGE_COUNT,			new UTL_GDT_PROPERTY ("Measure Average Count",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Measure Samples Average Count") );
	RegisterProperty (VI_GDT_PR_MEASURE_DELAY,					new UTL_GDT_PROPERTY ("Measure Delay",			GDT_PROPERTY_TYPE_DOUBLE,	"s",	true,	"Time to delay between samples" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_FILTER_TYPE,			new UTL_GDT_PROPERTY ("Filter Type",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Bypass or Low Pass" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_FILTER_FREQ,			new UTL_GDT_PROPERTY ("Filter Freq",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Filter cutoff frequency" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_SIMULATED_VALUE,		new UTL_GDT_PROPERTY ("Simulated Value",		GDT_PROPERTY_TYPE_DOUBLE,	NULL,	true,	"Value to use for simulated reading" ) );
	RegisterProperty (VI_GDT_PR_MEASURE_COUNT,					new UTL_GDT_PROPERTY ("Measure Count",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Measurement samples" ) );

	RegisterProperty (VI_GDT_PR_CONNECT_PATH,					new UTL_GDT_PROPERTY ("Connect Path",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"DUT, ABUS or LOOPBACK" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_MODE_HS,				new UTL_GDT_PROPERTY ("Connect Mode HS",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Local, Remote, Remote HiZ, VM or Through for High Sense" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_MODE_LS,				new UTL_GDT_PROPERTY ("Connect Mode LS",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Local or Remote for Low Sense or DZ" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_MODE_MS,				new UTL_GDT_PROPERTY ("Connect Mode MS",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Measure Sense connection mode" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_STATE_MS,				new UTL_GDT_PROPERTY ("Connect MS",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Measure Sense connection state" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY,		new UTL_GDT_PROPERTY ("DUT Input Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"DUT Input" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,		new UTL_GDT_PROPERTY ("ALT Input Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"ALT Input" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,		new UTL_GDT_PROPERTY ("ABUS Relay",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"ABUS Force" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,		new UTL_GDT_PROPERTY ("DUT Force Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"DUT Force" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,			new UTL_GDT_PROPERTY ("Internal Loopback Relay",GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Loopback" ) );

	RegisterProperty (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,		new UTL_GDT_PROPERTY ("Remote HiZ Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Remote HIZ" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,		new UTL_GDT_PROPERTY ("Local Sense Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Local Sense" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_VM_SENSE_RELAY,			new UTL_GDT_PROPERTY ("VM Sense Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"VM Sense" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY,	new UTL_GDT_PROPERTY ("DUT High Sense Relay",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"DUT High Sense" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		new UTL_GDT_PROPERTY ("ABUS Sense Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"ABUS Sense" ) );

	RegisterProperty (VI_GDT_PR_CONNECT_DZ_RELAY,				new UTL_GDT_PROPERTY ("DZ Relay",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"DZ" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_GROUND_RELAY,			new UTL_GDT_PROPERTY ("Ground Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Ground" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	new UTL_GDT_PROPERTY ("Output FET Switch",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Output On/Off FET Switch" ) );
	RegisterProperty (VI_GDT_PR_CONNECT_VM_SWITCH,				new UTL_GDT_PROPERTY ("VM Switch",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"VM/Local Switch" ) );
	RegisterProperty (VI_GDT_PR_GUARD_DISCONNECT_MODE,			new UTL_GDT_PROPERTY ("Guard Disconnect Mode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Grounded or Floating" ) );
	RegisterProperty (VI_GDT_PR_GUARD_FORCE_RELAY,				new UTL_GDT_PROPERTY ("Guard Force Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Guard Open or Driven" ) );
	RegisterProperty (VI_GDT_PR_GUARD_GROUND_RELAY,				new UTL_GDT_PROPERTY ("Guard Ground Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Guard Grounded" ) );

	RegisterProperty (VI_GDT_PR_GATE_STATE,						new UTL_GDT_PROPERTY ("Gate State",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"On, Off LoZ, or Off HiZ" ) );
	RegisterProperty (VI_GDT_PR_GATE_MODE,						new UTL_GDT_PROPERTY ("Gate Mode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"No Auto Off, Auto Off or Triggered" ) );
	RegisterProperty (VI_GDT_PR_GATE_TIME,						new UTL_GDT_PROPERTY ("Gate Time",				GDT_PROPERTY_TYPE_DOUBLE,	"s",	true,	"Time gate stays on" ) );

	RegisterProperty (VI_GDT_PR_COMP_BW_FREQ,					new UTL_GDT_PROPERTY ("Bandwidth Frequency",	GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Bandwidth frequency" ) );
	RegisterProperty (VI_GDT_PR_COMP_BW_TYPE,					new UTL_GDT_PROPERTY ("Bandwidth Type",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Min Rise Time, Min Settling Time or Min Overshoot" ) );
	RegisterProperty (VI_GDT_PR_COMP_BW_CLOAD,					new UTL_GDT_PROPERTY ("Load Capacitance",		GDT_PROPERTY_TYPE_DOUBLE,	"F",	true,	"Load capacitance" ) );
	RegisterProperty (VI_GDT_PR_COMP_AMMETER,					new UTL_GDT_PROPERTY ("Ammeter Compensation",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"On or off" ) );

	RegisterProperty (VI_GDT_PR_RIPPLE_PATH,					new UTL_GDT_PROPERTY ("Ripple Connect Path",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"DUT, DUT Diff, ABUS or ABUS Diff" ) );
	RegisterProperty (VI_GDT_PR_RIPPLE_MODE,					new UTL_GDT_PROPERTY ("Ripple Mode",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Noninverted or Inverted" ) );
  RegisterProperty (VI_GDT_PR_RIPPLE_GAIN,          new UTL_GDT_PROPERTY ("Ripple Input Gain",    GDT_PROPERTY_TYPE_DOUBLE,  NULL, true, "Ripple Input Gain" ) );
	RegisterProperty (VI_GDT_PR_RIPPLE_RELAY,					new UTL_GDT_PROPERTY ("Ripple Input Relay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Ripple Input Relay" ) );

  RegisterProperty (VI_GDT_PR_RAILS_UPPER,          new UTL_GDT_PROPERTY ("Rails Upper Rail",   GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Upper rail voltage" ) );
  RegisterProperty (VI_GDT_PR_RAILS_LOWER,          new UTL_GDT_PROPERTY ("Rails Lower Rail",   GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Lower rail voltage" ) );
	RegisterProperty (VI_GDT_PR_RAILS_MODE,						new UTL_GDT_PROPERTY ("Rails Mode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"DUT, DUT Diff, ABUS or ABUS Diff" ) );
	RegisterProperty (VI_GDT_PR_RAILS_AUTO_ENABLED,				new UTL_GDT_PROPERTY ("Enable Auto Rails",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Auto rails enabled or disabled" ) );

	RegisterProperty (VI_GDT_PR_SRC_TRIG_START_STATE,			new UTL_GDT_PROPERTY ("Start Source Trig State",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect State for Source Start Trigger" ) );
	RegisterProperty (VI_GDT_PR_SRC_TRIG_START_SYNCREF,			new UTL_GDT_PROPERTY ("Start Source Trig SyncRef",	GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"SyncRef for Source Start Trigger" ) );
	RegisterProperty (VI_GDT_PR_SRC_TRIG_STEP_STATE,			new UTL_GDT_PROPERTY ("Step Source Trig State",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect State for Source Step Trigger" ) );
	RegisterProperty (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF,			new UTL_GDT_PROPERTY ("Step Source Trig SyncRef",	GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"SyncRef for Source Step Trigger" ) );
	RegisterProperty (VI_GDT_PR_SRC_TRIG_GATE_STATE,			new UTL_GDT_PROPERTY ("Gate Source Trig State",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect State for Source Gate Trigger" ) );
	RegisterProperty (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF,			new UTL_GDT_PROPERTY ("Gate Source Trig SyncRef",	GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"SyncRef for Source Gate Trigger" ) );
	RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_STATE,			new UTL_GDT_PROPERTY ("Start Measure Trig State",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect State for Measure Start Trigger" ) );
	RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_SYNCREF,			new UTL_GDT_PROPERTY ("Start Measure Trig SyncRef",	GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"SyncRef for Measure Start Trigger" ) );
	RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_STATE,			new UTL_GDT_PROPERTY ("Step Measure Trig State",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect State for Measure Step Trigger" ) );
	RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF,			new UTL_GDT_PROPERTY ("Step Measure Trig SyncRef",	GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"SyncRef for Measure Step Trigger" ) );
	RegisterProperty (VI_GDT_PR_MEAS_TRIG_DELAY,					new UTL_GDT_PROPERTY ("Measure Trig Delay",			GDT_PROPERTY_TYPE_FLOAT,	"s",	true,	"Measure Trigger delay" ) );

	RegisterProperty(VI_GDT_PR_WAVEFORM_NAME,				new UTL_GDT_PROPERTY("Waveform Name",			GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Lists all valid waveforms defined for instrument", PROP_CHECK_OFF));
	RegisterProperty (VI_GDT_PR_WAVEFORM_SAMPLES,				new UTL_GDT_PROPERTY ("WFrm Total Samples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Total Number of samples in waveform" ) );
	RegisterProperty (VI_GDT_PR_WAVEFORM_STATUS,				new UTL_GDT_PROPERTY ("WFrm Status",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Status of the waveform" ) );

	RegisterProperty (VI_GDT_PR_CONNECT_MS,						new UTL_GDT_PROPERTY ("Measure Sense",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Measure Sense connect state" ) );
	RegisterProperty (VI_GDT_PR_SWITCH_MODE,					new UTL_GDT_PROPERTY ("Switch Mode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Auto or Hot" ) );
	RegisterProperty (VI_GDT_PR_LED_TIMEOUT, 					new UTL_GDT_PROPERTY ("LedTimeout", 			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Timeout occurred during the last Start Measurement" ) );

	RegisterProperty (VI_GDT_PR_ALARM_MAX_CLAMP,				new UTL_GDT_PROPERTY ("Max Clamp Alarm",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Max Clamp Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_MIN_CLAMP,				new UTL_GDT_PROPERTY ("Min Clamp Alarm",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Min Clamp Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_CLAMP,					new UTL_GDT_PROPERTY ("Clamp Alarm",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Clamp Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_DUTY_CYCLE,				new UTL_GDT_PROPERTY ("Duty Cycle Alarm",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Duty Cycle Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_GATE,						new UTL_GDT_PROPERTY ("Gate Alarm",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Gate Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_UNDER_CURRENT,			new UTL_GDT_PROPERTY ("Under Current Alarm",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Under Current Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_OVER_TEMP,				new UTL_GDT_PROPERTY ("Over Temp Alarm",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Over Temperature Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_MEASURE_OVERFLOW,			new UTL_GDT_PROPERTY ("Measure Overflow Alarm",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure Overflow Alarm State" ) );
	RegisterProperty (VI_GDT_PR_ALARM_MEASURE_UNDERFLOW,			new UTL_GDT_PROPERTY ("Measure Underflow Alarm",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Measure Underflow Alarm State" ) );
  RegisterProperty (VI_GDT_PR_ALARM_TRANSIENT_HILIMIT,    new UTL_GDT_PROPERTY ("Transient Hi Alarm",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL, false,  "Transient High Limit Detection Alarm" ) );
  RegisterProperty (VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT,    new UTL_GDT_PROPERTY ("Transient Lo Alarm",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL, false,  "Transient Low Limit Detection Alarm" ) );

  // Transient Detect Section
  RegisterProperty (VI_GDT_PR_TRANSIENT_ENABLED,        new UTL_GDT_PROPERTY ("Enable Transient Detect",GDT_PROPERTY_TYPE_BOOLEAN,  NULL, true, "Transient Detection enabled or disabled" ) );
  RegisterProperty (VI_GDT_PR_TRANSIENT_TYPE,         new UTL_GDT_PROPERTY ("Transient Detect Type",  GDT_PROPERTY_TYPE_ENUM,   NULL, true, "Voltage or Current" ) );
  RegisterProperty (VI_GDT_PR_TRANSIENT_MODE,         new UTL_GDT_PROPERTY ("Transient Detect Mode",  GDT_PROPERTY_TYPE_ENUM,   NULL, true, "High / Low / Both" ) );
  RegisterProperty (VI_GDT_PR_TRANSIENT_HILIMIT,        new UTL_GDT_PROPERTY ("High Limit",       GDT_PROPERTY_TYPE_DOUBLE,  NULL, true, "Transient Detection Upper Limit" ) );
  RegisterProperty (VI_GDT_PR_TRANSIENT_LOLIMIT,        new UTL_GDT_PROPERTY ("Low Limit",        GDT_PROPERTY_TYPE_DOUBLE,  NULL, true, "Transient Detection Lower Limit" ) );

#if 0
	//
	//	Following could be used some day but not yet
	//
	RegisterProperty (VI_GDT_PR_CONFIG_MODE,					new UTL_GDT_PROPERTY ("Config Mode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Pulsed, Contiunous or Independent"  ) );
  RegisterProperty (VI_GDT_PR_CONFIG_MAXV,          new UTL_GDT_PROPERTY ("MaxV",         GDT_PROPERTY_TYPE_DOUBLE,  "V",  true,   "Maximum voltage supported by pin" ) );
  RegisterProperty (VI_GDT_PR_CONFIG_MAXI,          new UTL_GDT_PROPERTY ("MaxI",         GDT_PROPERTY_TYPE_DOUBLE,  "A",  true,   "Maximum current supported by pin use" ) );

  RegisterProperty (VI_GDT_PR_COMP_BW_T1,           new UTL_GDT_PROPERTY ("Bulk Cap Time Constant", GDT_PROPERTY_TYPE_DOUBLE,  "s",  true,   "Bulk capacitance time constant" ) );
  RegisterProperty (VI_GDT_PR_COMP_BW_T2,           new UTL_GDT_PROPERTY ("Integrator Time Constant",GDT_PROPERTY_TYPE_DOUBLE, "s",  true,   "Integrator time constant" ) );
  RegisterProperty (VI_GDT_PR_COMP_BW_GAIN,         new UTL_GDT_PROPERTY ("Loop Gain",        GDT_PROPERTY_TYPE_DOUBLE,  NULL,   true,   "Loop gain" ) );

	RegisterProperty (VI_GDT_PR_WAVEFORM_TYPE,					new UTL_GDT_PROPERTY ("Waveform Type",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Sine, Ramp, Triangle or Arbitrary" ) );
	RegisterProperty (VI_GDT_PR_WAVEFORM_FORCE_TYPE,			new UTL_GDT_PROPERTY ("WFrm Force Type",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Voltage or Current" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_FORCE_VRANGE,      new UTL_GDT_PROPERTY ("WFrm Force Vrange",    GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Voltage force range to use" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_FORCE_IRANGE,      new UTL_GDT_PROPERTY ("WFrm Force Irange",    GDT_PROPERTY_TYPE_DOUBLE,  "A",  true, "Current force range to use" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_SAMPLE_RATE,     new UTL_GDT_PROPERTY ("WFrm Sample Rate",   GDT_PROPERTY_TYPE_DOUBLE,  "Hz", true, "Sample rate for waveform" ) );
	RegisterProperty (VI_GDT_PR_WAVEFORM_LOOP_COUNT,			new UTL_GDT_PROPERTY ("WFrm Loop Count",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of loops of waveform (0 = forever)" ) );
	RegisterProperty (VI_GDT_PR_WAVEFORM_START_OFFSET,			new UTL_GDT_PROPERTY ("WFrm Starting Offset",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform offset sample to start at" ) );
	RegisterProperty (VI_GDT_PR_WAVEFORM_NUM_SAMPLES,			new UTL_GDT_PROPERTY ("WFrm Output Samples",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of samples of waveform to output" ) );

  RegisterProperty (VI_GDT_PR_WAVEFORM_SINE_FREQ,       new UTL_GDT_PROPERTY ("Sine Frequency",     GDT_PROPERTY_TYPE_DOUBLE,  "Hz", true, "Frequency for sinewave" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_SINE_PHASE,      new UTL_GDT_PROPERTY ("Sine Phase",       GDT_PROPERTY_TYPE_DOUBLE,  NULL, true, "Phase for sinewave" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_SINE_AMP,        new UTL_GDT_PROPERTY ("Sine Amplitude",     GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Amplitude for sinewave" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_SINE_OFFSET,     new UTL_GDT_PROPERTY ("Sine Offset",      GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Offset for sinewave" ) );

  RegisterProperty (VI_GDT_PR_WAVEFORM_RAMP_START_LEVEL,    new UTL_GDT_PROPERTY ("Ramp Start Level",   GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Level to start at for ramp" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_RAMP_STOP_LEVEL,   new UTL_GDT_PROPERTY ("Ramp Stop Level",    GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Level to stop at for ramp" ) );

  RegisterProperty (VI_GDT_PR_WAVEFORM_TRIANGLE_START_LEVEL,  new UTL_GDT_PROPERTY ("Triangle Start Level", GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Level to start at for triangle" ) );
  RegisterProperty (VI_GDT_PR_WAVEFORM_TRIANGLE_PEAK_LEVEL, new UTL_GDT_PROPERTY ("Triangle Peak Level",  GDT_PROPERTY_TYPE_DOUBLE,  "V",  true, "Peak level for triangle" ) );
#endif

  RegisterProperty (VI_GDT_PR_TIMEOUT,            new UTL_GDT_PROPERTY ("Timeout",        GDT_PROPERTY_TYPE_DOUBLE,  "s",  true, "Timeout (0 to disable timeout)" ) );
  RegisterProperty (VI_GDT_PR_DUTY_CYCLE_CREDIT,        new UTL_GDT_PROPERTY ("Duty Cycle Credit",    GDT_PROPERTY_TYPE_DOUBLE,  "",   false,  "Amount of duty cycle credit available" ) );
  RegisterProperty (VI_GDT_PR_CHARGE_WAIT_THRESHOLD,      new UTL_GDT_PROPERTY ("Charge Wait Threshold",  GDT_PROPERTY_TYPE_DOUBLE,  "",   true, "Threshold to test against when waiting for charge" ) );

	RegisterProperty (VI_GDT_PR_SOURCE,							new UTL_GDT_PROPERTY ("Source",					GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"VIS, PAS, LOAD_CONTINUITY or  LOAD_LEAKAGE") );
	RegisterProperty (VI_GDT_PR_ACCURACY,						new UTL_GDT_PROPERTY ("Accuracy",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"High or Low" ) );
	RegisterProperty (VI_GDT_PR_OUTPUT_RESISTANCE_VALUE,			 new UTL_GDT_PROPERTY ("Output Resistance",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Output Load Resistance"));
	RegisterProperty (VI_GDT_PR_DCL_RELAY,                     new UTL_GDT_PROPERTY ("DCL Relay",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,   READ_ONLY,   "DCL relay" ) );
	RegisterProperty (VI_GDT_PR_COMBO_DCL_RELAY,               new UTL_GDT_PROPERTY ("Combo DCL Relay",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,   READ_ONLY,   "DCL relay (Shared by DCL and PPMU)" ) );
	RegisterProperty (VI_GDT_PR_COMBO_PPMU_RELAY,              new UTL_GDT_PROPERTY ("Combo PPMU Relay",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,   READ_ONLY,   "PPMU / DCL Force relay") );
	RegisterProperty (VI_GDT_PR_DUT_RELAY,                     new UTL_GDT_PROPERTY ("DUT Relay",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,   READ_ONLY, "DUT relay (Shared relay to DUT)") );
	RegisterProperty (VI_GDT_PR_DCL_STATE,                     new UTL_GDT_PROPERTY ("DCL State",              GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "Active:  can change the state of the DUT\nPassive: cannot change the state of the DUT" ) );
	RegisterProperty (VI_GDT_PR_PPMU_STATE,                    new UTL_GDT_PROPERTY ("PPMU State",             GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "Active:  can change the state of the DUT\nPassive: cannot change the state of the DUT" ) );

	// Create and register an operation. Again, the ID is passed to the constructor.
	//
	RegisterOperation (VI_GDT_OP_INITIALIZE,					new UTL_GDT_OPERATION ( "Initialize" ) );
	RegisterOperation (VI_GDT_OP_READ_ALARMS,					new UTL_GDT_OPERATION ( "Read Alarms" ) );

	RegisterOperation (VI_GDT_OP_MEASURE_INITIALIZE,			new UTL_GDT_OPERATION ( "Init Meas" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_CLEAR,					new UTL_GDT_OPERATION ( "Clear Meas" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_START,					new UTL_GDT_OPERATION ( "Start Meas" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_READ_AVE,				new UTL_GDT_OPERATION ( "Read Ave" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_READ_GANG,				new UTL_GDT_OPERATION ( "Read Ganged" ) );
	RegisterOperation (VI_GDT_OP_MEASURE,						new UTL_GDT_OPERATION ( "Measure Immed" ) );

	RegisterOperation (VI_GDT_OP_WAVEFORM_START,				new UTL_GDT_OPERATION ( "Start Waveform" ) );
	RegisterOperation (VI_GDT_OP_WAVEFORM_STOP,					new UTL_GDT_OPERATION ( "Stop Waveform" ) );
	RegisterOperation (VI_GDT_OP_WAVEFORM_DELETE,				new UTL_GDT_OPERATION ( "Delete Waveform" ) );
	RegisterOperation (VI_GDT_OP_COMP_SET_DEF_BW,				new UTL_GDT_OPERATION ( "Set Default Bandwidth" ) );

#if 0
	//
	//	Following ould be used some day but now yet
	//
	RegisterOperation (VI_GDT_OP_MEASURE_V_AVE,					new UTL_GDT_OPERATION ( "Read Vave" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_I_AVE,					new UTL_GDT_OPERATION ( "Read Iave" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_VDIFF_AVE,				new UTL_GDT_OPERATION ( "Read Vdiff ave" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_START_DIFF,			new UTL_GDT_OPERATION ( "Start Diff Measure" ) );
	RegisterOperation (VI_GDT_OP_MEASURE_COUNT,					new UTL_GDT_OPERATION ( "Meas Count" ) );

	RegisterOperation (VI_GDT_OP_ENABLE_AUTO_RAILS,				new UTL_GDT_OPERATION ( "Enable Auto Rails" ) );
	RegisterOperation (VI_GDT_OP_CONFIG_INDEPENDENT,			new UTL_GDT_OPERATION ( "Set Config Independent" ) );
	RegisterOperation (VI_GDT_OP_COMP_SET_AMMETER,				new UTL_GDT_OPERATION ( "Set Ammeter" ) );
#endif

#if 0
	// Create and register graphic tags if needed.
	//
	RegisterGraphicTag (VI_GDT_TAG_TEXT1, new UTL_GDT_GRAPHIC_TAG ( "TEXT1", true, COLOR_BLACK ) ); // name, visible, color

#endif

	//
	//	measure types	- for measure type and last measure type
	//
	measureTypes.Resize( 13 ) ;

	measureTypes[ 0 ] = "VI_MEASURE_UNDEFINED";
	measureTypes[ 1 ] = "VI_MEASURE_I";
	measureTypes[ 2 ] = "VI_MEASURE_V";
	measureTypes[ 3 ] = "VI_MEASURE_VDIFF";
	measureTypes[ 4 ] = "VI_MEASURE_V_I";
	measureTypes[ 5 ] = "VI_MEASURE_RAIL_MAX";
	measureTypes[ 6 ] = "VI_MEASURE_RAIL_MIN";
	measureTypes[ 7 ] = "VI_MEASURE_MS_HS";
	measureTypes[ 8 ] = "VI_MEASURE_MS_LS";
	measureTypes[ 9 ] = "VI_MEASURE_VCHARGE";
	measureTypes[ 10 ] = "VI_MEASURE_GROUND";
	measureTypes[ 11 ] = "VI_MEASURE_THEVENIN";
	measureTypes[ 12 ] = "VI_MEASURE_MS_DIFF";

	//	Ready if ever needed 
	//
	viPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi"); 

	InitializeSpecific();		//	defined by each physical driver GDT instrument

	StringS1D dummyNames(1);
	dummyNames += "DummyWaveform";
	LoadEnums(VI_GDT_PR_WAVEFORM_NAME, dummyNames);
	
	insert_graphictag(0, 										new EVD_GDTGraphicTag("PPMU_N", true, 0));

	return 0;
}

//////////////////////////////////////////////////////////////////////////////////
//
//	Following is not intended to be instantiated or used as this is a generic instrument and
//	GDT instruments are created from physical instruments. This is here as an example only.
//
//	Note : Call to GetHardwareType() should fail as generic drivers do not have hardware types.
//
void UTL_VI_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "VI_general.xml" ;

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( VI_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VI_Link", xmlFile, "VI", GetHardwareType() ) );

	//
 	//	register the all possible enum values for this physical GDT instrument
	//
	//	force types
	//
	StringS1D 	forceTypes( 2 ) ;
	forceTypes[ 0 ] = "VI_FORCE_V";
	forceTypes[ 1 ] = "VI_FORCE_I";
	LoadEnums( VI_GDT_PR_FORCE_TYPE, forceTypes );

	//	connect paths enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT );			//	0 : DUT
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_LOOPBACK",			VI_LOOPBACK );			//	1 : LOOPBACK
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	2,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	2 : DISCONNECTED

	StringS1D 	connModes( 2 ) ;
	connModes[ 0 ] = "VI_MODE_LOCAL";
	connModes[ 1 ] = "VI_MODE_REMOTE";

	//	connect HS mode enums
	//
	LoadEnums( VI_GDT_PR_CONNECT_MODE_HS, connModes );

	//	connect LS mode enums
	//
	LoadEnums( VI_GDT_PR_CONNECT_MODE_LS, connModes );

	//	measure method enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL );			//	0 : PARALLEL
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",	MEASURE_SERIAL );			//	1 : SERIAL

	//	filter type enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS );		//	0 : BYPASS
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,	1,	"VI_FILTER_LOW_PASS",	VI_FILTER_LOW_PASS );	//	1 : LOW PASS

	//
	//	measure types
	//
	LoadEnums( VI_GDT_PR_MEASURE_TYPE, measureTypes );

  //  Transient Detect Type Enums
  //
  LoadEnum( VI_GDT_PR_TRANSIENT_TYPE,   0,  "VI_MEASURE_I",     VI_MEASURE_I );     //  0 : Current
  LoadEnum( VI_GDT_PR_TRANSIENT_TYPE,   1,  "VI_MEASURE_V",     VI_MEASURE_V );     //  1 : Voltage

  //  Transient Detect Mode Enums
  //
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   0,  "VI_TRANSIENT_TRIP_HIGH",     VI_TRANSIENT_TRIP_HIGH ); //  0 : High Limit
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   1,  "VI_TRANSIENT_TRIP_LOW",    VI_TRANSIENT_TRIP_LOW );  //  1 : Low Limit
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   2,  "VI_TRANSIENT_TRIP_BOTH",   VI_TRANSIENT_TRIP_BOTH ); //  2 : Both Limits
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   3,  "VI_TRANSIENT_TRIP_NONE",   VI_TRANSIENT_TRIP_NONE ); //  3 : None
}

//////////////////////////////////////////////////////////////////////////////////
//
// Pass the instrument state to the GDT properties.
// The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first
// active site, but we do not want to impose such a limitation.
// There is a service that can create such a PinML out of an
// array of tester resources. The pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs.
// All pin-based instrument Get APIs return M1D types and the GDT
// property Set APIs should accept PinML and M1D types or single-site
// types along with a pin index and a site. The latter can be used also
// for non-pin-based instruments.
// Note that such a call will be made for each hardware type of the pins of
// interest. This is because each hardware type may imply a different set of
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//
void UTL_VI_GDT_Instrument::GetProperties (const PinML& pins)
{
	// Read the data from the driver and pass it to GDT only for the
	// properties that are valid for the current XML/HW type:
	//

	// Pin site loops are necessary if a GUI property needs to be modified
	// specifically based on M1D data read from the instrument. This can be
	// graying/ungraying out, recalculation, coloring, etc.
	//

	int	npins = pins.GetNumPins();
	int	idx;

#if 0
	printf( "\n *****     Calling GDT GetProperties() : Pins = " );
	pins.Print();
#endif

	//	force
	//

//SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


	BoolM1D Coupling;
	BoolM1D VComActive;
	BoolM1D PpmuActive;
	StringM1D SequenceExecuted;
	
	//This PropertyExists(VI_SERDES_GDT_PR_P_OR_N) check should be before all Serdes other PropertyExists checks.
	//Here TiePins is running.
	if (PropertyExists(VI_SERDES_GDT_PR_P_OR_N))
	{
		TiePins(pins);

		//Can't make tags work //amovsisy
		//for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
		//{
		//	for (int pIdx = 0; pIdx < npins; pIdx++)
		//	{
		//		SetGraphicTagVisible (0, pIdx, *siter, true); //true is HIDE
		//	}
		//}
		
		//SerdesStatusM1D SerdesStatus;
		//UTL_SERDES_PIN_STATUS_STRUCT* p_pinStatus;
		UTL_SERDES_PIN_STATUS_STRUCT p_pinStatus(pins, Coupling, VComActive, PpmuActive, SequenceExecuted);
		
		UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
		if (serdesPM != NULL)
			serdesPM->ReadProperty(UTL_SERDES_PR_RD_PIN_STATUS, pins, p_pinStatus);
	}
	//
	
	
	if (PropertyExists (VI_SERDES_GDT_PR_PPMU_STATE))
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				bool bTiedPinIsP;
				int iTiedPinIdx = GetTiedPinIdx(pins[pIdx].GetName(), bTiedPinIsP);
				
				if(PpmuActive[pIdx][*siter])
					SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_STATE,     pIdx, *siter, "Active" );
				else
					SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_STATE,     pIdx, *siter, "Passive" );
				
				if(iTiedPinIdx != -1)
				{
					if(bTiedPinIsP)
					{
						if(PpmuActive[iTiedPinIdx][*siter])
							SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,     pIdx, *siter, "P: Active" );
						else
							SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,     pIdx, *siter, "P: Passive" );
					}
					else
					{
						if(PpmuActive[iTiedPinIdx][*siter])
							SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,     pIdx, *siter, "N: Active" );
						else
							SetPropertyValueStringS (VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,     pIdx, *siter, "N: Passive" );
					}
				}
			}
		}
	}
	
	if (PropertyExists (VI_SERDES_GDT_PR_VCOM_STATE))
	{
		
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if(VComActive[pIdx][*siter])
					SetPropertyValueStringS (VI_SERDES_GDT_PR_VCOM_STATE,     pIdx, *siter, "Active" );
				else
					SetPropertyValueStringS (VI_SERDES_GDT_PR_VCOM_STATE,     pIdx, *siter, "Passive" );
			}
		}
	}
	
	if (PropertyExists(VI_SERDES_GDT_PR_DCL_STATE))
	{
		UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
		BoolM1D relayStates = BoolM1D(npins);
		// is the HW filter already set for pins?
		VIPropMan->GetProperty(VI_PR_COMBO_DCL_PPMU_RELAY, pins, relayStates);
		//SetPropertyValueBoolM1D (VI_GDT_PR_COMBO_DCL_PPMU_RELAY, pins, relayStates);
		
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if(relayStates[pIdx][*siter])
					SetPropertyValueStringS (VI_SERDES_GDT_PR_DCL_STATE,     pIdx, *siter, "Active" );
				else
					SetPropertyValueStringS (VI_SERDES_GDT_PR_DCL_STATE,     pIdx, *siter, "Passive" );
			}
		}
	}
	
	if (PropertyExists(VI_SERDES_GDT_PR_COUP_RELAY_P) && PropertyExists(VI_SERDES_GDT_PR_COUP_RELAY_N))
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				int i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
				int i_hsioID = i_ResInst >> 2;
				int i_pinIdxP = mapPinPairs[i_hsioID].i_idxPinP;
				int i_pinIdxN = mapPinPairs[i_hsioID].i_idxPinN;
				
				bool bTiedPinIsP;
				int iTiedPinIdx = GetTiedPinIdx(pins[pIdx].GetName(), bTiedPinIsP);
				
				if(pIdx == i_pinIdxP)
				{
					SetPropertyValueBoolS (VI_SERDES_GDT_PR_COUP_RELAY_P,     pIdx, *siter, Coupling[i_pinIdxP][*siter] );
					if(iTiedPinIdx != -1)
						SetPropertyValueBoolS (VI_SERDES_GDT_PR_COUP_RELAY_N,     pIdx, *siter, Coupling[iTiedPinIdx][*siter] );
				}
				if(pIdx == i_pinIdxN)
				{
					SetPropertyValueBoolS (VI_SERDES_GDT_PR_COUP_RELAY_N,     pIdx, *siter, Coupling[i_pinIdxN][*siter] );
					if(iTiedPinIdx != -1)
						SetPropertyValueBoolS (VI_SERDES_GDT_PR_COUP_RELAY_P,     pIdx, *siter, Coupling[iTiedPinIdx][*siter] );
				}
			}
		}
	}
	
	if (PropertyExists (VI_SERDES_GDT_PR_PPMU_CONNECT))
	{
		VIConnectPathM1D	viConnectPath = UTL::VI.GetConnectPath(pins);
		
		SetPropertyValueIntM1D (VI_SERDES_GDT_PR_PPMU_CONNECT, pins, viConnectPath );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				int i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
				int i_hsioID = i_ResInst >> 2;
				int i_pinIdxP = mapPinPairs[i_hsioID].i_idxPinP;
				int i_pinIdxN = mapPinPairs[i_hsioID].i_idxPinN;
				

				bool bTiedPinIsP;
				int iTiedPinIdx = GetTiedPinIdx(pins[pIdx].GetName(), bTiedPinIsP);
				bool bTiedConnected = false;
				if(viConnectPath[ *siter ][ iTiedPinIdx ] == VI_TO_DUT)
					bTiedConnected = true;
								  
				switch ( viConnectPath[ *siter ][ pIdx ] )
				{
					case VI_TO_DUT :
					{
						if(i_pinIdxP == pIdx)
						{
							SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_P, pIdx, *siter, 1 );
							if(iTiedPinIdx != -1)
								SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_N, pIdx, *siter, bTiedConnected);
						}
						if(i_pinIdxN == pIdx)
						{
							SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_N, pIdx, *siter, 1 );
							if(iTiedPinIdx != -1)
								SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_P, pIdx, *siter, bTiedConnected);
						}
						break;
					}
					case VI_DISCONNECTED :
					default :
					{
						if(i_pinIdxP == pIdx)
						{
							SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_P, pIdx, *siter, 0 );
							if(iTiedPinIdx != -1)
								SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_N, pIdx, *siter, bTiedConnected);
						}
						if(i_pinIdxN == pIdx)
						{
							SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_N, pIdx, *siter, 0 );
							if(iTiedPinIdx != -1)
								SetPropertyValueBoolS (VI_SERDES_GDT_PR_CONNECT_RELAY_P, pIdx, *siter, bTiedConnected);
						}
						break;
					}
				}
			}
		}
	}
	
	if (PropertyExists(VI_SERDES_GDT_PR_FORCE_TYPE))
	{
		viSerdesForceType = UTL::VI.GetForceType(pins);
		SetPropertyValueIntM1D (VI_SERDES_GDT_PR_FORCE_TYPE, pins, viSerdesForceType );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++) 
			{
				if ( viSerdesForceType[ *siter ][ pIdx ] == VI_FORCE_V )
				{
					SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY,     pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY,     pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MIN_RELAY, pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY,     pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY,     pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MIN_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 0 );
				}
			}
		}
	}
	//HSIO VCOM
	if (PropertyExists (VI_SERDES_GDT_PR_VCOM))
	{
		//viSerdesForceType = UTL::VI.GetForceType(pins);
		UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
		FloatM1D f_Vcom = FloatM1D(npins);
		if(serdesPM)
		{
			serdesPM->GetProperty(UTL_SERDES_PR_VCOM, pins, f_Vcom);
			viSerdesVcom = f_Vcom;
			SetPropertyValueFloatM1D(VI_SERDES_GDT_PR_VCOM, pins, f_Vcom);
		}
	}
	//HSIO VREF
	if (PropertyExists (VI_SERDES_GDT_PR_VREF))
	{
		UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
		FloatM1D f_Vref = FloatM1D(npins);
		if(serdesPM)
		{
			serdesPM->GetProperty(UTL_SERDES_PR_VREF, pins, f_Vref);
			viSerdesVref = f_Vref;
			SetPropertyValueFloatM1D(VI_SERDES_GDT_PR_VREF, pins, f_Vref);
		}
	}
	if (PropertyExists (VI_SERDES_GDT_PR_P_OR_N))
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				int i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
				int i_hsioID = i_ResInst >> 2;
				int i_pinIdxP = mapPinPairs[i_hsioID].i_idxPinP;
				int i_pinIdxN = mapPinPairs[i_hsioID].i_idxPinN;
				
				if(i_pinIdxP != -1)
					SetPropertyValueBoolS (VI_SERDES_GDT_PR_P_OR_N, i_pinIdxP, *siter, 0 );
				if(i_pinIdxN != -1)
					SetPropertyValueBoolS (VI_SERDES_GDT_PR_P_OR_N, i_pinIdxN, *siter, 1 );
			}
		}
	}
//END of SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	if (PropertyExists(VI_GDT_PR_FORCE_TYPE))
	{
		VIForceTypeM1D	viForceType = UTL::VI.GetForceType(pins);

		SetPropertyValueIntM1D (VI_GDT_PR_FORCE_TYPE, pins, viForceType );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( viForceType[ *siter ][ pIdx ] == VI_FORCE_V )
				{
					SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY,     pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY,     pIdx, *siter, 0 );
	 				SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MIN_RELAY, pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 1 );
				}
				else
				{
	        			BoolM1D vClampSingleBool(npins);
					UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	        			VIPropMan->GetProperty(VI_PR_VCLAMP_SINGLE,  pins,  vClampSingleBool);

					SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY,     pIdx, *siter, 0 );
                                        if (vClampSingleBool == true) {
                                        	if (UTL::VI.GetForceI(pins) < 0.0) {
							SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 1 );
							SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 0 );
                                        	} else {
							SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 0 );
							SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 1 );
                                        	}
					} else {
						SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MIN_RELAY, pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_VCLAMP_MAX_RELAY, pIdx, *siter, 1 );
                                        }
					SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY,     pIdx, *siter, 1 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MIN_RELAY, pIdx, *siter, 0 );
					SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_VFORCE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE, pins, UTL::VI.GetForceV(pins));
	}
	if (PropertyExists(VI_GDT_PR_VFORCE_RANGE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE_RANGE, pins, UTL::VI.GetForceVRange(pins));
	}
	if (PropertyExists(VI_GDT_PR_IFORCE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_IFORCE, pins, UTL::VI.GetForceI(pins));
	}
	if (PropertyExists(VI_GDT_PR_IFORCE_RANGE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_IFORCE_RANGE, pins, UTL::VI.GetForceIRange(pins));
	}

	//	clamps
	//
	if (PropertyExists(VI_GDT_PR_VCLAMP_MAX))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_VCLAMP_MAX, pins, UTL::VI.GetClampVmax(pins));
	}
	if (PropertyExists(VI_GDT_PR_VCLAMP_MIN))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_VCLAMP_MIN, pins, UTL::VI.GetClampVmin(pins));
	}
	if (PropertyExists(VI_GDT_PR_ICLAMP_MAX))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_ICLAMP_MAX, pins, UTL::VI.GetClampImax(pins));
	}
	if (PropertyExists(VI_GDT_PR_ICLAMP_MIN))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_ICLAMP_MIN, pins, UTL::VI.GetClampImin(pins));
	}

	//	connection
	//
	if (PropertyExists(VI_GDT_PR_COMBO_DCL_RELAY))
	{
		UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
		BoolM1D relayStates = BoolM1D(npins);
		// is the HW filter already set for pins?
		VIPropMan->GetProperty(VI_PR_COMBO_DCL_PPMU_RELAY, pins, relayStates);
		SetPropertyValueBoolM1D (VI_GDT_PR_COMBO_DCL_RELAY, pins, relayStates);
	}
	if (PropertyExists(VI_GDT_PR_DCL_RELAY))
	{
	        UTL_PROPERTY_MANAGER *DigitalPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
	        int npins = pins.GetNumPins();
	        ConnectStateM1D relayState(npins);
	        BoolM1D relayStateBool(npins);

	        DigitalPropMan->GetProperty(DIGITAL_PR_DCL_PATH,  pins,  relayState);

	        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	        {
	            for (int pIdx = 0; pIdx < npins; pIdx++)
	            {
	                if (relayState[siter.GetValue()][pIdx] == CONNECT_ON)
	                   relayStateBool[siter.GetValue()][pIdx] = true;
	                else
	                   relayStateBool[siter.GetValue()][pIdx] = false;
	            }
	        }
	        SetPropertyValueBoolM1D (VI_GDT_PR_DCL_RELAY, pins, relayStateBool);
	}
        if (PropertyExists(VI_GDT_PR_DUT_RELAY))
        {
                UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
                BoolM1D relayStates = BoolM1D(npins);
                // is the HW filter already set for pins?
                VIPropMan->GetProperty(VI_PR_DUT_RELAY, pins, relayStates);
                SetPropertyValueBoolM1D (VI_GDT_PR_DUT_RELAY, pins, relayStates);
	}
	if (PropertyExists(VI_GDT_PR_DCL_STATE))
	{
		UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
		EnumM1D<UTL_VI_DCL_PPMU_STATE> dclStates = EnumM1D<UTL_VI_DCL_PPMU_STATE>(npins);
		// is the HW filter already set for pins?
		VIPropMan->GetProperty(VI_PR_DCL_STATE, pins, dclStates);
		SetPropertyValueIntM1D (VI_GDT_PR_DCL_STATE, pins, dclStates);
	}
	if (PropertyExists(VI_GDT_PR_PPMU_STATE))
	{
		UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
		EnumM1D<UTL_VI_DCL_PPMU_STATE> ppmuStates = EnumM1D<UTL_VI_DCL_PPMU_STATE>(npins);
		// is the HW filter already set for pins?
		VIPropMan->GetProperty(VI_PR_PPMU_STATE, pins, ppmuStates);
		SetPropertyValueIntM1D (VI_GDT_PR_PPMU_STATE, pins, ppmuStates);
	}	
	if (PropertyExists (VI_GDT_PR_CONNECT_PATH))
	{
        VIGuardModeM1D viGuardDisconnectMode( VI_GUARD_FLOATING );
		bool guardDisconnectExists( PropertyExists( VI_GDT_PR_GUARD_DISCONNECT_MODE ) );
        if (guardDisconnectExists)
		{
            viGuardDisconnectMode = UTL::VI.GetGuardDisconnectMode(pins);
		}
		bool altInputExists( PropertyExists( VI_GDT_PR_CONNECT_ALT_INPUT_RELAY   ) );		//	indicates vs1k

		VIConnectPathM1D	viConnectPath 	= UTL::VI.GetConnectPath(pins);
		VIConnectModeM1D	viConnectHSMode = UTL::VI.GetConnectMode(pins);

		SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_PATH, pins, viConnectPath );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				switch ( viConnectPath[ *siter ][ pIdx ] )
				{
					case VI_TO_DUT :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	pIdx, *siter, 1 );
						if ( altInputExists )
						{
							switch( viConnectHSMode[ *siter ][ pIdx ] )
							{
								case VI_MODE_LOCAL  :
								case VI_MODE_REMOTE :
								{
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 1 );
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,	pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_FORCE_RELAY,	        pIdx, *siter, 1 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_GROUND_RELAY,	    pIdx, *siter, 0 );
									break;
								}
								case VI_MODE_THROUGH :
								{
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,	pIdx, *siter, 1 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_FORCE_RELAY,	        pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_GROUND_RELAY,	    pIdx, *siter, 1 );
									break;
								}
								default :
								{
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,	pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_FORCE_RELAY,	        pIdx, *siter, 0 );
									SetPropertyValueBoolS (VI_GDT_PR_GUARD_GROUND_RELAY,	    pIdx, *siter, 0 );
									break;
								}
							}
						}
						else
						{
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 1 );
						}
						break;
					}
					case VI_TO_ABUS :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_GUARD_FORCE_RELAY,	        pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_GUARD_GROUND_RELAY,	    pIdx, *siter, 
								guardDisconnectExists ? ((viGuardDisconnectMode[*siter][pIdx] == VI_GUARD_GROUNDED) ? 1 : 0) : 0);
						break;
					}
					case VI_LOOPBACK :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	pIdx, *siter, 0 );
						break;
					}
					case VI_DISCONNECTED :
					default :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, 	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_GUARD_FORCE_RELAY,	        pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_GUARD_GROUND_RELAY,	    pIdx, *siter, 
								guardDisconnectExists ? ((viGuardDisconnectMode[*siter][pIdx] == VI_GUARD_GROUNDED) ? 1 : 0) : 0);
						break;
					}
				}
			}
		}
	}

	if ((PropertyExists(VI_GDT_PR_DCL_RELAY) || PropertyExists(VI_GDT_PR_COMBO_DCL_RELAY)) && PropertyExists(VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY)) // only for FX PPMU
	{
        UTL_PROPERTY_MANAGER *DigitalPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
        ConnectStateM1D relayState(npins);
        BoolM1D relayStateBool(npins);

        DigitalPropMan->GetProperty(DIGITAL_PR_ABUS_PATH, pins, relayState);

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if (relayState[siter.GetValue()][pIdx] == CONNECT_ON)
					relayStateBool[siter.GetValue()][pIdx] = true;
				else
					relayStateBool[siter.GetValue()][pIdx] = false;
			}
		}
		SetPropertyValueBoolM1D (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY, pins, relayStateBool);
	}

#if 0
	if (PropertyExists (VI_GDT_PR_CONNECT_MODE))
	{
		printf( "    VI_GDT_PR_CONNECT_MODE exists <%d>\n" );

		SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE, pins, UTL::VI.GetConnectMode(pins));
	}
#endif

	if (PropertyExists (VI_GDT_PR_CONNECT_MODE_HS))
	{
		bool isLocalSenseExist		( PropertyExists( VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY ) );
		bool isComboPPMURelayExist	( PropertyExists( VI_GDT_PR_COMBO_PPMU_RELAY 		  ) );
		bool isDUTInputExist		( PropertyExists( VI_GDT_PR_CONNECT_DUT_INPUT_RELAY   ) );

		VIConnectModeM1D	viConnectHSMode = UTL::VI.GetConnectMode(pins);
		VIConnectPathM1D	viConnectPath 	= UTL::VI.GetConnectPath(pins);

		SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE_HS, pins, viConnectHSMode );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				switch ( viConnectHSMode[ *siter ][ pIdx ] )
				{
					case VI_MODE_LOCAL :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,	pIdx, *siter, 0 ); // ABUS remote sense relay must be off
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,	pIdx, *siter, 1 ); // Needed when there is no local sense relay
					    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,	pIdx, *siter, 1 ); // Needed when there is no HIZ relay
					    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SENSE_RELAY,	pIdx, *siter, 0 ); // Needed when there to open VM sense 
					    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SWITCH,	pIdx, *siter, 0 ); // Needed when there to open VM Switch 
						if (isLocalSenseExist || isComboPPMURelayExist) 
                        {
							SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,              pIdx, *siter, 1 ); // Tracks local sense state
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 );
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 		pIdx, *siter, 0 );

						} 
                        else 
                        {
							if (viConnectPath[ *siter ][ pIdx ] != VI_DISCONNECTED) 
                            {
                                if (isDUTInputExist) // HDVI specific - local sense path goes through the high sense and DUT input relays.
                                {
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 1 );
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 		pIdx, *siter, 1 );
                                }
								else
								{
									SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 ); // High sense off for all other instruments
								}
							} 
                            else 
                            {
								SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,              pIdx, *siter, 0 ); // Off for disconnect
								SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 ); // Off for disconnect
								SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 		pIdx, *siter, 0 ); // Off for disconnect
							}
						}
						break;
					}
					case VI_MODE_REMOTE :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,	pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,              pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SENSE_RELAY,	pIdx, *siter, 0 ); // Needed when there to open VM sense 
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SWITCH,	pIdx, *siter, 0 ); // Needed when there to open VM Switch 
						if ( viConnectPath[ *siter ][ pIdx ] == VI_TO_ABUS )
						{
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 );
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		pIdx, *siter, 1 );
						}
						else
                        {
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY, pIdx, *siter, 0 );
							if ( viConnectPath[ *siter ][ pIdx ] == VI_DISCONNECTED )
								SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 );
							else
								SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 1 );
						}
						break;
					}
					case VI_MODE_REMOTE_HIZ :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,          pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 	pIdx, *siter, 0 );
						if ( viConnectPath[ *siter ][ pIdx ] != VI_TO_ABUS )
						{
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 1 );
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		pIdx, *siter, 0 );
						}
						else
						{
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 );
							SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		pIdx, *siter, 1 );
						}
						break;
					}
					case VI_MODE_VM :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SENSE_RELAY,		pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_VM_SWITCH,		pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,              pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 		pIdx, *siter, 0 );
						// Make sure the DUT force relay and output On/Off switch are opened
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,	pIdx, *siter, 0 );
						break;
					}
					case VI_MODE_THROUGH :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_COMBO_PPMU_RELAY,              pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, 	pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_INPUT_RELAY, 		pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,		pIdx, *siter, 0 );
						break;
					}
					default :
					{
						break;
					}
				}
			}
		}
	}

	if (PropertyExists (VI_GDT_PR_CONNECT_MODE_LS))
	{
		VIConnectModeM1D	viConnectLSMode =  UTL::VI.GetConnectDZMode(pins);

		SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE_LS, pins, viConnectLSMode );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				switch ( viConnectLSMode[ *siter ][ pIdx ] )
				{
					case VI_MODE_LOCAL :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DZ_RELAY,		pIdx, *siter, 0 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_GROUND_RELAY,		pIdx, *siter, 1 );
						break;
					}
					case VI_MODE_REMOTE :
					{
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DZ_RELAY,		pIdx, *siter, 1 );
						SetPropertyValueBoolS (VI_GDT_PR_CONNECT_GROUND_RELAY,		pIdx, *siter, 0 );
						break;
					}
					default :
					{
						break;
					}
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_CONNECT_MS))
	{
		//	printf( "    VI_GDT_PR_CONNECT_MS exists <%d>\n", VI_GDT_PR_CONNECT_MS);

		ConnectStateM1D state = UTL::VI.GetMSState(pins);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_CONNECT_MS, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_CONNECT_MS, pIdx, *siter, 0 );
				}
			}
		}
	}

	if (PropertyExists (VI_GDT_PR_CONNECT_MODE_MS))
	{
		//	printf( "    VI_GDT_PR_CONNECT_MODE_MS exists <%d>\n", VI_GDT_PR_CONNECT_MODE_MS);

		VIConnectMSModeM1D	msMode = UTL::VI.GetConnectMSMode(pins);
		SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE_MS, pins, msMode);

		//	following is for VS1K instrument initially
		//
		if ( PropertyExists( VI_GDT_PR_MEASURE_HI_VRELAY ) && PropertyExists( VI_GDT_PR_MEASURE_LO_VRELAY ) )
		{
			ConnectStateM1D		msConn( pins.GetNumPins(), CONNECT_OFF );
			viPropertyManager->GetProperty( VI_PR_MS_CONNECT, pins, msConn );
			for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
			{
				for( int pIdx = 0; pIdx < npins; pIdx++ )
				{
					if ( msConn[ *siter ][ pIdx ] == CONNECT_OFF )
					{
						SetPropertyValueBoolS ( VI_GDT_PR_CONNECT_STATE_MS,   pIdx, *siter, CONNECT_OFF );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_HI_VRELAY,  pIdx, *siter, CONNECT_OFF );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_LO_VRELAY,  pIdx, *siter, CONNECT_OFF );
					}
					else
					{
						SetPropertyValueBoolS ( VI_GDT_PR_CONNECT_STATE_MS,   pIdx, *siter, CONNECT_ON );
						switch ( msMode[ *siter ][ pIdx ] )
						{
							case	VI_CONNECT_MS_HS :
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_HI_VRELAY,  pIdx, *siter, CONNECT_ON  );
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_LO_VRELAY,  pIdx, *siter, CONNECT_OFF );
								break;
							case	VI_CONNECT_MS_LS :
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_HI_VRELAY,  pIdx, *siter, CONNECT_OFF );
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_LO_VRELAY,  pIdx, *siter, CONNECT_ON  );
								break;
							case	VI_CONNECT_MS_BOTH :
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_HI_VRELAY,  pIdx, *siter, CONNECT_ON  );
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_LO_VRELAY,  pIdx, *siter, CONNECT_ON  );
								break;
							default :
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_HI_VRELAY,  pIdx, *siter, CONNECT_OFF );
								SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_LO_VRELAY,  pIdx, *siter, CONNECT_OFF );
								break;
						}
					}
				}
			}
		}
	}

	if (PropertyExists (VI_GDT_PR_GUARD_DISCONNECT_MODE))
	{
		//	printf( "    VI_GDT_PR_GUARD_DISCONNECT_MODE exists <%d>\n", VI_GDT_PR_GUARD_DISCONNECT_MODE);

		SetPropertyValueIntM1D (VI_GDT_PR_GUARD_DISCONNECT_MODE, pins, UTL::VI.GetGuardDisconnectMode(pins));
	}

	if (PropertyExists (VI_GDT_PR_SWITCH_MODE))
	{
		SetPropertyValueIntM1D (VI_GDT_PR_SWITCH_MODE, pins, UTL::VI.GetSwitchMode(pins));
	}

	//	gate connection
	//
	if (PropertyExists (VI_GDT_PR_GATE_STATE))
	{
		VIGateStateM1D viGateState = UTL::VI.GetGateState(pins);
		SetPropertyValueIntM1D (VI_GDT_PR_GATE_STATE, pins, viGateState);
	}
	if (PropertyExists (VI_GDT_PR_GATE_MODE))
	{
		//	printf( "    VI_GDT_PR_GATE_MODE exists <%d>\n", VI_GDT_PR_GATE_MODE);

		SetPropertyValueIntM1D (VI_GDT_PR_GATE_MODE, pins, UTL::VI.GetGateMode(pins));
	}
	if (PropertyExists (VI_GDT_PR_GATE_TIME))
	{
		//	printf( "    VI_GDT_PR_GATE_TIME exists <%d>\n", VI_GDT_PR_GATE_TIME);

		SetPropertyValueFloatM1D (VI_GDT_PR_GATE_TIME, pins, UTL::VI.GetGateTime(pins));
	}

	//	source triggers
	//
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_START_STATE))
	{
		ConnectStateM1D state = UTL::VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_START_STATE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_START_STATE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_START_SYNCREF))
	{
		SetPropertyValueStringM1D (VI_GDT_PR_SRC_TRIG_START_SYNCREF, pins, UTL::VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
	}

	if (PropertyExists (VI_GDT_PR_SRC_TRIG_STEP_STATE))
	{
		ConnectStateM1D state = UTL::VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_STEP_STATE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_STEP_STATE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF))
	{
		SetPropertyValueStringM1D (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pins, UTL::VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
	}

	if (PropertyExists (VI_GDT_PR_SRC_TRIG_GATE_STATE))
	{
		ConnectStateM1D state = UTL::VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_GATE_STATE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_SRC_TRIG_GATE_STATE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF))
	{
		SetPropertyValueStringM1D (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF, pins, UTL::VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE));
	}

	//	measure triggers
	//
	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_START_STATE))
	{
		ConnectStateM1D state = UTL::VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_START_SYNCREF))
	{
		SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, UTL::VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
	}

	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_STEP_STATE))
	{
		ConnectStateM1D state = UTL::VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( state[ *siter ][ pIdx ] == CONNECT_ON )
				{
					SetPropertyValueBoolS( VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF))
	{
		SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pins, UTL::VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
	}
	if (PropertyExists(VI_GDT_PR_MEAS_TRIG_DELAY))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_MEAS_TRIG_DELAY, pins, UTL::VI.GetMeasureTriggerDelay(pins));
	}

	//	compensation
	//
	if (PropertyExists(VI_GDT_PR_COMP_BW_FREQ))
	{
		//	printf( "    VI_GDT_PR_COMP_BW_FREQ exists <%d>\n", VI_GDT_PR_COMP_BW_FREQ);

		SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_FREQ, pins, UTL::VI.GetBandwidth(pins));
	}
	if (PropertyExists(VI_GDT_PR_COMP_BW_TYPE))
	{
		//	printf( "    VI_GDT_PR_COMP_BW_TYPE exists <%d>\n", VI_GDT_PR_COMP_BW_TYPE);

		SetPropertyValueIntM1D (VI_GDT_PR_COMP_BW_TYPE, pins, UTL::VI.GetCompensationVType(pins));
	}
	if (PropertyExists(VI_GDT_PR_COMP_BW_CLOAD))
	{
		//	printf( "    VI_GDT_PR_COMP_BW_CLOAD exists <%d>\n", VI_GDT_PR_COMP_BW_CLOAD);

		SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_CLOAD, pins, UTL::VI.GetCompensationVCload(pins));
	}

	//	ripple
	//
	if (PropertyExists(VI_GDT_PR_RIPPLE_PATH))
	{
		VIRippleConnectPathM1D	viRippleConnectPath =  UTL::VI.GetRippleConnectPath(pins);

		//	IO.Print( IO.Stdout,  "\n VI_GDT_PR_RIPPLE_PATH : %d\n",  (IntM1D)viRippleConnectPath );

		SetPropertyValueIntM1D (VI_GDT_PR_RIPPLE_PATH, pins, viRippleConnectPath  );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				switch ( viRippleConnectPath[ *siter ][ pIdx ] )
				{
					case VI_RIPPLE_TO_DUT :
					case VI_RIPPLE_TO_ABUS :
					case VI_RIPPLE_TO_DUT_DIFF :
					case VI_RIPPLE_TO_ABUS_DIFF :
					case VI_RIPPLE_SOURCE :
					{
						SetPropertyValueBoolS (VI_GDT_PR_RIPPLE_RELAY, pIdx, *siter, 1 );
						break;
					}
					case VI_RIPPLE_DISCONNECTED :
					default :
					{
						SetPropertyValueBoolS (VI_GDT_PR_RIPPLE_RELAY, pIdx, *siter, 0 );
						break;
					}
				}
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_RIPPLE_MODE))
	{
		VIRippleModeM1D mode = UTL::VI.GetRippleMode(pins);
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				if ( mode[ *siter ][ pIdx ] == VI_RIPPLE_INVERTED )
				{
					SetPropertyValueBoolS( VI_GDT_PR_RIPPLE_MODE, pIdx, *siter, 1 );
				}
				else
				{
					SetPropertyValueBoolS( VI_GDT_PR_RIPPLE_MODE, pIdx, *siter, 0 );
				}
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_RIPPLE_GAIN))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_RIPPLE_GAIN, pins, UTL::VI.GetRippleGain(pins));
	}

	//	rails
	//
	if (PropertyExists(VI_GDT_PR_RAILS_MODE))
	{
		//	printf( "    VI_GDT_PR_RAILS_MODE exists <%d>\n", VI_GDT_PR_RAILS_MODE);

		SetPropertyValueIntM1D (VI_GDT_PR_RAILS_MODE, pins, UTL::VI.GetRailsMode(pins));
	}
	if (PropertyExists(VI_GDT_PR_RAILS_UPPER))
	{
		//	printf( "    VI_GDT_PR_RAILS_UPPER exists <%d>\n", VI_GDT_PR_RAILS_UPPER);

		SetPropertyValueFloatM1D (VI_GDT_PR_RAILS_UPPER, pins, UTL::VI.GetRailVmax(pins));
	}
	if (PropertyExists(VI_GDT_PR_RAILS_LOWER))
	{
		//	printf( "    VI_GDT_PR_RAILS_LOWER exists <%d>\n", VI_GDT_PR_RAILS_LOWER);

		SetPropertyValueFloatM1D (VI_GDT_PR_RAILS_LOWER, pins, UTL::VI.GetRailVmin(pins));
	}
	if (PropertyExists(VI_GDT_PR_RAILS_AUTO_ENABLED))
	{
		SetPropertyValueBoolM1D (VI_GDT_PR_RAILS_AUTO_ENABLED, pins, UTL::VI.GetAutoRailsState(pins));
	}

	//	waveform
	//
	//if (PropertyExists(VI_GDT_PR_WAVEFORM_NAME))
	//{
		//	printf( "    VI_GDT_PR_WAVEFORM_NAME exists <%d>\n", VI_GDT_PR_RAILS_LOWER);

		//SetPropertyValueStringS (VI_GDT_PR_WAVEFORM_NAME, pins, UTL::VI.GetWaveformName(pins));
	//}
	//if (PropertyExists(VI_GDT_PR_WAVEFORM_SAMPLES))
	//{
		//	printf( "    VI_GDT_PR_WAVEFORM_SAMPLES exists <%d>\n", VI_GDT_PR_RAILS_LOWER);

		//SetPropertyValueUnsignedS (VI_GDT_PR_WAVEFORM_SAMPLES, pins, UTL::VI.GetWaveformSamples(GetPropertyValueUnsignedS( VI_GDT_PR_WAVEFORM_NAME, pins )));
	//}
	//if (PropertyExists(VI_GDT_PR_WAVEFORM_STATUS))
	//{
		//	printf( "    VI_GDT_PR_WAVEFORM_STATUS exists <%d>\n", VI_GDT_PR_RAILS_LOWER);

		//SetPropertyValueUnsignedS (VI_GDT_PR_WAVEFORM_STATUS, pins, UTL::VI.GetWaveformType(GetPropertyValueUnsignedS( VI_GDT_PR_WAVEFORM_NAME, pins )));
	//}

	//	measure
	//

	if (PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE))
	{
		//	SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins, UTL::VI.GetInvalidMeasureValue(pins));
	}
	if (PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE))
	{
		IntM1D	measType = UTL::VI.GetMeasureType( pins );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int pIdx = 0; pIdx < npins; pIdx++)
			{
				IntS 	currMeasType = measType[ *siter ][ pIdx ];
				SetPropertyValueStringS (VI_GDT_PR_LAST_MEASURE_TYPE, pIdx, *siter, measureTypes[ currMeasType ] );
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
	{
		IntM1D measType = GetPropertyValueIntM1D (VI_GDT_PR_MEASURE_TYPE, pins);
		if (measType < 1)
			SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_TYPE, pins, UTL::VI.GetMeasureType(pins) );

		measType = UTL::VI.GetMeasureType( pins );

#if 0
		IO.Print( IO.Stdout, "\t Evaluate VI_GDT_PR_MEASURE_TYPE :\n" );
		std::cout << "\t\t     measType : " <<    measType << std::endl;
#endif

		for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
		{
			for( int pIdx = 0; pIdx < npins; pIdx++ )
			{
				switch ( measType[ *siter ][ pIdx ] )
				{
					case	VI_MEASURE_V 		:
					case	VI_MEASURE_VDIFF 	:
					case	VI_MEASURE_MS_HS 	:
					case	VI_MEASURE_MS_LS 	:
					case	VI_MEASURE_MS_DIFF 	:
					case	VI_MEASURE_GROUND 	:
					case	VI_MEASURE_THEVENIN :
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_VRELAY,  pIdx, *siter, CONNECT_ON );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_IRELAY,  pIdx, *siter, CONNECT_OFF );
						break;
					case	VI_MEASURE_I 	:
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_VRELAY,  pIdx, *siter, CONNECT_OFF );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_IRELAY,  pIdx, *siter, CONNECT_ON );
						break;
					case	VI_MEASURE_V_I 	:
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_VRELAY,  pIdx, *siter, CONNECT_ON );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_IRELAY,  pIdx, *siter, CONNECT_ON );
						break;
					default :
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_VRELAY,  pIdx, *siter, CONNECT_OFF );
						SetPropertyValueBoolS ( VI_GDT_PR_MEASURE_IRELAY,  pIdx, *siter, CONNECT_OFF );
						break;
				}
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_MODE))
	{
		SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_MODE, pins, UTL::VI.GetMeasureMode(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_METHOD))			//	serial or parallel
	{
		IntM1D  measMethod( npins );

		measMethod =  UTL::VI.GetMeasureMethod();
		SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_METHOD, pins, measMethod );
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_VRANGE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_VRANGE, pins, UTL::VI.GetMeasureVRange(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_IRANGE))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_IRANGE, pins, UTL::VI.GetMeasureIRange(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES))
	{
		SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_SAMPLES, pins, UTL::VI.GetMeasureSamples(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_AVERAGE_COUNT))
		SetPropertyValueUnsignedM1D(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pins, VI.GetSamplesAverageCount(pins));
	if (PropertyExists(VI_GDT_PR_MEASURE_DELAY))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_DELAY, pins, UTL::VI.GetMeasureDelay(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_FILTER_TYPE))
	{
		SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_FILTER_TYPE, pins, UTL::VI.GetMeasureFilterType(pins));
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_FILTER_FREQ))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_FILTER_FREQ, pins, UTL::VI.GetMeasureFilterFrequency(pins));
	}
	
	if (PropertyExists( VI_GDT_PR_MEASURE_COUNT))
	{
		UnsignedM1D	count;
		UTL::VI.ReadMeasureCount(pins, count, (UnsignedM1D)UTL_VOID);
		SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_COUNT, pins, count );
	}

  // Transient Detect
  //
  if (PropertyExists( VI_GDT_PR_TRANSIENT_ENABLED))
  {
    SetPropertyValueBoolM1D ( VI_GDT_PR_TRANSIENT_ENABLED, pins, UTL::VI.GetTransientEnable(pins) );
  }
  if (PropertyExists( VI_GDT_PR_TRANSIENT_TYPE))  // V / I
  {
    SetPropertyValueIntM1D ( VI_GDT_PR_TRANSIENT_TYPE, pins, UTL::VI.GetTransientType(pins) );
  }
  if (PropertyExists( VI_GDT_PR_TRANSIENT_MODE))  // Hi / Lo / Both / None
  {
    SetPropertyValueIntM1D ( VI_GDT_PR_TRANSIENT_MODE, pins, UTL::VI.GetTransientMode(pins) );
  }
  if (PropertyExists( VI_GDT_PR_TRANSIENT_HILIMIT))
  {
    SetPropertyValueFloatM1D ( VI_GDT_PR_TRANSIENT_HILIMIT, pins, UTL::VI.GetTransientHighLimit(pins) );
  }
  if (PropertyExists( VI_GDT_PR_TRANSIENT_LOLIMIT))
  {
    SetPropertyValueFloatM1D ( VI_GDT_PR_TRANSIENT_LOLIMIT, pins, UTL::VI.GetTransientLowLimit(pins) );
  }

#if 0
	//	compensation
	//
	if (PropertyExists(VI_GDT_PR_COMP_BW_T1) && PropertyExists(VI_GDT_PR_COMP_BW_T2) && PropertyExists(VI_GDT_PR_COMP_BW_GAIN))
	{
		//	printf( "    VI_GDT_PR_COMP_BW_T1_T2_GAIN exists <%d, %d, %d>\n", VI_GDT_PR_COMP_BW_T1, VI_GDT_PR_COMP_BW_T2, VI_GDT_PR_COMP_BW_GAIN);

		FloatM1D	T1;
		FloatM1D	T2;
		FloatM1D	LoopGain;

		UTL::VI.GetBandwidthFactors(pins, T1, T2, LoopGain);

		SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_T1,	  pins, T1 );
		SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_T2,	  pins, T2 );
		SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_GAIN, pins, LoopGain );
	}
#endif

	if (PropertyExists(VI_GDT_PR_COMP_AMMETER))
	{
		//	printf( "    VI_GDT_PR_COMP_AMMETER exists <%d>\n", VI_GDT_PR_COMP_AMMETER);

		SetPropertyValueBoolM1D (VI_GDT_PR_COMP_AMMETER, pins, UTL::VI.GetAmmeterCompensationState(pins));
	}

#if 0
	//	configuration
	//
	if (PropertyExists(VI_GDT_PR_CONFIG_MODE))
	{
		//	printf( "    VI_GDT_PR_CONFIG_MODE exists <%d>\n", VI_GDT_PR_CONFIG_MODE);

		SetPropertyValueIntM1D (VI_GDT_PR_CONFIG_MODE, pins, UTL::VI.GetConfigMode(pins));
	}
	if (PropertyExists(VI_GDT_PR_CONFIG_MAXV))
	{
		//	printf( "    VI_GDT_PR_CONFIG_MAXV exists <%d>\n", VI_GDT_PR_CONFIG_MAXV);

		SetPropertyValueFloatM1D (VI_GDT_PR_CONFIG_MAXV, pins, UTL::VI.GetConfigV(pins));
	}
	if (PropertyExists(VI_GDT_PR_CONFIG_MAXI))
	{
		//	printf( "    VI_GDT_PR_CONFIG_MAXI exists <%d>\n", VI_GDT_PR_CONFIG_MAXI);

		SetPropertyValueFloatM1D (VI_GDT_PR_CONFIG_MAXI, pins, UTL::VI.GetConfigI(pins));
	}


	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
	{
		for (int pIdx = 0; pIdx < pins.GetNumPins(); pIdx++)
		{

			//	SetPropertyEditable (VI_GDT_PR_CONFIG_MODE, pIdx, *siter, true);

		}
	}
#endif

	//	miscellaneous
	//
	if (PropertyExists(VI_GDT_PR_SOURCE))
	{
		SetPropertyValueIntM1D (VI_GDT_PR_SOURCE, pins, UTL::VI.GetSource(pins));
	}
	if (PropertyExists(VI_GDT_PR_ACCURACY))
	{
		SetPropertyValueIntM1D (VI_GDT_PR_ACCURACY, pins, UTL::VI.GetAccuracy(pins));
	}
	if (PropertyExists(VI_GDT_PR_CHARGE_WAIT_THRESHOLD))
	{
		SetPropertyValueFloatM1D (VI_GDT_PR_CHARGE_WAIT_THRESHOLD, pins, UTL::VI.GetChargeWaitThreshold(pins));
	}
	if (PropertyExists(VI_GDT_PR_DUTY_CYCLE_CREDIT))
	{
		if ( ! MeasurementInProgress() )
		{
			SetPropertyValueFloatM1D (VI_GDT_PR_DUTY_CYCLE_CREDIT, pins, UTL::VI.ReadDutyCycleCredit(pins));
		}
	}
	if (PropertyExists(VI_GDT_PR_TIMEOUT))
	{
		FloatM1D tmo( npins, (float)(UTL_VI::GetTimeout()) );
		SetPropertyValueFloatM1D (VI_GDT_PR_TIMEOUT, pins, tmo );
	}
	if (PropertyExists(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE))
		SetPropertyValueFloatM1D(VI_GDT_PR_OUTPUT_RESISTANCE_VALUE, pins, VI.ReadOutputResistance(pins));

	// Waveform properties
	GetWaveformProperties(pins);
	
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
}

//-------------------------------------------------------------------------------------------------
// Gets properties related to waveforms
//-------------------------------------------------------------------------------------------------
void UTL_VI_GDT_Instrument::GetWaveformProperties(const PinML& pins)
{
    // Return immediately if waveforms don't need to be processed
    if (PropertyExists(VI_GDT_PR_WAVEFORM_NAME)) {

        UTL_CONST_WAVEFORM_MAP_ITERATOR waveformIter;

        // Build an array of all waveform names for these pins and load this array into the corresponding GDT control
        int i = 0;
        int numWaveforms = viWaveformManager->GetWaveformCount();
        StringS1D waveformNames(numWaveforms);
        UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(viWaveformManager->GetFirstWaveform(waveformIter));
        while (waveform)
        {
            const char* waveformName = waveform->GetName();
            waveformNames[i] = waveformName;
            waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(viWaveformManager->GetNextWaveform(waveformIter));
            i++;
        }

        // Load the array of waveform names into the GDT control
        LoadEnums(VI_GDT_PR_WAVEFORM_NAME, waveformNames);

        // Check wether selected waveform still exist, remove its name, if it is deleted
        int npins = pins.GetNumPins();
        for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
            for( int pIdx = 0; pIdx < npins; pIdx++ )
            {
                StringS const waveformName(GetPropertyValueStringS ( VI_GDT_PR_WAVEFORM_NAME, pins[ pIdx ]));
                UTL_WAVEFORM* waveform = viWaveformManager->FindWaveform(waveformName);
                if (!waveform)
                {
                    SetPropertyValueStringS ( VI_GDT_PR_WAVEFORM_NAME, pIdx, *siter, NULL);
                }
            }
        }
    }

    /*
    if (PropertyExists(VI_GDT_PR_WAVEFORM_STATUS))
    {
        //	printf( "    VI_GDT_PR_WAVEFORM_STATUS exists <%d>\n", VI_GDT_PR_RAILS_LOWER);

        SetPropertyValueUnsignedS (VI_GDT_PR_WAVEFORM_STATUS, pins, UTL::VI.GetWaveformType(GetPropertyValueUnsignedS( VI_GDT_PR_WAVEFORM_NAME, pins )));
    }
    */
}

//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.
//
void UTL_VI_GDT_Instrument::CheckProperties (const PinM& pin)
{

	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties
	// accordingly.
	// If a property does not exist for the given pin
	// PropertyHasNewValue should return false.

//SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	const char* strTiedPin = "";
	bool bPinType;
	bool bTiedPinType;
	int iPinIdx;
	int iTiedPinIdx;

	bool bSetTied = GetTiedPin( pin.GetName(), strTiedPin, bPinType, bTiedPinType );
	iPinIdx = GetPinIdx(pin.GetName());
	iTiedPinIdx = GetPinIdx(strTiedPin);

	if (PropertyExists (VI_SERDES_GDT_PR_P_OR_N))
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			SetPropertyValueBoolS (VI_SERDES_GDT_PR_P_OR_N, iPinIdx, *siter, !bPinType );
		}
	}

	if (PropertyExists(VI_SERDES_GDT_PR_VREF) && PropertyHasNewValue(VI_SERDES_GDT_PR_VREF, pin) )
	{
		FloatS	f_Vref =	GetPropertyValueFloatS (VI_SERDES_GDT_PR_VREF, pin);
		
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if(viSerdesVref[*siter][iPinIdx] != (double)f_Vref)
			{
				viSerdesVref[*siter][iPinIdx] = f_Vref;
				SetPropertyValueFloatS (VI_SERDES_GDT_PR_VREF, iPinIdx, *siter, f_Vref);
				if(bSetTied)
				{
					viSerdesVref[*siter][iTiedPinIdx] = f_Vref;
					SetPropertyValueFloatS (VI_SERDES_GDT_PR_VREF, iTiedPinIdx, *siter, f_Vref);
				}
			}
		}
	}

	if (PropertyExists(VI_SERDES_GDT_PR_VCOM) && PropertyHasNewValue(VI_SERDES_GDT_PR_VCOM, pin) )
	{
		FloatS	f_Vcom =	GetPropertyValueFloatS (VI_SERDES_GDT_PR_VCOM, pin);
		
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if(viSerdesVcom[*siter][iPinIdx] != (double)f_Vcom)
			{
				viSerdesVcom[*siter][iPinIdx] = f_Vcom;
				SetPropertyValueFloatS (VI_SERDES_GDT_PR_VCOM, iPinIdx, *siter, f_Vcom);
				if(bSetTied)
				{
					viSerdesVcom[*siter][iTiedPinIdx] = f_Vcom;
					SetPropertyValueFloatS (VI_SERDES_GDT_PR_VCOM, iTiedPinIdx, *siter, f_Vcom);
				}
			}
		}
	}
	
	if (PropertyExists(VI_SERDES_GDT_PR_FORCE_TYPE) && PropertyHasNewValue (VI_SERDES_GDT_PR_FORCE_TYPE, pin))
	{
		VI_FORCE_TYPE uForceType =	(VI_FORCE_TYPE)GetPropertyValueIntS (VI_SERDES_GDT_PR_FORCE_TYPE, pin);
		
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if(viSerdesForceType[*siter][iPinIdx] != (int)uForceType)
			{
				viSerdesForceType[*siter][iPinIdx] = uForceType;
				SetPropertyValueIntS (VI_SERDES_GDT_PR_FORCE_TYPE, iPinIdx, *siter, uForceType );
				if(bSetTied)
				{
					viSerdesForceType[*siter][iTiedPinIdx] = uForceType;
					SetPropertyValueIntS (VI_SERDES_GDT_PR_FORCE_TYPE, iTiedPinIdx, *siter, uForceType );
				}
			}
		}
	}

//END of SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#if 0
	printf( "\n *****     Calling GDT CheckProperties() : Pin = " );
	pin.Print();
#endif

	//	force
	//
#if 0
	if ( PropertyHasNewValue( VI_GDT_PR_FORCE_TYPE, pin ) )
	{
		//	printf ( "     VI_GDT_PR_FORCE_TYPE : %d\n",  GetPropertyValueIntS (VI_GDT_PR_FORCE_TYPE, pin) );

		if ( GetPropertyValueIntS (VI_GDT_PR_FORCE_TYPE, pin) == VI_FORCE_V )
		{
			SetPropertyValueBoolM (VI_GDT_PR_VFORCE_RELAY,	   pin, 1 );
			SetPropertyValueBoolM (VI_GDT_PR_VCLAMP_MIN_RELAY, pin, 1 );
			SetPropertyValueBoolM (VI_GDT_PR_VCLAMP_MAX_RELAY, pin, 1 );
			SetPropertyValueBoolM (VI_GDT_PR_IFORCE_RELAY,     pin, 0 );
			SetPropertyValueBoolM (VI_GDT_PR_ICLAMP_MIN_RELAY, pin, 0 );
			SetPropertyValueBoolM (VI_GDT_PR_ICLAMP_MAX_RELAY, pin, 0 );
		}
		else
		{
			SetPropertyValueBoolM (VI_GDT_PR_VFORCE_RELAY,	   pin, 0 );
			SetPropertyValueBoolM (VI_GDT_PR_VCLAMP_MIN_RELAY, pin, 0 );
			SetPropertyValueBoolM (VI_GDT_PR_VCLAMP_MAX_RELAY, pin, 0 );
			SetPropertyValueBoolM (VI_GDT_PR_IFORCE_RELAY,     pin, 1 );
			SetPropertyValueBoolM (VI_GDT_PR_ICLAMP_MIN_RELAY, pin, 1 );
			SetPropertyValueBoolM (VI_GDT_PR_ICLAMP_MAX_RELAY, pin, 1 );
		}
	}
#endif

	//	connection
	//
#if 0
	if ( PropertyHasNewValue( VI_GDT_PR_CONNECT_PATH, pin ) )
	{
		//	printf ( "     VI_GDT_PR_CONNECT_PATH : %d\n",  GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH, pin) );

		switch ( GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH, pin) )
		{
			case VI_TO_DUT :
			{
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pin, 1 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pin, 0 );
				SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,	pin, 0 );
				break;
			}
			case VI_TO_ABUS :
			{
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pin, 1 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pin, 0 );
				SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,	pin, 0 );
				break;
			}
			case VI_LOOPBACK :
			{
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pin, 1 );
				SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,	pin, 0 );
				break;
			}
			case VI_DISCONNECTED :
			default :
			{
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,	pin, 0 );
				SetPropertyValueBoolM (VI_GDT_PR_CONNECT_LOOPBACK_RELAY,	pin, 0 );
				SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,	pin, 0 );
				break;
			}
		}
	}
#endif
}


//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be
// used for syntax generation, hence the use of the macro.
//

//	for now, make UTL_GDT_SYNTAX a no op until actual implementation gets done
//
#define		UTL_GDT_SYNTAX0( func ) 				func(  )
#define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
#define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )


void UTL_VI_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding
	// properties exist and if any of them have new values, call the
	// statement.
	//
	// Do the same for enums, getting the value as integer.
	//

#if 0
	printf( "\n *****     Calling GDT ApplyProperties() : Pin  = " );
	pin.Print();

#endif

	//	connect	path and mode
	//
	if ( PropertyExists (VI_GDT_PR_CONNECT_PATH) && PropertyExists (VI_GDT_PR_CONNECT_MODE_HS) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CONNECT_PATH, 	 pin) ||
			 PropertyHasNewValue (VI_GDT_PR_CONNECT_MODE_HS, pin) )
		{
#if 0
			IntS	path   =	GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH,	 pin);
			IntS	modeHS =	GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_HS, pin);

			printf ( "\n  Path    : %d", path.GetScalarValue() );
			printf ( "\t  Mode HS : %d", modeHS.GetScalarValue() );
#endif

			if ( GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH,	 pin) == VI_DISCONNECTED )
			{
				UTL_GDT_SYNTAX1 (UTL::VI.Disconnect, pin );
			}
			else
			{
				UTL_GDT_SYNTAX3 (UTL::VI.Connect, pin,
					(UTL::VI_CONNECT_PATH)GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH,    pin),
					(UTL::VI_CONNECT_MODE)GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_HS, pin) );
			}
		}
	}

	//	connect	ms mode
	//
	if ( PropertyExists (VI_GDT_PR_CONNECT_MODE_MS) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CONNECT_MODE_MS, pin) )
		{
#if 0
			IntS	modeMS =	GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_MS, pin);
			printf ( "\t  MS Mode : %d", modeMS.GetScalarValue() );
#endif
			UTL_GDT_SYNTAX2 (UTL::VI.ConnectMS, pin, (UTL::VI_CONNECT_MS_MODE)GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_MS, pin) );
		}
	}

	//	connect	ms state
	//
	if ( PropertyExists (VI_GDT_PR_CONNECT_STATE_MS) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CONNECT_STATE_MS, pin) )
		{
			BoolS	stateMS =	GetPropertyValueBoolS (VI_GDT_PR_CONNECT_STATE_MS, pin);
			if ( stateMS )
			{
				UTL_GDT_SYNTAX1( UTL::VI.ConnectMS, pin );
			}
			else
			{
				UTL_GDT_SYNTAX1( UTL::VI.DisconnectMS, pin );
			}
		}
	}

	if ( PropertyExists (VI_GDT_PR_GUARD_DISCONNECT_MODE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_GUARD_DISCONNECT_MODE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetGuardDisconnectMode, pin, (UTL::VI_GUARD_MODE)GetPropertyValueIntS (VI_GDT_PR_GUARD_DISCONNECT_MODE, pin));
		}
	}

	//	connect	dz mode
	//
	if ( PropertyExists (VI_GDT_PR_CONNECT_MODE_LS) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CONNECT_MODE_LS, pin) )
		{
#if 0
			IntS	modeLS =	GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_LS, pin);

			printf ( "\t  DZ Mode : %d", modeLS.GetScalarValue() );
#endif

			UTL_GDT_SYNTAX2 (UTL::VI.ConnectDZ, pin, (UTL::VI_CONNECT_MODE)GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_LS, pin) );
		}
	}

	//	force
	//
//SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
	UnsignedS	fType1;

	const char* strTiedPin = "";
	bool bPinType;
	bool bTiedPinType;
	int iPinIdx;
	int iTiedPinIdx;
	bool bForceChanged=false;

	bool bSetTied = GetTiedPin( pin.GetName(), strTiedPin, bPinType, bTiedPinType );
	iPinIdx = GetPinIdx(pin.GetName());
	iTiedPinIdx = GetPinIdx(strTiedPin);

	PinM pinTied;
    if(*strTiedPin != '\0')
        pinTied = strTiedPin;

	//	connect	path and mode
	//
	if ( PropertyExists (VI_SERDES_GDT_PR_PPMU_CONNECT) && PropertyExists (VI_GDT_PR_CONNECT_MODE_HS) )
	{
		if ( PropertyHasNewValue (VI_SERDES_GDT_PR_PPMU_CONNECT, 	 pin) ||
				PropertyHasNewValue (VI_GDT_PR_CONNECT_MODE_HS, pin) )
		{

			if ( GetPropertyValueIntS (VI_SERDES_GDT_PR_PPMU_CONNECT,	 pin) == VI_DISCONNECTED )
			{
				UTL_GDT_SYNTAX1 (UTL::VI.Disconnect, pin );
			}
			else
			{
				UTL_GDT_SYNTAX3 (UTL::VI.Connect, pin,
								 (UTL::VI_CONNECT_PATH)GetPropertyValueIntS (VI_SERDES_GDT_PR_PPMU_CONNECT,    pin),
								 (UTL::VI_CONNECT_MODE)GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE_HS, pin) );
			}
		}
	}
	
	//HSIO VCOM
	if (PropertyExists (VI_SERDES_GDT_PR_VCOM) && PropertyExists (VI_SERDES_GDT_PR_VCOM) )
	{
		//FloatS	f_Vcom =	GetPropertyValueFloatS (VI_SERDES_GDT_PR_VCOM, pin);
		FloatM1D	f_Vcom(1, GetPropertyValueFloatS (VI_SERDES_GDT_PR_VCOM, pin));
		
		UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
		if(serdesPM)
		{
			utl_IPinML ipin = UTL_GetInternalPinML(pin);
			
			serdesPM->WriteProperty(UTL_SERDES_PR_VCOM, ipin, f_Vcom );
		}
	}
	
	//HSIO VREF
	if (PropertyExists (VI_SERDES_GDT_PR_VREF) && PropertyExists (VI_SERDES_GDT_PR_VREF) )
	{
		//FloatS	f_Vref =	GetPropertyValueFloatS (VI_SERDES_GDT_PR_VREF, pin);
		FloatM1D	f_Vref(1, GetPropertyValueFloatS (VI_SERDES_GDT_PR_VREF, pin));
		
		UTL_PROPERTY_MANAGER *serdesPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
		if(serdesPM)
		{
			utl_IPinML ipin = UTL_GetInternalPinML(pin);
			
			serdesPM->WriteProperty(UTL_SERDES_PR_VREF, ipin, f_Vref );
		}
	}
	
	if (PropertyExists(VI_SERDES_GDT_PR_FORCE_TYPE))
	{
		fType1 =	GetPropertyValueIntS (VI_SERDES_GDT_PR_FORCE_TYPE, pin);
	}
	if (PropertyExists(VI_SERDES_GDT_PR_FORCE_TYPE) && PropertyHasNewValue (VI_SERDES_GDT_PR_FORCE_TYPE, pin))
	{
		UnsignedS	fType =	GetPropertyValueIntS (VI_SERDES_GDT_PR_FORCE_TYPE, pin);
		
		switch( fType )
		{
			case	VI_FORCE_V :
			{
				FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE, pin);
				FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE_RANGE, pin);
		
				UTL_GDT_SYNTAX3 (UTL::VI.ForceV, pin, value, range );
				
				if(bSetTied)
				{
					value =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE, pinTied);
					range =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE_RANGE, pinTied);
					
					UTL_GDT_SYNTAX3 (UTL::VI.ForceV, pinTied, value, range );
				}
				break;
			}
			case	VI_FORCE_I :
			{
				FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE, pin);
				FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE_RANGE, pin);
		
				UTL_GDT_SYNTAX3 (UTL::VI.ForceI, pin, value, range );
				
				if(bSetTied)
				{
					value =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE, pinTied);
					range =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE_RANGE, pinTied);
					
					UTL_GDT_SYNTAX3 (UTL::VI.ForceI, pinTied, value, range );
				}
				break;
			}
		}
	}
	
//END of SERDES SUPPORT %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


//
	if (PropertyExists(VI_GDT_PR_FORCE_TYPE) && PropertyHasNewValue (VI_GDT_PR_FORCE_TYPE, pin))
	{
		UnsignedS	fType =	GetPropertyValueIntS (VI_GDT_PR_FORCE_TYPE, pin);

		switch( fType )
		{
			case	VI_FORCE_V :
			{
				FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE, pin);
				FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE_RANGE, pin);

				UTL_GDT_SYNTAX3 (UTL::VI.ForceV, pin, value, range );
				break;
			}
			case	VI_FORCE_I :
			{
				FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE, pin);
				FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE_RANGE, pin);

				UTL_GDT_SYNTAX3 (UTL::VI.ForceI, pin, value, range );
				break;
			}
		}
	}
	if ( PropertyExists (VI_GDT_PR_VFORCE) && PropertyExists (VI_GDT_PR_VFORCE_RANGE) )
	{
		if (PropertyHasNewValue (VI_GDT_PR_VFORCE, pin) || PropertyHasNewValue (VI_GDT_PR_VFORCE_RANGE, pin))
		{
			FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE, pin);
			FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_VFORCE_RANGE, pin);

			UTL_GDT_SYNTAX3 (UTL::VI.ForceV, pin, value, range );
		}
	}
	if ( PropertyExists (VI_GDT_PR_IFORCE) && PropertyExists (VI_GDT_PR_IFORCE_RANGE) )
	{
		if (PropertyHasNewValue (VI_GDT_PR_IFORCE, pin) || PropertyHasNewValue (VI_GDT_PR_IFORCE_RANGE, pin))
		{
			FloatS	value =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE, pin);
			FloatS	range =	GetPropertyValueFloatS (VI_GDT_PR_IFORCE_RANGE, pin);

			UTL_GDT_SYNTAX3 (UTL::VI.ForceI, pin, value, range );
		}
	}

	//	clamps
	//
	if ( PropertyExists (VI_GDT_PR_VCLAMP_MAX) && PropertyExists (VI_GDT_PR_VCLAMP_MIN) )
	{
		if (PropertyHasNewValue (VI_GDT_PR_VCLAMP_MAX, pin) || PropertyHasNewValue (VI_GDT_PR_VCLAMP_MIN, pin))
		{
			FloatS	maxClamp =	GetPropertyValueFloatS (VI_GDT_PR_VCLAMP_MAX, pin);
			FloatS	minClamp =	GetPropertyValueFloatS (VI_GDT_PR_VCLAMP_MIN, pin);

			UTL_GDT_SYNTAX3 (UTL::VI.SetClampsV, pin, maxClamp, minClamp );
		}
	}
	if ( PropertyExists (VI_GDT_PR_ICLAMP_MAX) && PropertyExists (VI_GDT_PR_ICLAMP_MIN) )
	{
		if (PropertyHasNewValue (VI_GDT_PR_ICLAMP_MAX, pin) || PropertyHasNewValue (VI_GDT_PR_ICLAMP_MIN, pin))
		{
			FloatS	maxClamp =	GetPropertyValueFloatS (VI_GDT_PR_ICLAMP_MAX, pin);
			FloatS	minClamp =	GetPropertyValueFloatS (VI_GDT_PR_ICLAMP_MIN, pin);

			UTL_GDT_SYNTAX3 (UTL::VI.SetClampsI, pin, maxClamp, minClamp );
		}
	}

	if ( PropertyExists (VI_GDT_PR_SWITCH_MODE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_SWITCH_MODE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetSwitchMode, pin, (UTL::VI_SWITCH_MODE)GetPropertyValueIntS (VI_GDT_PR_SWITCH_MODE, pin));
		}
	}

	if ( PropertyExists (VI_GDT_PR_GATE_STATE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_GATE_STATE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.Gate, pin, (UTL::VI_GATE_STATE)GetPropertyValueIntS (VI_GDT_PR_GATE_STATE, pin));
		}
	}
	if ( PropertyExists (VI_GDT_PR_GATE_MODE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_GATE_MODE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetGateMode, pin, (UTL::VI_GATE_MODE)GetPropertyValueIntS (VI_GDT_PR_GATE_MODE, pin));
		}
	}
	if ( PropertyExists (VI_GDT_PR_GATE_TIME) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_GATE_TIME, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetGateTime, pin, GetPropertyValueFloatS (VI_GDT_PR_GATE_TIME, pin));
		}
	}

	//	triggers
	//
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_START_STATE) && PropertyExists (VI_GDT_PR_SRC_TRIG_START_SYNCREF) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_START_STATE, pin) || PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin) )
		{
			ConnectStateS	connect = (ConnectStateS)GetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_START_STATE, pin);
			StringS	syncRef = GetPropertyValueStringS (VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin);

//	#define DEBUGGING
#ifdef DEBUGGING
			cout << "     Source Trig Start : conn " <<  connect << " : length " << syncRef.Length() << "\n";
#endif

			if ( (connect == CONNECT_OFF) || (syncRef.Length() < 1) )
			{
#ifdef DEBUGGING
				printf( "\t\tDisconnect Source VI_TRIGGER_START\n" );
#endif

				UTL_GDT_SYNTAX2 (UTL::VI.DisconnectSourceTrigger, pin, VI_TRIGGER_START );
			}
			else
			{
#ifdef DEBUGGING
				printf( "\t\tConnect Source VI_TRIGGER_START\n" );
				cout << "\t\tSyncRef : " << syncRef << "\n";
#endif

//				UTL_GDT_SYNTAX3 (UTL::VI.ConnectMeasureTrigger, pin, VI_TRIGGER_START, syncRef );
				UTL_GDT_SYNTAX3 (UTL::VI.ConnectSourceTrigger, pin, VI_TRIGGER_START, syncRef );
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_STEP_STATE) && PropertyExists (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) || PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin) )
		{
			ConnectStateS	connect = (ConnectStateS)GetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_STEP_STATE, pin);
			StringS	syncRef = GetPropertyValueStringS (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin);

#ifdef DEBUGGING
			cout << "     Source Trig Step : conn " <<  connect << " : length " << syncRef.Length() << "\n";
#endif

			if ( (connect == CONNECT_OFF) || (syncRef.Length() < 1) )
			{
#ifdef DEBUGGING
				printf( "\t\tDisconnect Source VI_TRIGGER_STEP\n" );
#endif

				UTL_GDT_SYNTAX2 (UTL::VI.DisconnectSourceTrigger, pin, VI_TRIGGER_STEP );
			}
			else
			{
#ifdef DEBUGGING
				printf( "\t\tConnect Source VI_TRIGGER_STEP\n" );
				cout << "\t\tSyncRef : " << syncRef << "\n";
#endif

				UTL_GDT_SYNTAX3 (UTL::VI.ConnectSourceTrigger, pin, VI_TRIGGER_STEP, syncRef );
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_SRC_TRIG_GATE_STATE) && PropertyExists (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_GATE_STATE, pin) || PropertyHasNewValue (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF, pin) )
		{
			ConnectStateS	connect = (ConnectStateS)GetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_GATE_STATE, pin);
			StringS	syncRef = GetPropertyValueStringS (VI_GDT_PR_SRC_TRIG_GATE_SYNCREF, pin);

#ifdef DEBUGGING
			cout << "     Source Trig Gate : conn " <<  connect << " : length " << syncRef.Length() << "\n";
#endif

			if ( (connect == CONNECT_OFF) || (syncRef.Length() < 1) )
			{
#ifdef DEBUGGING
				printf( "\t\tDisconnect Source VI_TRIGGER_GATE\n" );
#endif

				UTL_GDT_SYNTAX2 (UTL::VI.DisconnectMeasureTrigger, pin, VI_TRIGGER_GATE );
			}
			else
			{
#ifdef DEBUGGING
				printf( "\t\tConnect Source VI_TRIGGER_GATE\n" );
				cout << "\t\tSyncRef : " << syncRef << "\n";
#endif

				UTL_GDT_SYNTAX3 (UTL::VI.ConnectMeasureTrigger, pin, VI_TRIGGER_GATE, syncRef );
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_START_STATE) && PropertyExists (VI_GDT_PR_MEAS_TRIG_START_SYNCREF) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEAS_TRIG_START_STATE, pin) || PropertyHasNewValue (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin) )
		{
			ConnectStateS	connect = (ConnectStateS)GetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_START_STATE, pin);
			StringS	syncRef = GetPropertyValueStringS (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin);

#ifdef DEBUGGING
			cout << "     Measure Trig Start : conn " <<  connect << " : length " << syncRef.Length() << "\n";
#endif

			if ( (connect == CONNECT_OFF) || (syncRef.Length() < 1) )
			{
#ifdef DEBUGGING
				printf( "\t\tDisconnect Measure VI_TRIGGER_START\n" );
#endif

				UTL_GDT_SYNTAX2 (UTL::VI.DisconnectMeasureTrigger, pin, VI_TRIGGER_START );
			}
			else
			{
#ifdef DEBUGGING
				printf( "\t\tConnect Measure VI_TRIGGER_START\n" );
				cout << "\t\tSyncRef : " << syncRef << "\n";
#endif

				UTL_GDT_SYNTAX3 (UTL::VI.ConnectMeasureTrigger, pin, VI_TRIGGER_START, syncRef );
			}
		}
	}
	if (PropertyExists (VI_GDT_PR_MEAS_TRIG_STEP_STATE) && PropertyExists (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) || PropertyHasNewValue (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin) )
		{
			ConnectStateS	connect = (ConnectStateS)GetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin);
			StringS	syncRef = GetPropertyValueStringS (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin);

#ifdef DEBUGGING
			cout << "     Measure Trig Step : conn " <<  connect << " : length " << syncRef.Length() << "\n";
#endif

			if ( (connect == CONNECT_OFF) || (syncRef.Length() < 1) )
			{
#ifdef DEBUGGING
				printf( "\t\tDisconnect Measure VI_TRIGGER_STEP\n" );
#endif

				UTL_GDT_SYNTAX2 (UTL::VI.DisconnectMeasureTrigger, pin, VI_TRIGGER_STEP );
			}
			else
			{
#ifdef DEBUGGING
				printf( "\t\tConnect Measure VI_TRIGGER_STEP\n" );
				cout << "\t\tSyncRef : " << syncRef << "\n";
#endif

				UTL_GDT_SYNTAX3 (UTL::VI.ConnectMeasureTrigger, pin, VI_TRIGGER_STEP, syncRef );
			}
		}
	}
	if (PropertyExists(VI_GDT_PR_MEAS_TRIG_DELAY))
		if (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_DELAY, pin))
			UTL_GDT_SYNTAX2(UTL::VI.SetMeasureTriggerDelay, pin, GetPropertyValueFloatS(VI_GDT_PR_MEAS_TRIG_DELAY, pin));

	//	compensation
	//
	if ( PropertyExists (VI_GDT_PR_COMP_BW_FREQ) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_COMP_BW_FREQ, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetBandwidth, pin, GetPropertyValueFloatS (VI_GDT_PR_COMP_BW_FREQ, pin));
		}
	}
	if ( PropertyExists (VI_GDT_PR_COMP_BW_TYPE) ) 
	{
		if ( PropertyExists (VI_GDT_PR_COMP_BW_CLOAD) )
		{
			if ( PropertyHasNewValue (VI_GDT_PR_COMP_BW_TYPE, pin) || PropertyHasNewValue (VI_GDT_PR_COMP_BW_CLOAD, pin))
			{
				UTL_GDT_SYNTAX3 (UTL::VI.SetBandwidthV, pin,
					(UTL::VI_COMPENSATION_TYPE)GetPropertyValueIntS (VI_GDT_PR_COMP_BW_TYPE, pin), GetPropertyValueFloatS (VI_GDT_PR_COMP_BW_CLOAD, pin));
			}
		}
		else
		{
			if ( PropertyHasNewValue (VI_GDT_PR_COMP_BW_TYPE, pin) )
			{
				UTL_GDT_SYNTAX3 (UTL::VI.SetBandwidthV, pin, (UTL::VI_COMPENSATION_TYPE)GetPropertyValueIntS (VI_GDT_PR_COMP_BW_TYPE, pin), 0.0 );
			}
		}

	}
	if ( PropertyExists (VI_GDT_PR_COMP_BW_T1) && PropertyExists (VI_GDT_PR_COMP_BW_T2) && PropertyExists (VI_GDT_PR_COMP_BW_GAIN) )
	{
		if ( (PropertyHasNewValue (VI_GDT_PR_COMP_BW_T1, pin) )
				|| PropertyHasNewValue (VI_GDT_PR_COMP_BW_T2, pin) || PropertyHasNewValue (VI_GDT_PR_COMP_BW_GAIN, pin))
		{
#if 0
			UTL_GDT_SYNTAX4 (UTL::VI.SetBandwidthFactors, pin,
				GetPropertyValueFloatS (VI_GDT_PR_COMP_BW_T1, pin),
				GetPropertyValueFloatS (VI_GDT_PR_COMP_BW_T2, pin),
				GetPropertyValueFloatS (VI_GDT_PR_COMP_BW_GAIN, pin));
#endif
		}
	}
	if ( PropertyExists (VI_GDT_PR_COMP_AMMETER) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_COMP_AMMETER, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetAmmeterCompensation, pin, GetPropertyValueBoolS (VI_GDT_PR_COMP_AMMETER, pin));
		}
	}

	//	ripple
	//
	if ( PropertyExists (VI_GDT_PR_RIPPLE_PATH) && PropertyExists (VI_GDT_PR_RIPPLE_MODE) )
	{
		if (PropertyHasNewValue (VI_GDT_PR_RIPPLE_PATH, pin) || PropertyHasNewValue (VI_GDT_PR_RIPPLE_MODE, pin) )
		{
			if (GetPropertyValueIntS (VI_GDT_PR_RIPPLE_PATH, pin) == VI_RIPPLE_DISCONNECTED)
				UTL_GDT_SYNTAX1 (UTL::VI.DisconnectRipple, pin );
			else if(GetPropertyValueBoolS (VI_GDT_PR_RIPPLE_MODE, pin))
				UTL_GDT_SYNTAX3 (UTL::VI.ConnectRipple, pin,
						(UTL::VI_RIPPLE_CONNECT_PATH)GetPropertyValueIntS (VI_GDT_PR_RIPPLE_PATH, pin), VI_RIPPLE_INVERTED);
			else
				UTL_GDT_SYNTAX3 (UTL::VI.ConnectRipple, pin,
						(UTL::VI_RIPPLE_CONNECT_PATH)GetPropertyValueIntS (VI_GDT_PR_RIPPLE_PATH, pin), VI_RIPPLE_NONINVERTED);

			(UTL::VI_RIPPLE_MODE)GetPropertyValueBoolS (VI_GDT_PR_RIPPLE_MODE, pin);
		}
	}
	else
	{
		if ( PropertyExists (VI_GDT_PR_RIPPLE_PATH))
		{
			if (PropertyHasNewValue (VI_GDT_PR_RIPPLE_PATH, pin))
			{
				if (GetPropertyValueIntS (VI_GDT_PR_RIPPLE_PATH, pin) == VI_RIPPLE_DISCONNECTED)
					UTL_GDT_SYNTAX1 (UTL::VI.DisconnectRipple, pin );
				else
					UTL_GDT_SYNTAX3 (UTL::VI.ConnectRipple, pin,
							(UTL::VI_RIPPLE_CONNECT_PATH)GetPropertyValueIntS (VI_GDT_PR_RIPPLE_PATH, pin), VI_RIPPLE_NONINVERTED);
			}
		}
	}

	if ( PropertyExists (VI_GDT_PR_RIPPLE_GAIN) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_RIPPLE_GAIN, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetRippleGain, pin, GetPropertyValueFloatS (VI_GDT_PR_RIPPLE_GAIN, pin));
		}
	}

	//	rails
	//
	if ( PropertyExists (VI_GDT_PR_RAILS_AUTO_ENABLED) &&
			PropertyHasNewValue( VI_GDT_PR_RAILS_AUTO_ENABLED, pin ) &&
				GetPropertyValueBoolS (VI_GDT_PR_RAILS_AUTO_ENABLED, pin))
	{
		UTL_GDT_SYNTAX1 (UTL::VI.EnableAutomaticRails, pin);
	}
	else
	{
		if ( PropertyExists (VI_GDT_PR_RAILS_MODE) && PropertyHasNewValue (VI_GDT_PR_RAILS_MODE, pin))
		{
			UTL_GDT_SYNTAX4 (UTL::VI.SetRailsV, pin,
				GetPropertyValueFloatS (VI_GDT_PR_RAILS_UPPER, pin),
				GetPropertyValueFloatS (VI_GDT_PR_RAILS_LOWER, pin),
				(UTL::VI_RAILS_MODE)GetPropertyValueIntS (VI_GDT_PR_RAILS_MODE, pin));
		}
		else if ( PropertyHasNewValue (VI_GDT_PR_RAILS_UPPER, pin) || PropertyHasNewValue (VI_GDT_PR_RAILS_LOWER, pin))
		{
			UTL_GDT_SYNTAX3 (UTL::VI.SetRailsV, pin,
				GetPropertyValueFloatS (VI_GDT_PR_RAILS_UPPER, pin),
				GetPropertyValueFloatS (VI_GDT_PR_RAILS_LOWER, pin));
		}
	}

	//	measure
	//
	if (PropertyExists(VI_GDT_PR_MEASURE_SIMULATED_VALUE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_SIMULATED_VALUE, pin) )
		{
			//	UTL_GDT_SYNTAX2 (UTL::VI.SetInvalidMeasureValue, pin, GetPropertyValueFloatS (VI_GDT_PR_MEASURE_SIMULATED_VALUE, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_METHOD) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_METHOD, pin) )
		{
			UTL_GDT_SYNTAX1 (UTL::VI.SetMeasureMethod, (UTL::MeasureMethodS)GetPropertyValueIntS (VI_GDT_PR_MEASURE_METHOD, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_VRANGE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_VRANGE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetMeasureVRange, pin, GetPropertyValueFloatS (VI_GDT_PR_MEASURE_VRANGE, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_IRANGE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_IRANGE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetMeasureIRange, pin, GetPropertyValueFloatS (VI_GDT_PR_MEASURE_IRANGE, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_SAMPLES, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetMeasureSamples, pin, GetPropertyValueUnsignedS (VI_GDT_PR_MEASURE_SAMPLES, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_MEASURE_AVERAGE_COUNT))
		if (PropertyHasNewValue(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin))
			UTL_GDT_SYNTAX2(VI.SetSamplesAverageCount, pin, GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_AVERAGE_COUNT, pin));
	if (PropertyExists(VI_GDT_PR_MEASURE_DELAY) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_MEASURE_DELAY, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetMeasureDelay, pin, GetPropertyValueFloatS (VI_GDT_PR_MEASURE_DELAY, pin));
		}
	}
	if ( PropertyExists (VI_GDT_PR_MEASURE_FILTER_TYPE) )
	{
		if ( PropertyExists (VI_GDT_PR_MEASURE_FILTER_FREQ) )
		{
			if (PropertyHasNewValue (VI_GDT_PR_MEASURE_FILTER_TYPE, pin) || PropertyHasNewValue (VI_GDT_PR_MEASURE_FILTER_FREQ, pin))
			{
				UTL_GDT_SYNTAX3 (UTL::VI.SetMeasureFilter, pin,
					(UTL::VI_FILTER_TYPE)GetPropertyValueIntS (VI_GDT_PR_MEASURE_FILTER_TYPE, pin),
					GetPropertyValueFloatS (VI_GDT_PR_MEASURE_FILTER_FREQ, pin));
			}
		}
		else if( PropertyHasNewValue (VI_GDT_PR_MEASURE_FILTER_TYPE, pin) )			//	vs1k does not set filter frequency, only filter type
		{
			UTL_GDT_SYNTAX3( UTL::VI.SetMeasureFilter, pin,
				(UTL::VI_FILTER_TYPE)GetPropertyValueIntS (VI_GDT_PR_MEASURE_FILTER_TYPE, pin), 0.0 );
		}
	}

  //  Transient Detection
  //
  if ( PropertyExists ( VI_GDT_PR_TRANSIENT_ENABLED ) && PropertyExists ( VI_GDT_PR_TRANSIENT_TYPE ) &&
      PropertyExists ( VI_GDT_PR_TRANSIENT_MODE ) && PropertyExists ( VI_GDT_PR_TRANSIENT_HILIMIT ) &&
          PropertyExists ( VI_GDT_PR_TRANSIENT_LOLIMIT ) )
  {
    if ( PropertyHasNewValue (VI_GDT_PR_TRANSIENT_TYPE, pin) || PropertyHasNewValue (VI_GDT_PR_TRANSIENT_MODE, pin) ||
      PropertyHasNewValue (VI_GDT_PR_TRANSIENT_HILIMIT, pin) || PropertyHasNewValue (VI_GDT_PR_TRANSIENT_LOLIMIT, pin) )
    {
      UTL_GDT_SYNTAX5 (UTL::VI.SetTransientLimits, pin,
        (UTL::VI_MEASURE_TYPE) GetPropertyValueIntS (VI_GDT_PR_TRANSIENT_TYPE, pin),
        (UTL::VI_TRANSIENT_STATUS) GetPropertyValueIntS (VI_GDT_PR_TRANSIENT_MODE, pin),
        GetPropertyValueFloatS (VI_GDT_PR_TRANSIENT_HILIMIT, pin),
        GetPropertyValueFloatS (VI_GDT_PR_TRANSIENT_LOLIMIT, pin) );
    }
    if( PropertyHasNewValue (VI_GDT_PR_TRANSIENT_ENABLED, pin) )
    {
      if( GetPropertyValueBoolS (VI_GDT_PR_TRANSIENT_ENABLED, pin) )
        UTL_GDT_SYNTAX1 (UTL::VI.EnableTransientDetect, pin );
      else
        UTL_GDT_SYNTAX1 (UTL::VI.DisableTransientDetect, pin );
    }
  }


	//	config
	//
#if 0
	if ( PropertyExists (VI_GDT_PR_CONFIG_MODE) && PropertyExists (VI_GDT_PR_CONFIG_MAXV) && PropertyExists (VI_GDT_PR_CONFIG_MAXI) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CONFIG_MODE, pin) || PropertyHasNewValue (VI_GDT_PR_CONFIG_MAXV, pin)
			|| PropertyHasNewValue (VI_GDT_PR_CONFIG_MAXI, pin) )
		{
			UTL_GDT_SYNTAX4 (UTL::VI.SetConfig, pin,
				GetPropertyValueFloatS (VI_GDT_PR_CONFIG_MAXV, pin),
				GetPropertyValueFloatS (VI_GDT_PR_CONFIG_MAXI, pin),
				(UTL::VI_CONFIG_MODE)GetPropertyValueIntS (VI_GDT_PR_CONFIG_MODE, pin));
		}
	}
#endif

	//	miscellaneous
	//
	if ( PropertyExists (VI_GDT_PR_SOURCE) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_SOURCE, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetSource, pin, (UTL::VI_SOURCE_TYPE)GetPropertyValueIntS (VI_GDT_PR_SOURCE, pin));
		}
	}
	if ( PropertyExists (VI_GDT_PR_ACCURACY) )
	{
		if ( PropertyHasNewValue (VI_GDT_PR_ACCURACY, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetAccuracy, pin, (UTL::VI_ACCURACY_MODE)GetPropertyValueIntS (VI_GDT_PR_ACCURACY, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_CHARGE_WAIT_THRESHOLD))
	{
		if ( PropertyHasNewValue (VI_GDT_PR_CHARGE_WAIT_THRESHOLD, pin) )
		{
			UTL_GDT_SYNTAX2 (UTL::VI.SetChargeWaitThreshold, pin, GetPropertyValueFloatS (VI_GDT_PR_CHARGE_WAIT_THRESHOLD, pin));
		}
	}
	if (PropertyExists(VI_GDT_PR_TIMEOUT))
	{
		if ( PropertyHasNewValue (VI_GDT_PR_TIMEOUT, pin) )
		{
			UTL_GDT_SYNTAX1( UTL::VI.SetTimeout, GetPropertyValueFloatS (VI_GDT_PR_TIMEOUT, pin) );
		}
	}
	if (PropertyExists(VI_GDT_PR_WAVEFORM_NAME) )
	{
		//StringS waveformName(GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pin));
		//std::cout << "Apply: waveformName=" << waveformName << ", pin=" << pin << std::endl;

		if ( PropertyHasNewValue (VI_GDT_PR_WAVEFORM_NAME, pin) )
		{
			StringS waveformName(GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pin));
			//std::cout << "Apply: waveformName=" << waveformName << std::endl;
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////
//
// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type
// specific.
//
void UTL_VI_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
#if 0
	printf( "\n *****     Calling GDT DoOperation() : operation %d : Pins = ", operation );
	pins.Print();
#endif

	switch (operation)
	{
		//	general GDT operations
		//
		case	VI_GDT_OP_INITIALIZE :
		{
			UTL::VI.Initialize (pins);
			break;
		}

		case	VI_GDT_OP_COMP_SET_DEF_BW :
		{
			UTL::VI.SetDefaultBandwidth (pins);
			break;
		}

		case	VI_GDT_OP_READ_ALARMS :
		{
			int	npins = pins.GetNumPins();
			int	idx;
			IntM1D	alarms = UTL::VI.ReadAlarms (pins);
			for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
				for (int pIdx = 0; pIdx < npins; pIdx++) {
					int const alarm(alarms[ *siter ][ pIdx ]);
					if (alarm & VI_ALARM_CLAMP)
						SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 1);
					else
						SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 0);
					if (alarm & VI_ALARM_TEMP)
						SetPropertyValueBoolS (VI_GDT_PR_ALARM_OVER_TEMP, pIdx, *siter, 1);
					else
						SetPropertyValueBoolS (VI_GDT_PR_ALARM_OVER_TEMP, pIdx, *siter, 0);

          if (PropertyExists(VI_GDT_PR_ALARM_TRANSIENT_HILIMIT))
          {
            if (alarm & VI_ALARM_TRANSIENT_HIGHLIMIT)
              SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRANSIENT_HILIMIT, pIdx, *siter, 1 );
            else
              SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRANSIENT_HILIMIT, pIdx, *siter, 0 );
          }

          if (PropertyExists(VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT))
          {
            if (alarm & VI_ALARM_TRANSIENT_LOWLIMIT)
              SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT, pIdx, *siter, 1 );
            else
              SetPropertyValueBoolS (VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT, pIdx, *siter, 0 );
          }
				}
			}
			break;
		}

		//	measure GDT operations
		//
		case	VI_GDT_OP_MEASURE_INITIALIZE :
		{
			UTL::VI.InitializeMeasure (pins);
			break;
		}

		case	VI_GDT_OP_MEASURE_CLEAR :
		{
			UTL::VI.ClearMeasurements (pins);
      int npins = pins.GetNumPins();
      FloatM1D results( npins, 0.0 );
      SetPropertyValueFloatM1D ( VI_GDT_PR_MEASURE_VALUE, pins, results );
			break;
		}

		case	VI_GDT_OP_MEASURE_START :
		{
			int			npins = pins.GetNumPins();
			IntM1D		measType( npins, 0 );
			SiteIter	siter = ActiveSites.Begin();
			if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
			{
				measType = GetPropertyValueIntS (VI_GDT_PR_MEASURE_TYPE, pins[ 0 ] );
				UTL::VI.StartMeasure( pins, UTL::VIMeasureTypeS( measType[ 0 ][ *siter ] ), VI_MEASURE_AVERAGE );			//	can not do VI_MEASURE_SAMPLES in GDT panel

				if (PropertyExists(VI_GDT_PR_LED_TIMEOUT))
				{
			        SetPropertyValueBoolM1D (VI_GDT_PR_LED_TIMEOUT, pins, VI.Wait(pins));
				}
			}
			break;
		}

		case	VI_GDT_OP_MEASURE_READ_AVE :
		case	VI_GDT_OP_MEASURE_READ_GANG :
		{
			int			npins = pins.GetNumPins();
			IntM1D		measType( npins, 0 );
			SiteIter	siter = ActiveSites.Begin();

			if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
			{
				measType = GetPropertyValueIntS (VI_GDT_PR_MEASURE_TYPE, pins[ 0 ] );
				FloatM1D	simValue( npins, 0.0 );
				if ( measType == VI_MEASURE_I )
				{
					simValue.SetUnits( "A" );
				}
				else				//	all measurements presently are voltage except for the current above
				{
					simValue.SetUnits( "V" );
				}
				if ( PropertyExists( VI_GDT_PR_MEASURE_SIMULATED_VALUE ) )
				{
					for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
					{
						for( int pIdx = 0; pIdx < npins; pIdx++ )
						{
							simValue[ *siter ][ pIdx ] = GetPropertyValueFloatS( VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins[ pIdx ]);
						}
					}
				}

				FloatM1D	results( npins, 0.0 );
				if ( operation == VI_GDT_OP_MEASURE_READ_AVE )
				{
					UTL::VI.ReadMeasureAverage( pins, results, simValue );
				}
				else if ( operation == VI_GDT_OP_MEASURE_READ_GANG )
				{
					FloatM	result;
					FloatM	simVal = simValue[ 0 ];
					UTL::VI.ReadMeasureGanged( pins, result, simVal );
					results = result;
				}
				SetPropertyValueFloatM1D ( VI_GDT_PR_MEASURE_VALUE, pins, results );
			}
			break;
		}

		case	VI_GDT_OP_MEASURE :
		{
			int			npins = pins.GetNumPins();
			IntM1D		measType( npins, 0 );
			SiteIter	siter = ActiveSites.Begin();
			if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
			{
				measType = GetPropertyValueIntS (VI_GDT_PR_MEASURE_TYPE, pins[ 0 ] );

				int		 npins = pins.GetNumPins();
				FloatM1D simValue( npins, 0.0 );
				if ( measType == VI_MEASURE_V )
				{
					simValue.SetUnits( "V" );
				}
				else if ( measType == VI_MEASURE_I )
				{
					simValue.SetUnits( "A" );
				}
				if (PropertyExists( VI_GDT_PR_MEASURE_SIMULATED_VALUE ) )
				{
					for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
					{
						for( int pIdx = 0; pIdx < npins; pIdx++ )
						{
							simValue[ *siter ][ pIdx ] = GetPropertyValueFloatS ( VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins[ pIdx ]);
						}
					}
				}
				FloatM1D	results;
				if ( measType == VI_MEASURE_I )
				{
					UTL::VI.MeasureIAverage(pins, results, (FloatM1D)simValue);
					SetPropertyValueFloatM1D ( VI_GDT_PR_MEASURE_VALUE, pins, results );
				}
				else if ( measType == VI_MEASURE_V )
				{
					UTL::VI.MeasureVAverage(pins, results, (FloatM1D)simValue);
					SetPropertyValueFloatM1D ( VI_GDT_PR_MEASURE_VALUE, pins, results );
				}
				else
				{
					UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
						"Measure Type for Measure Immed must be VI_MEASURE_V or VI_MEASURE_I\n", NO_SITES, UTL_VOID, __FILE__, __LINE__);
				}

			}
			break;
		}

		case	VI_GDT_OP_WAVEFORM_START :
		{

			if (PropertyExists( VI_GDT_PR_WAVEFORM_NAME ) )
			{
				std::map <StringS, PinML> nameToPinsMap;
				int npins = pins.GetNumPins();
				for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
				{
					for( int pIdx = 0; pIdx < npins; pIdx++ )
					{
						StringS const waveformName(GetPropertyValueStringS ( VI_GDT_PR_WAVEFORM_NAME, pins[ pIdx ]));
						//std::cout << "Operation: waveformName=" << waveformName << ", pin=" << pins[pIdx] << std::endl;
						UTL_WAVEFORM* waveform = viWaveformManager->FindWaveform(waveformName);
						if (waveform)
						{
							nameToPinsMap[waveformName] += pins[pIdx];
						}
					}
				}
				std::map <StringS, PinML>::iterator itr;
                                for (itr = nameToPinsMap.begin(); itr != nameToPinsMap.end(); ++itr) {
					UTL::VI.SelectWaveform(itr->first, itr->second);
					UTL::VI.PrepareWaveform();
					UTL::VI.StartWaveform(itr->second);
				}
			}
			break;
		}

		case	VI_GDT_OP_WAVEFORM_STOP :
		{
			if (PropertyExists( VI_GDT_PR_WAVEFORM_NAME ) )
				UTL::VI.StopWaveform(pins);
			break;
		}

		case	VI_GDT_OP_WAVEFORM_DELETE :
		{
			if (PropertyExists( VI_GDT_PR_WAVEFORM_NAME ) )
			{
				std::set <StringS> waveformNames;
				int npins = pins.GetNumPins();
				for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
				{
					for( int pIdx = 0; pIdx < npins; pIdx++ )
					{
						StringS const waveformName(GetPropertyValueStringS ( VI_GDT_PR_WAVEFORM_NAME, pins[ pIdx ]));
						UTL_WAVEFORM* waveform = viWaveformManager->FindWaveform(waveformName);
						if (waveform)
						{
							waveformNames.insert(waveformName);
						}
					}
				}
				std::set <StringS>::iterator itr;
                                for (itr = waveformNames.begin(); itr != waveformNames.end(); ++itr) {
					UTL::VI.DeleteWaveform(*itr);
				}
			}
			break;
		}
	}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

}

void UTL_VI_GDT_Instrument::TiePins(const PinML& pins)
{
	int npins = pins.GetNumPins();
	const char* ch;
	std::string str;
	std::string str1;
	std::string str2;
	int i1, i2, i3, i4;
	double vih;


	int i_ResInst;
	int i_hsioID;
	int i_Temp, i_TempIdx;
	int i_Buf, i_BufIdx;
	std::map<int,int>::iterator it;
	std::map<int,serdesPinPair>::iterator itS;
	mapPinPair.clear();
	mapPinIdPair.clear();
	mapPinPairs.clear();

	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int pIdx = 0; pIdx < npins; pIdx++)
		{
			i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
			i_hsioID = i_ResInst >> 2;
			if(mapPinPair.find(i_hsioID) == mapPinPair.end())
			{
				mapPinPair[i_hsioID] = 0;
				mapPinIdPair[i_hsioID] = 0;
				mapPinPairs[i_hsioID] =  serdesPinPair();
			}
			i_Buf = mapPinPair[i_hsioID];
			i_BufIdx = mapPinIdPair[i_hsioID];
			i_Temp = i_ResInst+1;
			i_TempIdx = pIdx+1;
			if(i_ResInst & 1) // N
			{
				mapPinPairs[i_hsioID].i_idxPinN = pIdx;
				mapPinPairs[i_hsioID].str_pinNameN = pins[pIdx].GetName();
				;//do nothing
			}
			else              // P
			{
				mapPinPairs[i_hsioID].i_idxPinP = pIdx;
				mapPinPairs[i_hsioID].str_pinNameP = pins[pIdx].GetName();
				i_Temp = i_Temp << 16;
				i_TempIdx = i_TempIdx << 16;
			}
			int i_Pins = i_Buf | i_Temp;
			int i_PinsIdx = i_BufIdx | i_TempIdx;
			mapPinPair[i_hsioID] = i_Pins;
			mapPinIdPair[i_hsioID] = i_PinsIdx;
		}
	}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

}
int UTL_VI_GDT_Instrument::GetTiedPinIdx( const char* strPin, bool& bTiedPinIsP)
{
	const char* strTiedPin = "";

	bool bPinType;
	bool bTiedPinType;
	
	bool bSetTied = GetTiedPin( strPin, strTiedPin, bPinType, bTiedPinType );
//	int iPinIdx = GetPinIdx(strPin);
	int iTiedPinIdx = GetPinIdx(strTiedPin);
	
	bTiedPinIsP = bTiedPinType;
	return iTiedPinIdx;
}

bool UTL_VI_GDT_Instrument::GetTiedPin( const char* strPin,  const char*& strTiedPin, bool& bPinType, bool& bTiedPinType)
{
	bool retValue = false;
	std::map<int,serdesPinPair>::iterator itS;

	for( itS=mapPinPairs.begin() ; itS != mapPinPairs.end(); itS++ )
    {
		int i_hsioID = (*itS).first;
		//if(mapPinPairs[i_hsioID].str_pinNameP == strPin)
		if( !mapPinPairs[i_hsioID].str_pinNameP.compare(strPin) )
		{
			bPinType = true; //P
			if(mapPinPairs[i_hsioID].i_idxPinN != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameN.c_str();
				bTiedPinType = false; //N
				retValue =  true;
				break;
			}
		}
		//else if(mapPinPairs[i_hsioID].str_pinNameN == strPin)
		else if( !mapPinPairs[i_hsioID].str_pinNameN.compare(strPin) )
		{
			bPinType = false; //N
			if(mapPinPairs[i_hsioID].i_idxPinP != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameP.c_str();
				bTiedPinType = true; //P
				retValue =  true;
				break;
			}
		}

	}
	return retValue;
}

int UTL_VI_GDT_Instrument::GetPinIdx( const char* strPin)
{
	int retValue = -1;
	std::map<int,serdesPinPair>::iterator itS;

	for( itS=mapPinPairs.begin() ; itS != mapPinPairs.end(); itS++ )
    {
		int i_hsioID = (*itS).first;
		//if(mapPinPairs[i_hsioID].str_pinNameP == strPin)
		if( !mapPinPairs[i_hsioID].str_pinNameP.compare(strPin) )
		{
			retValue =  mapPinPairs[i_hsioID].i_idxPinP;
			break;
		}
		else if( !mapPinPairs[i_hsioID].str_pinNameN.compare(strPin) )
		{
			retValue =  mapPinPairs[i_hsioID].i_idxPinN;
			break;
		}

		//fprintf(out, " hsioID = %d    i_idxPinP = %d    i_idxPinN = %d    str_pinNameP = %s    str_pinNameN = %s\n", i_hsioID, mapPinPairs[i_hsioID].i_idxPinP, mapPinPairs[i_hsioID].i_idxPinN, mapPinPairs[i_hsioID].str_pinNameP.c_str(), mapPinPairs[i_hsioID].str_pinNameN.c_str());
	}

	return retValue;
}

