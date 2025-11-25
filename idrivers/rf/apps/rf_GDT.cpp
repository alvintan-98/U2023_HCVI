//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_gdt.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
using namespace UTL;


#define	NO_PIN_SELECTED			"   ---"
#define	NOTHING_SELECTED		"     --------"
#define	NO_PORT_SOURCE			"PORT NOT SOURCING"
#define	NO_PORT_MEASURE			"PORT NOT MEASURING"

using namespace std;

// property manager pointer
//
extern UTL_PROPERTY_MANAGER *RFPropertyManager;

// generic DSP driver property manager object pointer
//
extern UTL_PROPERTY_MANAGER *DSPPropertyManager;

// generic SYSTEM driver property manager object pointer
//
extern UTL_PROPERTY_MANAGER *SYSTEMPropertyManager;

// setup manager pointer
//
extern UTL_RF_SETUP_MANAGER *RFSetupManager;

// waveform manager pointer
//
extern UTL_WAVEFORM_MANAGER *WaveformManager;

// resource manager object pointer
//
UTL_RESOURCE_MANAGER *ResourceManager = NULL;

//	defined in rf.cpp for GDT use only
//
//	these sort out what type of measurement 
//
extern	bool	MeasureUserUsed;
extern	bool	OccupiedBwUsed;
//
//	these sort out what type of digitizer setup 
//
extern	RFFrequencyTypeS	FreqTypeUsedLast;
extern	bool				ConverterRateUsed;
extern	bool				LowSamplingUsed;
extern	bool				updatingGDT;
//
/////////////////////////////////////////////////////////////////////

//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//	Initialization for the RF GDTs
//

int UTL_RF_GDT_Instrument::Initialize( void )  
{	

#if 0
	printf( "\n *****     Calling  UTL_RF_GDT_Instrument::Initialize ()\n" );
#endif

	ResourceManager = UTL_RESOURCE_MANAGER::instance();

	//
	//	NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to not.
	//
	//	UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
	//
	// Create and register properties by specifying an ID, name, type, 
	// units, editable flag and optional tool tip and property check flags.
	//
	////////////////////////////////////////////////////////////////////////////////////////////

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 & 2 - SOURCE SETUP
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_SOURCE_SETUP_NAMES,		new UTL_GDT_PROPERTY( "SetupNamesSource",		GDT_PROPERTY_TYPE_ENUM, 	NULL,	false,	"Name of Setup for Source Pins"  ) );
  RegisterProperty( RF_GDT_PR_SOURCE_SETUP_MODE,		new UTL_GDT_PROPERTY( "SetupModeSource",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Setup for Source Pins"  ) );
  RegisterProperty( RF_GDT_PR_SOURCE_SETUP_GEN_MODE,  	new UTL_GDT_PROPERTY( "SetupGenModeSource", 	GDT_PROPERTY_TYPE_ENUM,		NULL,	false,  "Gen Mode for Setup for Source Pins"  ) );


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG I
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_I,	new UTL_GDT_PROPERTY( "Tone1AwgSampleRateI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I sample rate for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_I,	new UTL_GDT_PROPERTY( "Tone1AwgConverterRateI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I converter rate for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I, new UTL_GDT_PROPERTY( "Tone1AwgInterpRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_I, new UTL_GDT_PROPERTY( "Tone1AwgInterpHWRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I hardware interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_I, new UTL_GDT_PROPERTY( "Tone1AwgInterpSWRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I software interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I,	new UTL_GDT_PROPERTY( "Tone1AwgPatternGainI",	GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG I pattern gain for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "Tone1AwgFilterFreqI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I filter frequency for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_I,	new UTL_GDT_PROPERTY( "Tone1AwgFilterTypeI",	GDT_PROPERTY_TYPE_STRING,	NULL, 	false,	"AWG I filter type for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_GAIN_I,			new UTL_GDT_PROPERTY( "Tone1AwgGainI",			GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG I gain for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CHANNEL_I,		new UTL_GDT_PROPERTY( "Tone1AwgChannelI",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,  "AWG I channel for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CMOFFSET_I,		new UTL_GDT_PROPERTY( "Tone1AwgCMOffsetI",		GDT_PROPERTY_TYPE_FLOAT,	"V",	true,	"AWG I common mode offset for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_CONNECT_MOD_I,		new UTL_GDT_PROPERTY( "Tone1ModulationIRelay",  GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Connect Tone1 I modulation"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG Q
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "Tone1AwgSampleRateQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q sample rate for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_Q,	new UTL_GDT_PROPERTY( "Tone1AwgConverterRateQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q converter rate for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q,	new UTL_GDT_PROPERTY( "Tone1AwgInterpRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_Q, new UTL_GDT_PROPERTY( "Tone1AwgInterpHWRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q hardware interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_Q, new UTL_GDT_PROPERTY( "Tone1AwgInterpSWRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q software interpolation ratio for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q, new UTL_GDT_PROPERTY( "Tone1AwgPatternGainQ",	GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG Q pattern gain for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "Tone1AwgFilterFreqQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q filter frequency for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_Q,	new UTL_GDT_PROPERTY( "Tone1AwgFilterTypeQ",	GDT_PROPERTY_TYPE_STRING,	NULL, 	false,	"AWG Q filter type for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_GAIN_Q,			new UTL_GDT_PROPERTY( "Tone1AwgGainQ",			GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG Q gain for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CHANNEL_Q,		new UTL_GDT_PROPERTY( "Tone1AwgChannelQ",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"AWG Q channel for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q,		new UTL_GDT_PROPERTY( "Tone1AwgCMOffsetQ",		GDT_PROPERTY_TYPE_FLOAT,	"V",	true,	"AWG Q common mode offset for Tone1"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_CONNECT_MOD_Q,		new UTL_GDT_PROPERTY( "Tone1ModulationQRelay",  GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Connect Tone1 Q modulation"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - GENERATOR
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_GENERATOR_A_ID,			new UTL_GDT_PROPERTY( "GenAId",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"ID for generator A"  ) );
  RegisterProperty( RF_GDT_PR_ENABLE_MODULATION_A,		new UTL_GDT_PROPERTY( "Enable Modulation A",  	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Enable modulation A"  ) );
  RegisterProperty( RF_GDT_PR_CONNECT_SOURCEA,			new UTL_GDT_PROPERTY( "SWSourceASelect",	  	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Connect Source A direct or with modulation"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEA_POWER_LEVEL,  	new UTL_GDT_PROPERTY( "SourceAPowerLevel",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Source power level for A"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEA_FREQUENCY,		new UTL_GDT_PROPERTY( "SourceAFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Source frequency for A"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - PORT
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_SOURCEA_PORT_LEVEL, 		new UTL_GDT_PROPERTY( "SourceAPortLevel", 		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"User power level for A"  ) );
  RegisterProperty( RF_GDT_PR_SOURCE_PATH_MODE,			new UTL_GDT_PROPERTY( "SourcePathMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Path mode for source"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - SEQUENCE/WAVEFORM
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORMS, 				new UTL_GDT_PROPERTY( "Tone1SeqWaveforms", 	GDT_PROPERTY_TYPE_ENUM, 	NULL, 	true, 	"Sequence or Waveform for Tone1"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG SEQUENCE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_SEQUENCE_NAME,				new UTL_GDT_PROPERTY( "T1SequenceName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Tone1 Sequence name selected"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	new UTL_GDT_PROPERTY( "T1SeqWaveletNumber",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Select sequence for tone 1 wavelet number"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_WAVEFORM_NAME,	new UTL_GDT_PROPERTY( "T1IWaveletWaveformName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Waveform name of current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,		new UTL_GDT_PROPERTY( "T1IWaveletWaveletName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Wavelet label for current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	new UTL_GDT_PROPERTY( "T1IWaveletExtraSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of extra samples for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT,		new UTL_GDT_PROPERTY( "T1IWaveletLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of loops for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	new UTL_GDT_PROPERTY( "T1IWaveletJumpWaveform",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Waveform to jump to for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE,		new UTL_GDT_PROPERTY( "T1IWaveletJumpMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Jump mode for wavelet" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS, 	new UTL_GDT_PROPERTY( "Enable Markers T1IWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Are markers enabled for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE,		new UTL_GDT_PROPERTY( "Not In Phase   T1IWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Start waveform from beginning or not for wavelet"  ) );

  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_WAVEFORM_NAME,	new UTL_GDT_PROPERTY( "T1QWaveletWaveformName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Waveform name of current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,		new UTL_GDT_PROPERTY( "T1QWaveletWaveletName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Wavelet label for current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	new UTL_GDT_PROPERTY( "T1QWaveletExtraSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of extra samples for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT,		new UTL_GDT_PROPERTY( "T1QWaveletLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of loops for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	new UTL_GDT_PROPERTY( "T1QWaveletJumpWaveform",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Waveform to jump to for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE,		new UTL_GDT_PROPERTY( "T1QWaveletJumpMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Jump mode for wavelet" ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS, 	new UTL_GDT_PROPERTY( "Enable Markers T1QWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Are markers enabled for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE,		new UTL_GDT_PROPERTY( "Not In Phase   T1QWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Start waveform from beginning or not for wavelet"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG WAVEFORM
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_WAVEFORM_NAME,				new UTL_GDT_PROPERTY( "T1WaveformName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Tone1 Waveform name selected"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I,	new UTL_GDT_PROPERTY( "T1WaveformISampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "T1WaveformIFilterFreq",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform filter frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I,	new UTL_GDT_PROPERTY( "T1WaveformIMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I,	new UTL_GDT_PROPERTY( "T1WaveformILoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I,	new UTL_GDT_PROPERTY( "T1WaveformISamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I,		new UTL_GDT_PROPERTY( "T1WaveformICarrierFrequency",GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform carrier frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I,new UTL_GDT_PROPERTY( "T1WaveformIScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_ENABLE_MARKER1,				new UTL_GDT_PROPERTY( "T1Enable Marker1",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker1"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE,			new UTL_GDT_PROPERTY( "T1WaveformQMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform Q mode"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQSampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "T1WaveformQFilterFreq",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform filter frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q,	new UTL_GDT_PROPERTY( "T1WaveformQLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQSamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q,		new UTL_GDT_PROPERTY( "T1WaveformQCarrierFrequency",GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform carrier frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_Q,new UTL_GDT_PROPERTY( "T1WaveformQScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_ENABLE_MARKER2,				new UTL_GDT_PROPERTY( "T1Enable Marker2",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker2"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG CONNECTION
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_AWG_CONNECT_MODE, 			new UTL_GDT_PROPERTY( "T1AwgConnectMode", 			GDT_PROPERTY_TYPE_ENUM, NULL,	true,	"Connection mode for Tone 1 AWG" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG EXECUTION
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_AWG_MODULATION_MODE,  		new UTL_GDT_PROPERTY( "T1AwgModulationMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Modulation mode for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_START_SYNC_REF,			new UTL_GDT_PROPERTY( "T1AwgStartSyncRef",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF,			new UTL_GDT_PROPERTY( "T1AwgStepSyncRef",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,   "Step Sync Ref for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_STATUS,					new UTL_GDT_PROPERTY( "T1AwgStatus",				GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Status of the AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE1_I_AWG_STATUS,				new UTL_GDT_PROPERTY( "AwgToneAIStatus",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG - I" ) );
  RegisterProperty( RF_GDT_PR_TONE1_Q_AWG_STATUS,				new UTL_GDT_PROPERTY( "AwgToneAQStatus",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG - Q" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 1 - AWG TRIGGER
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE1_START_TRIGGER_I,  			new UTL_GDT_PROPERTY( "AwgStartTrigger_AI",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Start Trigger for Tone 1, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_START_SYNC_REF_I, 			new UTL_GDT_PROPERTY( "AwgStartSyncRef_AI",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for Tone 1, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_START_TRIGGER_Q,  			new UTL_GDT_PROPERTY( "AwgStartTrigger_AQ",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Start Trigger for Tone 1, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_START_SYNC_REF_Q, 			new UTL_GDT_PROPERTY( "AwgStartSyncRef_AQ",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for Tone 1, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_NEXT_TRIGGER_I,  			new UTL_GDT_PROPERTY( "AwgNextTrigger_AI",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Next Trigger for Tone 1, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I, 			new UTL_GDT_PROPERTY( "AwgNextSyncRef_AI",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Next Sync Ref for Tone 1, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q,  			new UTL_GDT_PROPERTY( "AwgNextTrigger_AQ",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Next Trigger for Tone 1, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q, 			new UTL_GDT_PROPERTY( "AwgNextSyncRef_AQ",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Next Sync Ref for Tone 1, Q modulation" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG I
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I,	new UTL_GDT_PROPERTY( "Tone2AwgSampleRateI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I sample rate for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_I,	new UTL_GDT_PROPERTY( "Tone2AwgConverterRateI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I converter rate for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I,	new UTL_GDT_PROPERTY( "Tone2AwgInterpRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_I, new UTL_GDT_PROPERTY( "Tone2AwgInterpHWRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I hardware interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_I, new UTL_GDT_PROPERTY( "Tone2AwgInterpSWRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I software interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I, new UTL_GDT_PROPERTY( "Tone2AwgPatternGainI",	GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG I pattern gain for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "Tone2AwgFilterFreqI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I filter frequency for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_I,	new UTL_GDT_PROPERTY( "Tone2AwgFilterTypeI",	GDT_PROPERTY_TYPE_STRING,	NULL, 	false,	"AWG I filter type for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_GAIN_I,			new UTL_GDT_PROPERTY( "Tone2AwgGainI",			GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG I gain for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CHANNEL_I,		new UTL_GDT_PROPERTY( "Tone2AwgChannelI",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"AWG I channel for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CMOFFSET_I,		new UTL_GDT_PROPERTY( "Tone2AwgCMOffsetI",		GDT_PROPERTY_TYPE_FLOAT,	"V",	true,	"AWG I common mode offset for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_CONNECT_MOD_I,		new UTL_GDT_PROPERTY( "Tone2ModulationIRelay",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Connect Tone2 I modulation"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG Q
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "Tone2AwgSampleRateQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q sample rate for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_Q,	new UTL_GDT_PROPERTY( "Tone2AwgConverterRateQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q converter rate for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q,	new UTL_GDT_PROPERTY( "Tone2AwgInterpRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_Q, new UTL_GDT_PROPERTY( "Tone2AwgInterpHWRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q hardware interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_Q, new UTL_GDT_PROPERTY( "Tone2AwgInterpSWRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q software interpolation ratio for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q,	new UTL_GDT_PROPERTY( "Tone2AwgPatternGainQ",	GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG Q pattern gain for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "Tone2AwgFilterFreqQ",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG Q filter frequency for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_Q,	new UTL_GDT_PROPERTY( "Tone2AwgFilterTypeQ",	GDT_PROPERTY_TYPE_STRING,	NULL, 	false,	"AWG Q filter type for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_GAIN_Q,			new UTL_GDT_PROPERTY( "Tone2AwgGainQ",			GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG Q gain for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CHANNEL_Q,		new UTL_GDT_PROPERTY( "Tone2AwgChannelQ",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"AWG Q channel for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q,		new UTL_GDT_PROPERTY( "Tone2AwgCMOffsetQ",		GDT_PROPERTY_TYPE_FLOAT,	"V",	true,	"AWG Q common mode offset for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_CONNECT_MOD_Q,		new UTL_GDT_PROPERTY( "Tone2ModulationQRelay",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Connect Tone2 Q modulation"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - GENERATOR
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_GENERATOR_B_ID,			new UTL_GDT_PROPERTY( "GenBId",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"ID for generator B"  ) );
  RegisterProperty( RF_GDT_PR_ENABLE_MODULATION_B,		new UTL_GDT_PROPERTY( "Enable Modulation B",  	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Enable modulation B"  ) );
  RegisterProperty( RF_GDT_PR_CONNECT_SOURCEB,			new UTL_GDT_PROPERTY( "SWSourceBSelect",		GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Connect Source B direct or with modulation"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEB_POWER_LEVEL,  	new UTL_GDT_PROPERTY( "SourceBPowerLevel",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Source power level for B"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEB_FREQUENCY,		new UTL_GDT_PROPERTY( "SourceBFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Source frequency for B"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - PORT
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_SOURCEB_PORT_LEVEL,				new UTL_GDT_PROPERTY( "SourceBPortLevel",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"User power level for B"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - SEQUENCE/WAVEFORM
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORMS,				new UTL_GDT_PROPERTY( "Tone2SeqWaveforms",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Sequence or Waveform for Tone2"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG SEQUENCE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_SEQUENCE_NAME,				new UTL_GDT_PROPERTY( "T2SequenceName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Tone2 Sequence name selected"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	new UTL_GDT_PROPERTY( "T2SeqWaveletNumber",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Select sequence for tone 2 wavelet number"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_WAVEFORM_NAME,	new UTL_GDT_PROPERTY( "T2IWaveletWaveformName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Waveform name of current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,		new UTL_GDT_PROPERTY( "T2IWaveletWaveletName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Wavelet label for current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	new UTL_GDT_PROPERTY( "T2IWaveletExtraSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of extra samples for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT,		new UTL_GDT_PROPERTY( "T2IWaveletLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of loops for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	new UTL_GDT_PROPERTY( "T2IWaveletJumpWaveform",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Waveform to jump to for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE,		new UTL_GDT_PROPERTY( "T2IWaveletJumpMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Jump mode for wavelet" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,	new UTL_GDT_PROPERTY( "Enable Markers T2IWavelet", 	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Are markers enabled for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE,		new UTL_GDT_PROPERTY( "Not In Phase   T2IWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Start waveform from beginning or not for wavelet"  ) );

  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_WAVEFORM_NAME,	new UTL_GDT_PROPERTY( "T2QWaveletWaveformName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Waveform name of current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,		new UTL_GDT_PROPERTY( "T2QWaveletWaveletName",		GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Wavelet label for current wavelet for sequence" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	new UTL_GDT_PROPERTY( "T2QWaveletExtraSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of extra samples for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT,		new UTL_GDT_PROPERTY( "T2QWaveletLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Number of loops for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	new UTL_GDT_PROPERTY( "T2QWaveletJumpWaveform",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Waveform to jump to for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE,		new UTL_GDT_PROPERTY( "T2QWaveletJumpMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Jump mode for wavelet" ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,	new UTL_GDT_PROPERTY( "Enable Markers T2QWavelet", 	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	false,	"Are markers enabled for wavelet"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE,		new UTL_GDT_PROPERTY( "Not In Phase   T2QWavelet",	GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Start waveform from beginning or not for wavelet"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG WAVEFORM
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_WAVEFORM_NAME,				new UTL_GDT_PROPERTY( "T2WaveformName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Tone2 Waveform name selected"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I,	new UTL_GDT_PROPERTY( "T2WaveformISampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "T2WaveformIFilterFreq",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform filter frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I,	new UTL_GDT_PROPERTY( "T2WaveformIMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I,	new UTL_GDT_PROPERTY( "T2WaveformILoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I,	new UTL_GDT_PROPERTY( "T2WaveformISamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I,		new UTL_GDT_PROPERTY( "T2WaveformICarrierFrequency",GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform carrier frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I,new UTL_GDT_PROPERTY( "T2WaveformIScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_ENABLE_MARKER1,				new UTL_GDT_PROPERTY( "T2Enable Marker1",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker1"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE,			new UTL_GDT_PROPERTY( "T2WaveformQMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform Q mode"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQSampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "T2WaveformQFilterFreq",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform filter frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q,	new UTL_GDT_PROPERTY( "T2WaveformQLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQSamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q,		new UTL_GDT_PROPERTY( "T2WaveformQCarrierFrequency",GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Waveform carrier frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_Q,new UTL_GDT_PROPERTY( "T2WaveformQScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_ENABLE_MARKER2,				new UTL_GDT_PROPERTY( "T2Enable Marker2",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker2"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG CONNECTION
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_AWG_CONNECT_MODE, 			new UTL_GDT_PROPERTY( "T2AwgConnectMode", 			GDT_PROPERTY_TYPE_ENUM, NULL,	true,	"Connection mode for Tone 2 AWG" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG EXECUTION
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_AWG_MODULATION_MODE,		new UTL_GDT_PROPERTY( "T2AwgModulationMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Modulation mode for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_START_SYNC_REF,			new UTL_GDT_PROPERTY( "T2AwgStartSyncRef",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF,			new UTL_GDT_PROPERTY( "T2AwgStepSyncRef",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,   "Step Sync Ref for AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_STATUS,					new UTL_GDT_PROPERTY( "T2AwgStatus",				GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Status of the AWG" ) );
  RegisterProperty( RF_GDT_PR_TONE2_I_AWG_STATUS,				new UTL_GDT_PROPERTY( "AwgToneBIStatus",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG - I" ) );
  RegisterProperty( RF_GDT_PR_TONE2_Q_AWG_STATUS,				new UTL_GDT_PROPERTY( "AwgToneBQStatus",			GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG - Q" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG TRIGGER
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_TONE2_START_TRIGGER_I,  			new UTL_GDT_PROPERTY( "AwgStartTrigger_BI",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Start Trigger for Tone 2, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_START_SYNC_REF_I, 			new UTL_GDT_PROPERTY( "AwgStartSyncRef_BI",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for Tone 2, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_START_TRIGGER_Q,  			new UTL_GDT_PROPERTY( "AwgStartTrigger_BQ",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Start Trigger for Tone 2, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_START_SYNC_REF_Q, 			new UTL_GDT_PROPERTY( "AwgStartSyncRef_BQ",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Start Sync Ref for Tone 2, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_NEXT_TRIGGER_I,  			new UTL_GDT_PROPERTY( "AwgNextTrigger_BI",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Next Trigger for Tone 2, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I, 			new UTL_GDT_PROPERTY( "AwgNextSyncRef_BI",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Next Sync Ref for Tone 2, I modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q,  			new UTL_GDT_PROPERTY( "AwgNextTrigger_BQ",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Connect or Disconnect Next Trigger for Tone 2, Q modulation" ) );
  RegisterProperty( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q, 			new UTL_GDT_PROPERTY( "AwgNextSyncRef_BQ",			GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Next Sync Ref for Tone 2, Q modulation" ) );


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - PORT MODULE (RF COMMON)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_RF_GAIN,						new UTL_GDT_PROPERTY( "MeasureRFGain",				GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"RF gain level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY,  		new UTL_GDT_PROPERTY( "MeasureRFDiplexer",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Diplexer frequency for IF measure"  ) );
  RegisterProperty( RF_GDT_PR_LO_FREQUENCY,						new UTL_GDT_PROPERTY( "LOFrequency",				GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Frequency for LO generator"  ) );
  RegisterProperty( RF_GDT_PR_LO_LEVEL,							new UTL_GDT_PROPERTY( "LOLevel",					GDT_PROPERTY_TYPE_FLOAT,	"dBm",  true,	"Level for LO generator"  ) );
  RegisterProperty( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY,			new UTL_GDT_PROPERTY( "MeasureRFFilter",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Filter frequency for RF"  ) );
  RegisterProperty( RF_GDT_PR_PORT_RF_FILTER_TYPE,				new UTL_GDT_PROPERTY( "MeasureRFFilterType",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,  "Filter frequency type for RF"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_LEVEL_OFFSET,				new UTL_GDT_PROPERTY( "MeasureLevelOffset",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Level offset for Measure"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - PORT MODULE (IF)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_SW,  				new UTL_GDT_PROPERTY( "SW_NoiseOnOff",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Noise source connection"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_ON_OFF,  			new UTL_GDT_PROPERTY( "Noise On",					GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Turn noise source on / off"  ) );
  RegisterProperty( RF_GDT_PR_SOURCE_LEVEL_OFFSET,				new UTL_GDT_PROPERTY( "SourceLevelOffset",			GDT_PROPERTY_TYPE_FLOAT,	"dB",   true,	"Level offset for Source"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - PORT MODULE (PORTS)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //
  //	RF port module common switches
  //
  RegisterProperty( RF_GDT_PR_SOURCEA_SWITCH,					new UTL_GDT_PROPERTY( "SW_SourceA_Select",  		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"SourceA A Select Switch"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEB_SWITCH,					new UTL_GDT_PROPERTY( "SW_SourceB_Select",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"SourceB B Select Switch"  ) );
  RegisterProperty( RF_GDT_PR_SOURCE_2PORT_SWITCH,				new UTL_GDT_PROPERTY( "SW_SourceToPort",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source Select Port Switch"  ) );
  RegisterProperty( RF_GDT_PR_A_SRC_MSR_SWITCH,					new UTL_GDT_PROPERTY( "SW_A_Src_Msr",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source or Measure for Port A"  ) );
  RegisterProperty( RF_GDT_PR_B_SRC_MSR_SWITCH,					new UTL_GDT_PROPERTY( "SW_B_Src_Msr",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source or Measure for Port B"  ) );
  RegisterProperty( RF_GDT_PR_C_SRC_MSR_SWITCH,					new UTL_GDT_PROPERTY( "SW_C_Src_Msr",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source or Measure for Port C"  ) );
  RegisterProperty( RF_GDT_PR_D_SRC_MSR_SWITCH,					new UTL_GDT_PROPERTY( "SW_D_Src_Msr",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source or Measure for Port D"  ) );
  //
  //	RF32 specific switches
  //
  RegisterProperty( RF32_GDT_PR_SOURCE_SWITCH,					new UTL_GDT_PROPERTY( "SW_SourceSelector",			GDT_PROPERTY_TYPE_UINT,  	NULL,	false,  "Source Select Switch"  ) );
  RegisterProperty( RF32_GDT_PR_PORTA_DIRECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_A_Direct",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port A Direct Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTB_DIRECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_B_Direct", 			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port B Direct Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTC_DIRECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_C_Direct",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port C Direct Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTD_DIRECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_D_Direct",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port D Direct Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_SOURCE_AC_PORT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Source_AC",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source Select Port A or C Switch"  ) );
  RegisterProperty( RF32_GDT_PR_SOURCE_DB_PORT_SWITCH,  		new UTL_GDT_PROPERTY( "SW_Source_DB",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Source Select Port D or B Switch"  ) );
  RegisterProperty( RF32_GDT_PR_PORTA_SELECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_A_Select",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port A Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTB_SELECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_B_Select",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port B Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTC_SELECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_C_Select",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port C Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_PORTD_SELECT_SWITCH,			new UTL_GDT_PROPERTY( "SW_Port_D_Select",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port D Path for Measure"  ) );
  RegisterProperty( RF32_GDT_PR_MEASURE_PORT_SWITCH,			new UTL_GDT_PROPERTY( "SW_PortSelector",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port for Measure"  ) );

  RegisterProperty( RF32_GDT_PR_PORT_DSA1,						new UTL_GDT_PROPERTY( "PortDSA1_A",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port A"  ) );
  RegisterProperty( RF32_GDT_PR_PORT_DSA2,						new UTL_GDT_PROPERTY( "PortDSA2_B",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port B"  ) );
  RegisterProperty( RF32_GDT_PR_PORT_DSA3,						new UTL_GDT_PROPERTY( "PortDSA3_C",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port C"  ) );
  RegisterProperty( RF32_GDT_PR_PORT_DSA4,						new UTL_GDT_PROPERTY( "PortDSA4_D",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Port D"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DSA8,					new UTL_GDT_PROPERTY( "PortDSA8_A",						GDT_PROPERTY_TYPE_FLOAT,    NULL,   false,  "Vector DSA value for Port A"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DSA9,					new UTL_GDT_PROPERTY( "PortDSA9_C",						GDT_PROPERTY_TYPE_FLOAT,    NULL,   false,  "Vector DSA value for Port C"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DSA10,					new UTL_GDT_PROPERTY( "PortDSA10_D",					GDT_PROPERTY_TYPE_FLOAT,    NULL,   false,  "Vector DSA value for Port D"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DSA11,					new UTL_GDT_PROPERTY( "PortDSA11_B",					GDT_PROPERTY_TYPE_FLOAT,    NULL,   false,  "Vector DSA value for Port B"  ) );

  RegisterProperty( RF32_GDT_PR_PORT_DSA5,						new UTL_GDT_PROPERTY( "Tone1DSA5",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Tone 1"  ) );
  RegisterProperty( RF32_GDT_PR_PORT_DSA6,						new UTL_GDT_PROPERTY( "Tone2DSA6",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Tone 2"  ) );
  RegisterProperty( RF32_GDT_PR_IF_DSA,							new UTL_GDT_PROPERTY( "IfPathDSA",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for IF Path" ) );
  RegisterProperty( RF32_GDT_PR_LO_LOW_FREQ,					new UTL_GDT_PROPERTY( "LOLowFreq",					GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Low LO Frequency if on" ) );

  //
  //	RF32 HMM specific switches
  //
  RegisterProperty( RF32_GDT_PR_HMM_IF_FILTER,		            new UTL_GDT_PROPERTY( "HmmIFFilter",			    GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Filter frequency for Hmm Measure"  ) );
  RegisterProperty( RF32_GDT_PR_HMM_IF_FILTER_TYPE,	            new UTL_GDT_PROPERTY( "HmmIFFilterType",		    GDT_PROPERTY_TYPE_ENUM,	    NULL,	false,	"Filter type for Hmm Measure"  ) );
  RegisterProperty( RF32_GDT_PR_HMM_IF_DSA,					    new UTL_GDT_PROPERTY( "HmmIFDSA",					GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"DSA value for Hmm IF Path" ) );
  RegisterProperty( RF32_GDT_PR_HMM_IN_USE,  			        new UTL_GDT_PROPERTY( "HmmInUse",					GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Hmm module is in use for Harmonic Measure"  ) );

  //
  //	RF16 specific switches
  //
  RegisterProperty( RF16_GDT_PR_NOISE_SOURCE, 					new UTL_GDT_PROPERTY( "SW_NoiseToPort",				GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Noise port  select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTA_GAINSUM_SWITCH, 			new UTL_GDT_PROPERTY( "SW_PortAGainSum",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port A gain select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTB_GAINSUM_SWITCH, 			new UTL_GDT_PROPERTY( "SW_PortBGainSum",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port B gain select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTA_SUMATTN_IN_SWITCH,		new UTL_GDT_PROPERTY( "SW_PortASumAttenIn",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port A summer or atten in select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTB_SUMATTN_IN_SWITCH,		new UTL_GDT_PROPERTY( "SW_PortBSumAttenIn",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port B summer or atten in select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTA_SUMATTN_OUT_SWITCH, 		new UTL_GDT_PROPERTY( "SW_PortASumAttenOut",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port A summer or atten out select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTB_SUMATTN_OUT_SWITCH, 		new UTL_GDT_PROPERTY( "SW_PortBSumAttenOut",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port B summer or atten out select"  ) );
  //	RegisterProperty( RF16_GDT_PR_PORTA_SRC_NOISESUM_SWITCH,		new UTL_GDT_PROPERTY( "SW_PortASrcNoiseSum",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port A summer or noise select"  ) );
  //	RegisterProperty( RF16_GDT_PR_PORTB_SRC_NOISESUM_SWITCH,		new UTL_GDT_PROPERTY( "SW_PortBSrcNoiseSum",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port B summer or noise select"  ) );
  //	RegisterProperty( RF16_GDT_PR_PORTA_SRC_ATTEN_SWITCH,			new UTL_GDT_PROPERTY( "SW_PortASourceAtten",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port A source atten select"  ) );
  //	RegisterProperty( RF16_GDT_PR_PORTB_SRC_ATTEN_SWITCH,			new UTL_GDT_PROPERTY( "SW_PortBSourceAtten",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Port B source atten select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTA_MSR_MODE_SWITCH,			new UTL_GDT_PROPERTY( "SW_PortARefIncBuffer",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Port A measure scalar, reflect or incident select"  ) );
  RegisterProperty( RF16_GDT_PR_PORTB_MSR_MODE_SWITCH,			new UTL_GDT_PROPERTY( "SW_PortBRefIncBuffer",		GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Port B measure scalar, reflect or incident select"  ) );
  RegisterProperty( RF16_GDT_PR_MEASURE_PORT_MODE_SWITCH,		new UTL_GDT_PROPERTY( "SW_MsrPortMode",				GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Select Port and Mode for Measure"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - PORTS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //
  RegisterProperty( RF_GDT_PR_PORTA_PINNAME,			new UTL_GDT_PROPERTY( "PinAName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Port A pin name"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_PINNAME,			new UTL_GDT_PROPERTY( "PinBName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Port B pin name"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_PINNAME,			new UTL_GDT_PROPERTY( "PinCName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Port C pin name"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_PINNAME,			new UTL_GDT_PROPERTY( "PinDName",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,  "Port D pin name"  ) );
  RegisterProperty( RF_GDT_PR_PORTA_NUM,				new UTL_GDT_PROPERTY( "PortA",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port A numbering" ) );
  RegisterProperty( RF_GDT_PR_PORTA_MODE,				new UTL_GDT_PROPERTY( "PortAMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port A Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTA_LEVEL,				new UTL_GDT_PROPERTY( "PortALevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port A Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTA_FREQUENCY,  		new UTL_GDT_PROPERTY( "PortAFrequency",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Port A Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_NUM,				new UTL_GDT_PROPERTY( "PortB",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port B numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_MODE,				new UTL_GDT_PROPERTY( "PortBMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port B Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_LEVEL,				new UTL_GDT_PROPERTY( "PortBLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port B Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_FREQUENCY,			new UTL_GDT_PROPERTY( "PortBFrequency",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Port B Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_NUM,				new UTL_GDT_PROPERTY( "PortC",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port C numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_MODE,				new UTL_GDT_PROPERTY( "PortCMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port C Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_LEVEL,				new UTL_GDT_PROPERTY( "PortCLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port C Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_FREQUENCY,			new UTL_GDT_PROPERTY( "PortCFrequency", 		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Port C Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_NUM,				new UTL_GDT_PROPERTY( "PortD",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port D numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_MODE,				new UTL_GDT_PROPERTY( "PortDMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port D Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_LEVEL,				new UTL_GDT_PROPERTY( "PortDLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port D Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_FREQUENCY,			new UTL_GDT_PROPERTY( "PortDFrequency",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Port D Frequency"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - GENERATORS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_GEN1_FREQ,			new UTL_GDT_PROPERTY( "Generator1Frequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Generator 1 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_LEVEL,			new UTL_GDT_PROPERTY( "Generator1Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 1 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM1,				new UTL_GDT_PROPERTY( "Generator1_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM2,				new UTL_GDT_PROPERTY( "Generator1_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM3,				new UTL_GDT_PROPERTY( "Generator1_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM4,				new UTL_GDT_PROPERTY( "Generator1_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_FREQ,			new UTL_GDT_PROPERTY( "Generator2Frequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Generator 2 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_LEVEL, 			new UTL_GDT_PROPERTY( "Generator2Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 2 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM1,				new UTL_GDT_PROPERTY( "Generator2_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM2,				new UTL_GDT_PROPERTY( "Generator2_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM3,				new UTL_GDT_PROPERTY( "Generator2_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM4,				new UTL_GDT_PROPERTY( "Generator2_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_FREQ,			new UTL_GDT_PROPERTY( "Generator3Frequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Generator 3 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_LEVEL,			new UTL_GDT_PROPERTY( "Generator3Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 3 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM1,				new UTL_GDT_PROPERTY( "Generator3_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM2,				new UTL_GDT_PROPERTY( "Generator3_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM3,				new UTL_GDT_PROPERTY( "Generator3_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM4,				new UTL_GDT_PROPERTY( "Generator3_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_FREQ,			new UTL_GDT_PROPERTY( "Generator4Frequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Generator 4 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_LEVEL,			new UTL_GDT_PROPERTY( "Generator4Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 4 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_PM1,				new UTL_GDT_PROPERTY( "Generator4_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 4 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_PM2,				new UTL_GDT_PROPERTY( "Generator4_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 4 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_PM3,				new UTL_GDT_PROPERTY( "Generator4_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 4 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_PM4,				new UTL_GDT_PROPERTY( "Generator4_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 4 fourth port module connection"  ) );

  RegisterProperty( RF16_GDT_PR_LO_GEN,				new UTL_GDT_PROPERTY( "GeneratorLOConn",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator first port module connection"  ) );

  RegisterProperty( RF32_GDT_PR_LO_GEN_PM1,			new UTL_GDT_PROPERTY( "GeneratorLO_PM1",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator first port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM2,			new UTL_GDT_PROPERTY( "GeneratorLO_PM2",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator second port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM3,			new UTL_GDT_PROPERTY( "GeneratorLO_PM3",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator third port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM4,			new UTL_GDT_PROPERTY( "GeneratorLO_PM4",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator fourth port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM5,			new UTL_GDT_PROPERTY( "GeneratorLO_PM5",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator fifth port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM6,			new UTL_GDT_PROPERTY( "GeneratorLO_PM6",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator sixth port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM7,			new UTL_GDT_PROPERTY( "GeneratorLO_PM7",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator seventh port module connection"  ) );
  RegisterProperty( RF32_GDT_PR_LO_GEN_PM8,			new UTL_GDT_PROPERTY( "GeneratorLO_PM8",			GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"LO Generator eigth port module connection"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODES
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //
  //	RF16 specific modes
  //
  RegisterProperty( RF16_GDT_PR_PORT_MODE1, 		new UTL_GDT_PROPERTY( "RF16PortMode1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 1"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE2, 		new UTL_GDT_PROPERTY( "RF16PortMode2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 2"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE3, 		new UTL_GDT_PROPERTY( "RF16PortMode3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 3"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE4, 		new UTL_GDT_PROPERTY( "RF16PortMode4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 4"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE5, 		new UTL_GDT_PROPERTY( "RF16PortMode5",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 5"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE6, 		new UTL_GDT_PROPERTY( "RF16PortMode6",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 6"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE7, 		new UTL_GDT_PROPERTY( "RF16PortMode7",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 7"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE8, 		new UTL_GDT_PROPERTY( "RF16PortMode8",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 8"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE9, 		new UTL_GDT_PROPERTY( "RF16PortMode9",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 9"  ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE10, 		new UTL_GDT_PROPERTY( "RF16PortMode10",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 10" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE11, 		new UTL_GDT_PROPERTY( "RF16PortMode11",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 11" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE12, 		new UTL_GDT_PROPERTY( "RF16PortMode12",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 12" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE13, 		new UTL_GDT_PROPERTY( "RF16PortMode13",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 13" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE14, 		new UTL_GDT_PROPERTY( "RF16PortMode14",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 14" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE15, 		new UTL_GDT_PROPERTY( "RF16PortMode15",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 15" ) );
  RegisterProperty( RF16_GDT_PR_PORT_MODE16, 		new UTL_GDT_PROPERTY( "RF16PortMode16",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Mode for Port 16" ) );

  RegisterProperty( RF16_GDT_PR_SRC_MODE1, 			new UTL_GDT_PROPERTY( "RF16SrcMode1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port1"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE2, 			new UTL_GDT_PROPERTY( "RF16SrcMode2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port2"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE3, 			new UTL_GDT_PROPERTY( "RF16SrcMode3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port3"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE4, 			new UTL_GDT_PROPERTY( "RF16SrcMode4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port4"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE5, 			new UTL_GDT_PROPERTY( "RF16SrcMode5",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port5"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE6, 			new UTL_GDT_PROPERTY( "RF16SrcMode6",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port6"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE7, 			new UTL_GDT_PROPERTY( "RF16SrcMode7",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port7"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE8, 			new UTL_GDT_PROPERTY( "RF16SrcMode8",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port8"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE9, 			new UTL_GDT_PROPERTY( "RF16SrcMode9",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port9"  ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE10, 		new UTL_GDT_PROPERTY( "RF16SrcMode10",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port10" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE11, 		new UTL_GDT_PROPERTY( "RF16SrcMode11",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port11" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE12, 		new UTL_GDT_PROPERTY( "RF16SrcMode12",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port12" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE13, 		new UTL_GDT_PROPERTY( "RF16SrcMode13",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port13" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE14, 		new UTL_GDT_PROPERTY( "RF16SrcMode14",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port14" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE15, 		new UTL_GDT_PROPERTY( "RF16SrcMode15",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port15" ) );
  RegisterProperty( RF16_GDT_PR_SRC_MODE16, 		new UTL_GDT_PROPERTY( "RF16SrcMode16",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Source mode for Port16" ) );
 
  RegisterProperty( RF16_GDT_PR_MSR_MODE1, 			new UTL_GDT_PROPERTY( "RF16MsrMode1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port1"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE2, 			new UTL_GDT_PROPERTY( "RF16MsrMode2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port2"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE3, 			new UTL_GDT_PROPERTY( "RF16MsrMode3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port3"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE4, 			new UTL_GDT_PROPERTY( "RF16MsrMode4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port4"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE5, 			new UTL_GDT_PROPERTY( "RF16MsrMode5",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port5"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE6, 			new UTL_GDT_PROPERTY( "RF16MsrMode6",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port6"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE7, 			new UTL_GDT_PROPERTY( "RF16MsrMode7",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port7"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE8, 			new UTL_GDT_PROPERTY( "RF16MsrMode8",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port8"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE9, 			new UTL_GDT_PROPERTY( "RF16MsrMode9",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port9"  ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE10, 		new UTL_GDT_PROPERTY( "RF16MsrMode10",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port10" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE11, 		new UTL_GDT_PROPERTY( "RF16MsrMode11",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port11" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE12, 		new UTL_GDT_PROPERTY( "RF16MsrMode12",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port12" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE13, 		new UTL_GDT_PROPERTY( "RF16MsrMode13",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port13" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE14, 		new UTL_GDT_PROPERTY( "RF16MsrMode14",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port14" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE15, 		new UTL_GDT_PROPERTY( "RF16MsrMode15",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port15" ) );
  RegisterProperty( RF16_GDT_PR_MSR_MODE16, 		new UTL_GDT_PROPERTY( "RF16MsrMode16",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Measure mode for Port16" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - SETUP
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEASURE_SETUP_NAMES,  new UTL_GDT_PROPERTY( "SetupNamesMeasure",  		GDT_PROPERTY_TYPE_ENUM,	NULL,	false,  "Name of Setup for Measure Pins"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_SETUP_MODE,	new UTL_GDT_PROPERTY( "SetupModeMeasure",			GDT_PROPERTY_TYPE_ENUM, NULL,	false,	"Mode for Setup for Measure Pins"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - PORT MODULE (IF)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_IF_GAIN,			new UTL_GDT_PROPERTY( "MeasureIFGain",				GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"IF gain level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_IF_FILTER,		new UTL_GDT_PROPERTY( "MeasureIFFilter",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Filter frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_IF_FILTER_TYPE,	new UTL_GDT_PROPERTY( "MeasureIFFilterType",		GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Filter type for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_PATH_MODE,	new UTL_GDT_PROPERTY( "MeasurePathMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Path mode for measure"  ) );
  RegisterProperty( RF_GDT_PR_HIGH_GAIN_DIGITIZER,	new UTL_GDT_PROPERTY( "HighGainToDigitizerRelay",	GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Connect High Gain output to digitizer"  ) );
  RegisterProperty( RF_GDT_PR_IF_OUTPUT_DIGITIZER,  new UTL_GDT_PROPERTY( "IFOutToDigitizerRelay",		GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Connect IF output to digitizer"  ) );
  RegisterProperty( RF_GDT_PR_IF_OUTPUT_EXTERNAL,	new UTL_GDT_PROPERTY( "IFOutToExternalRelay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect IF output to extern"  ) );
  RegisterProperty( RF_GDT_PR_IF_OUTPUT_MONITOR,	new UTL_GDT_PROPERTY( "IFOutToAnalogMonitorRelay",  GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect IF output to analog monitor"  ) );
  RegisterProperty( RF_GDT_PR_LOG_AMP_DIGITIZER,	new UTL_GDT_PROPERTY( "LogAmpToDigitizerRelay",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect log amp to digitizer"  ) );
  RegisterProperty( RF_GDT_PR_LOG_AMP_ABUS1,		new UTL_GDT_PROPERTY( "LogAmpToABUS1Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect log amp to ABUS1"  ) );
  RegisterProperty( RF_GDT_PR_LOG_AMP_ABUS3,		new UTL_GDT_PROPERTY( "LogAmpToABUS3Relay",			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Connect log amp to ABUS3"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - DIGITIZER
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO,	new UTL_GDT_PROPERTY( "DigDdcIForLOFreqSelect", GDT_PROPERTY_TYPE_ENUM,		  NULL,	true,	  "Select IF or LO frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_CARRIER_FREQ,		new UTL_GDT_PROPERTY( "DigDdcCarrierFreq",		GDT_PROPERTY_TYPE_DOUBLE,	  "Hz",	true,	  "Carrier frequency for digitizer down conversion" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_IF_FREQ,			new UTL_GDT_PROPERTY( "DigDdcIFFreq",			GDT_PROPERTY_TYPE_DOUBLE,	  "Hz",	true,	  "IF frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_LO_FREQ,			new UTL_GDT_PROPERTY( "DigDdcLOFreq",			GDT_PROPERTY_TYPE_DOUBLE,	  "Hz",	true,	  "LO frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_SAMPLES,			new UTL_GDT_PROPERTY( "DigitizerSamples",		GDT_PROPERTY_TYPE_UINT,		  NULL,	true,	  "Number of samples for digitizer"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_SAMPLE_RATE,		new UTL_GDT_PROPERTY( "DigitizerSampleRate",	GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "Sample rate for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_LOW_SAMPLING,		new UTL_GDT_PROPERTY( "Low Sampling",			GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	true,	  "Low sampling mode for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_SYNC_DDC,			new UTL_GDT_PROPERTY( "Sync DDC",				GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	true,	  "Sync DDC mode in digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_UTP_SYNC,			new UTL_GDT_PROPERTY( "UTP Sync",				GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	true,	  "UTP Sync mode in digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_UTP_AVERAGES,		new UTL_GDT_PROPERTY( "DigitizerUTPAverages",	GDT_PROPERTY_TYPE_UINT,		  NULL,	true,	  "UTP averages to use for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_AVERAGE_MODE,		new UTL_GDT_PROPERTY( "DigitizerAverageMode",	GDT_PROPERTY_TYPE_ENUM,		  NULL,	true,	  "Average Mode for Digitizer - shadows measure's mode"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_PRECISION,			new UTL_GDT_PROPERTY( "DigitizerPrecision",		GDT_PROPERTY_TYPE_ENUM,		  NULL,	true,	  "Precision for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER, new UTL_GDT_PROPERTY( "Use Down Converter",  	GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	true,	  "Use Down Converter if checked" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO,   new UTL_GDT_PROPERTY( "DigDdcDecimationRatio",  GDT_PROPERTY_TYPE_UINT,		  NULL,	true,	  "Decimation ratio for digitizer down conversion" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS,	new UTL_GDT_PROPERTY( "DigDdcNumLoops",			GDT_PROPERTY_TYPE_UINT,		  NULL,	true,	  "Number of loops for digitizer down conversion"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_DIGITAL_FILTER,		new UTL_GDT_PROPERTY( "DigitalFilter",			GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "Digital filter used for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_ADC_RATE,			new UTL_GDT_PROPERTY( "DigDdcADCRate",			GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "ADC rate for digitizer down conversion" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_FILTER_FREQ,		new UTL_GDT_PROPERTY( "DigitizerFilterFreq",	GDT_PROPERTY_TYPE_DOUBLE,	  "Hz",	true,	  "Filter frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_FILTER_TYPE,		new UTL_GDT_PROPERTY( "DigitizerFilterType",	GDT_PROPERTY_TYPE_STRING,	  NULL,	false,	  "Filter frequency type for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_CHANNEL,			new UTL_GDT_PROPERTY( "DigitizerChannel",		GDT_PROPERTY_TYPE_STRING,	  NULL,	false,    "Channel for digitizer"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_OVERRANGE,			new UTL_GDT_PROPERTY( "Digitizer Overrange",	GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	false,    "Digitizer overrange indicator"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_STATUS,				new UTL_GDT_PROPERTY( "DigitizerStatus",		GDT_PROPERTY_TYPE_STRING,	  NULL,	false,    "Channel status for digitizer"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_START_TRIGGER,  	new UTL_GDT_PROPERTY( "DigStartTrigger",		GDT_PROPERTY_TYPE_ENUM,		  NULL,	true,	  "Connect or Disconnect Start Trigger for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_START_SYNC_REF,		new UTL_GDT_PROPERTY( "DigStartSyncRef",		GDT_PROPERTY_TYPE_STRING,	  NULL,	true,	  "Start Sync Ref for digitizer" ) );
  RegisterProperty( RF_GDT_PR_ENABLE_QUIET_MODE,			new UTL_GDT_PROPERTY( "Quiet Mode",				GDT_PROPERTY_TYPE_BOOLEAN,    NULL,	true,	  "Enable quiet mode"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - MEASURE SETTINGS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_RESBW_USER_MODE,			new UTL_GDT_PROPERTY( "ResBWUserMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"ResBW or User Mode"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_MODE,					new UTL_GDT_PROPERTY( "MeasureMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FREQUENCY,				new UTL_GDT_PROPERTY( "MeasureFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_LEVEL,					new UTL_GDT_PROPERTY( "MeasureLevel",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_AVERAGE_MODE,			new UTL_GDT_PROPERTY( "MeasureAverageMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Average Mode for Measure - shadows digitizer's mode"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE,		new UTL_GDT_PROPERTY( "MeasureNumberAverages",  GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of samples to average for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SYNC_MODE,				new UTL_GDT_PROPERTY( "Sync Mode",  			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Sync Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SYNC_DDC,				new UTL_GDT_PROPERTY( "Sync DDC  Measure",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Sync DDC mode for measure" ) );
  RegisterProperty( RF_GDT_PR_MEAS_UTP_SYNC,				new UTL_GDT_PROPERTY( "UTP Sync  Measure",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"UTP Sync mode for measure" ) );
  RegisterProperty( RF_GDT_PR_MEAS_DIG_MODE,				new UTL_GDT_PROPERTY( "MeasureDigMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Dig Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_RESBW,					new UTL_GDT_PROPERTY( "ResBandWidth",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Resolution Bandwidth"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SAMPLE_POINTS,			new UTL_GDT_PROPERTY( "SamplePoints",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Sample points for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SAMPLE_FREQUENCY,		new UTL_GDT_PROPERTY( "SampleFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"Sample frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_IF_FREQUENCY,			new UTL_GDT_PROPERTY( "IFFrequency",			GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	false,	"IF frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FOURIER_BIN,				new UTL_GDT_PROPERTY( "FourierBin",				GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Fourier bin for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_UTP,						new UTL_GDT_PROPERTY( "MeasureUTP",				GDT_PROPERTY_TYPE_FLOAT,	"s",	false,  "UTP for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_LO_OFFSET,				new UTL_GDT_PROPERTY( "LOOffset",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"LO Offset for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FILTER_TYPE,				new UTL_GDT_PROPERTY( "FilterType",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Filter type for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FILTER_FREQUENCY,		new UTL_GDT_PROPERTY( "FilterFreq",				GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Filter frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY,      new UTL_GDT_PROPERTY( "DiplexerFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Diplexer frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_OCCUPIED_BW,				new UTL_GDT_PROPERTY( "OccupiedBW",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Occupied BW for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_PERFORMANCE,				new UTL_GDT_PROPERTY( "DigitizerPerformance",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Measurement Performance - Linearity or SNR"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - POWER / 1 PORT VECTOR
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_ONE_PORT_RESULT_TYPE, 	new UTL_GDT_PROPERTY( "MeasureResultType",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Result type for 1 port vector measurement"  ) );
  RegisterProperty( RF_GDT_PR_ONE_PORT_DATA_MODE,		new UTL_GDT_PROPERTY( "MeasureDataMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Data mode for 1 port vector measurement"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_RESULT_RE,		new UTL_GDT_PROPERTY( "MeasureResultRe",			GDT_PROPERTY_TYPE_FLOAT,	"dBm",	false,	"Measure result - Real or Magnitude"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_RESULT_IM,		new UTL_GDT_PROPERTY( "MeasureResultIm",			GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Measure result - Imag or Phase"  ) );
  RegisterProperty( RF_GDT_PR_INVALID_MEASURE,			new UTL_GDT_PROPERTY( "MeasureInvalidMeasure",      GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Invalid value for measurement" ) );
  RegisterProperty( RF_GDT_PR_MEASURE_TIMEOUT,			new UTL_GDT_PROPERTY( "MeasureTimeout",				GDT_PROPERTY_TYPE_FLOAT,	"s",	true,	"Timeout to use for measurement" ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - NOISE MEASURE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //	RegisterProperty( RF_GDT_PR_NOISE_RESULT_TYPE,		new UTL_GDT_PROPERTY( "MeasureNoiseResultType",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Type of measurement result for noise"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_RESULT_FACTOR,		new UTL_GDT_PROPERTY( "MeasureNoiseResultFactor",	GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,  "Measurement noise result - factor"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_RESULT_FIGURE,		new UTL_GDT_PROPERTY( "MeasureNoiseResultFigure",	GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,  "Measurement noise result - figure"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_RESULT_DUT_GAIN,	new UTL_GDT_PROPERTY( "MeasureNoiseResultDutGain",	GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,  "Measurement noise result - DUT gain"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_FREQUENCY,			new UTL_GDT_PROPERTY( "MeasureNoiseFrequency",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Frequency for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_PINS,		new UTL_GDT_PROPERTY( "MeasureNoiseSourcePins",		GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Source Pins for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_DUT_GAIN,			new UTL_GDT_PROPERTY( "MeasureNoiseDUTGain",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"DUT Gain for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_NUM_AVERAGES,	  	new UTL_GDT_PROPERTY( "MeasureNoiseNumAverages",    GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of reading to average for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, 	new UTL_GDT_PROPERTY( "MeasureNoiseSourceFreq",		GDT_PROPERTY_TYPE_DOUBLE,	"Hz",	true,	"Source Frequency for noise measurement"  ) );

  //RegisterProperty( RF_GDT_PR_AWG_TONE1_UP_CONV_CARRIER_I,	new UTL_GDT_PROPERTY( "Tone1AwgUpConvCarrier",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG conversion carrier for Tone1 up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_I,		new UTL_GDT_PROPERTY( "Tone1AwgUpConvQMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"AWG conversion Qmode for Tone1 for up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE2_UP_CONV_CARRIER_I,	new UTL_GDT_PROPERTY( "Tone2AwgUpConvCarrier",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG conversion carrier for Tone2 up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_I,		new UTL_GDT_PROPERTY( "Tone2AwgUpConvQMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"AWG conversion Qmode for Tone2 for up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_OFFSET_I,		new UTL_GDT_PROPERTY( "WaveformIOffset",		GDT_PROPERTY_TYPE_UINT,		"dB",	true,	"Waveform offset for I"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_SAMPLES_I,		new UTL_GDT_PROPERTY( "WaveformISamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform samples for I"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_OFFSET_Q,		new UTL_GDT_PROPERTY( "WaveformQOffset",		GDT_PROPERTY_TYPE_UINT,		"dB",	true,	"Waveform offset for Q"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_SAMPLES_Q,		new UTL_GDT_PROPERTY( "WaveformQSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform samples for Q"  ) );
  //RegisterProperty( RF_GDT_PR_MEAS_BIN,						new UTL_GDT_PROPERTY( "MeasureBin",					GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Bin for Measure"  ) );

  // Create and register an operation. Again, the ID is passed to the constructor.
  RegisterOperation( RF_GDT_OP_INITIALIZE,		new UTL_GDT_OPERATION ( "Initialize RF" ) );
  RegisterOperation( RF_GDT_OP_TERMINATE,		new UTL_GDT_OPERATION ( "Terminate This Pin" ) );
  
  //	tone A
  //
  RegisterOperation( RF_GDT_OP_SELECT_SEQ_WFRM_A,	new UTL_GDT_OPERATION ( "Select Waveform A" ) );
  RegisterOperation( RF_GDT_OP_PREPARE_A,		new UTL_GDT_OPERATION ( "Prepare A" ) );
  RegisterOperation( RF_GDT_OP_START_IMMEDIATE_A,	new UTL_GDT_OPERATION ( "Start AWG A" ) );
  //	RegisterOperation( RF_GDT_OP_START_SYNC_A,	new UTL_GDT_OPERATION ( "Start with Sync A" ) );
  RegisterOperation( RF_GDT_OP_STOP_AWG_A,		new UTL_GDT_OPERATION ( "Stop AWG A" ) );
  
  //	tone B
  //
  RegisterOperation( RF_GDT_OP_SELECT_SEQ_WFRM_B,	new UTL_GDT_OPERATION ( "Select Waveform B" ) );
  RegisterOperation( RF_GDT_OP_PREPARE_B,		new UTL_GDT_OPERATION ( "Prepare B" ) );
  RegisterOperation( RF_GDT_OP_START_IMMEDIATE_B,	new UTL_GDT_OPERATION ( "Start AWG B" ) );
  //	RegisterOperation( RF_GDT_OP_START_SYNC_B,	new UTL_GDT_OPERATION ( "Start with Sync B" ) );
  RegisterOperation( RF_GDT_OP_STOP_AWG_B,		new UTL_GDT_OPERATION ( "Stop AWG B" ) );
  
  //	digitizer
  //
  RegisterOperation( RF_GDT_OP_READ_POWER,		new UTL_GDT_OPERATION ( "Read Power" ) );
  RegisterOperation( RF_GDT_OP_READ_ONE_PORT_VECTOR,	new UTL_GDT_OPERATION ( "Read 1 Port Vector" ) );
  RegisterOperation( RF_GDT_OP_NOISE_TERMINATION,	new UTL_GDT_OPERATION ( "Termination" ) );
  RegisterOperation( RF_GDT_OP_NOISE_Y_FACTOR,		new UTL_GDT_OPERATION ( "Y Factor" ) );
  
#if 0
  RegisterOperation( RF_GDT_OP_GPIB_SEND_A,		new UTL_GDT_OPERATION ( "Send A" ) );
  RegisterOperation( RF_GDT_OP_GPIB_SEND_B,		new UTL_GDT_OPERATION ( "Send B" ) );
#endif
  
  InitializeSpecific();		//	defined by each physical driver GDT instrument
  
  return 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::InitializeSpecific() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//	example for physical RF drivers, not used by RF generic
//
void UTL_RF_GDT_Instrument::InitializeSpecific( void )
{	
	//	register all the GDT panels for the hardware type
	RegisterPanel( RF_NAME, RF_GDT_PANEL_SOURCE_A,		new UTL_GDT_PANEL( "GDT_RF_Link_1", "RF_toneA.xml", "RF",         GetHardwareType() ) ); 
	RegisterPanel( RF_NAME, RF_GDT_PANEL_SOURCE_B,		new UTL_GDT_PANEL( "GDT_RF_Link_2", "RF_toneB.xml", "RF",         GetHardwareType() ) ); 
	RegisterPanel( RF_NAME, RF_GDT_PANEL_PORT_MODULE,	new UTL_GDT_PANEL( "GDT_RF_Link_3", "RF_port_module.xml", "RF",   GetHardwareType() ) ); 
	RegisterPanel( RF_NAME, RF_GDT_PANEL_IF_DIGITIZER,  new UTL_GDT_PANEL( "GDT_RF_Link_4", "RF_if_digitizer.xml", "RF",  GetHardwareType() ) ); 

 	//	register all possible enum values for this physical GDT instrument

	//	one port vector data mode
	//
	StringS1D 	dataMode( 2 ) ;
	dataMode[ 0 ] = "RF_DATA_CALIBRATED";
	dataMode[ 1 ] = "RF_DATA_RAW";
	LoadEnum( RF_GDT_PR_ONE_PORT_DATA_MODE, 0, dataMode[ 0 ], RF_DATA_CALIBRATED );
	LoadEnum( RF_GDT_PR_ONE_PORT_DATA_MODE, 1, dataMode[ 1 ], RF_DATA_RAW );

	//	measure filter
	//
	StringS1D 	measFilter( 3 ) ;
	measFilter[ 0 ] = "RF_FILTER_BAND_PASS";
	measFilter[ 1 ] = "RF_FILTER_LOW_PASS";
	LoadEnums( RF_GDT_PR_MEAS_FILTER_TYPE, measFilter );

	//	frequency type
	//
	StringS1D 	frequencyType( 2 ) ;
	frequencyType[ 0 ] = "RF_IF_FREQUENCY";
	frequencyType[ 1 ] = "RF_LO_FREQUENCY";
	LoadEnums( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO, frequencyType );

	//	awg connection mode
	//
	StringS1D 	connectMode( 4 ) ;
	connectMode[ 0 ] = "RF_MODULATION_I";
	connectMode[ 1 ] = "RF_MODULATION_Q";
	connectMode[ 2 ] = "RF_MODULATION_I_Q";
	connectMode[ 3 ] = "CONNECT_OFF";
	LoadEnums( RF_GDT_PR_TONE1_AWG_CONNECT_MODE, connectMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_CONNECT_MODE, connectMode );

	//	jump mode
	//	modulation mode
	//
	StringS1D 	modulationMode( 3 ) ;
	modulationMode[ 0 ] = "RF_MODULATION_I";
	modulationMode[ 1 ] = "RF_MODULATION_Q";
	modulationMode[ 2 ] = "RF_MODULATION_I_Q";
	LoadEnums( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, modulationMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_MODULATION_MODE, modulationMode );

	//	jump mode
	//
	StringS1D 	jumpMode( 2 ) ;
	jumpMode[ 0 ] = "DSP_JUMP_IMMEDIATE";
	jumpMode[ 1 ] = "DSP_JUMP_SEAMLESS";
	LoadEnums( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, jumpMode );
	LoadEnums( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, jumpMode );
	LoadEnums( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, jumpMode );
	LoadEnums( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, jumpMode );

	//	Q mode
	//
	StringS1D 	QMode( 2 ) ;
	QMode[ 0 ] = "DSP_Q_NORMAL";
	QMode[ 1 ] = "DSP_Q_INVERTED";
	LoadEnums( RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE, QMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE, QMode );

	//	measure type
	//
	StringS1D 	measureType( 2 ) ;
	measureType[ 0 ] = "RESBW";
	measureType[ 1 ] = "USER";
	LoadEnums( RF_GDT_PR_MEAS_RESBW_USER_MODE, measureType );

	//	port numbering
	//
	StringS1D 	portNum( 8 ) ;
	portNum[ 0 ] = "RF32_1";
	portNum[ 1 ] = "RF32_3";
	portNum[ 2 ] = "RF32_5";
	portNum[ 3 ] = "RF32_7";
	portNum[ 4 ] = "RF32_2";
	portNum[ 5 ] = "RF32_4";
	portNum[ 6 ] = "RF32_6";
	portNum[ 7 ] = "RF32_8";
	LoadEnums( RF_GDT_PR_PORTA_NUM, portNum );

	portNum[ 0 ] = "RF32_9";
	portNum[ 1 ] = "RF32_11";
	portNum[ 2 ] = "RF32_13";
	portNum[ 3 ] = "RF32_15";
	portNum[ 4 ] = "RF32_10";
	portNum[ 5 ] = "RF32_12";
	portNum[ 6 ] = "RF32_14";
	portNum[ 7 ] = "RF32_16";
	LoadEnums( RF_GDT_PR_PORTB_NUM, portNum );

	portNum[ 0 ] = "RF32_17";
	portNum[ 1 ] = "RF32_19";
	portNum[ 2 ] = "RF32_21";
	portNum[ 3 ] = "RF32_23";
	portNum[ 4 ] = "RF32_18";
	portNum[ 5 ] = "RF32_20";
	portNum[ 6 ] = "RF32_22";
	portNum[ 7 ] = "RF32_24";
	LoadEnums( RF_GDT_PR_PORTC_NUM, portNum );

	portNum[ 0 ] = "RF32_25";
	portNum[ 1 ] = "RF32_27";
	portNum[ 2 ] = "RF32_29";
	portNum[ 3 ] = "RF32_31";
	portNum[ 4 ] = "RF32_26";
	portNum[ 5 ] = "RF32_28";
	portNum[ 6 ] = "RF32_30";
	portNum[ 7 ] = "RF32_32";
	LoadEnums( RF_GDT_PR_PORTD_NUM, portNum );

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF_GDT_Instrument::GetProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	Pass the instrument state to the GDT properties.
//	The PinML that the GDT passes is created at run time out of the 
//	channels it is interested in. They are typically stored in the first 
//	active site, but we do not want to impose such a limitation.
//	There is a service that can create such a PinML out of an 
//	array of tester resources. The pin and data iterators used by the
//	driver infrastructure know how to handle such PinMLs.
//	All pin-based instrument Get APIs return M1D types and the GDT 
//	property Set APIs should accept PinML and M1D types or single-site
//	types along with a pin index and a site. The latter can be used also
//	for non-pin-based instruments.
//
//	Note that such a call will be made for each hardware type of the pins of
//	interest. This is because each hardware type may imply a different set of 
//	properties to get. The GDT infrastructure must provide a way for this code
//	to find out if a given property is applicable to the hardware type and its
//	XML respectively and only then the corresponding instrument APIs should be
//	called.
//
void UTL_RF_GDT_Instrument::GetProperties (const PinML& pins)
{
	// Read the data from the driver and pass it to GDT only for the 
	// properties that are valid for the current XML/HW type:
	//

	// Pin site loops are necessary if a GUI property needs to be modified 
	// specifically based on M1D data read from the instrument. This can be 
	// graying/ungraying out, recalculation, coloring, etc.
	//

#if 0
	printf( "\n *****     Calling RF GDT GetProperties() :  Pins = " );
	pins.Print();
#endif

#if 0
	static int waitHere = 1;
	while ( waitHere )
	{
		sleep( 5 );
	}
#endif

#if 0
  // check if all properties exist
	//
	std::cout << "\n*************** Number of Properties " << NUM_RF_GDT_PROPERTIES << "++++++++++++++++++++++++++++++++++++++++++" <<std::endl;
  for (short property_id = 0 ; property_id <  NUM_RF_GDT_PROPERTIES; property_id++)
  {
	  if ( PropertyExists( property_id ) )
	  {
		  std::cout << "PROPERTY " << property_id << " " << (EnumS<RF_GDT_PR>(property_id)).GetText() << std::endl;
	  }
	  else
	  {
		  std::cout << "PROPERTY " << property_id << "  : ### NOT FOUND ####" << std::endl;
	  }
  }

#endif
  
  
  	// get list of available setups and current setup
	//
	StringS1D	setups		= UTL_RF::GetSetups();
	int			numSetups 	= setups.GetSize();
	int			npins 		= pins.GetNumPins();
        std::string 		setup[ 2 ];
	RFSetupModeS2D	setupMode( 2, npins );
	if ( numSetups > 0 )
	{
		for (short type = RF_SETUP_SRC; type <= RF_SETUP_MSR; type++)
		{
			setup[ type - 1 ] = RFSetupManager->GetSetupName( type );
			if ( ! setup[ type - 1 ].empty() )
			{
				for (short index = 0 ; index < npins ; index++)
				{
					if ( RFSetupManager->SelectPin( pins[ index ], type, false ) )
					{
						setupMode[ type - 1 ][ index ] = RFSetupManager->GetSetupMode( type );
					}
				}
			}
		}
	}

	const SiteIter isite = ActiveSites.Begin();			//	only one site at a time passes into GetProperties

	// check pins
	//
	BoolS1D		pinUsingSource		( npins, false );
	BoolS1D		pinUsingToneA		( npins, false );		//	RF_SOURCE_CW
	BoolS1D		pinUsing2Tone		( npins, false );		//	RF_SOURCE_2TONE
	BoolS1D		pinUsingMod			( npins, false );		//	RF_SOURCE_MOD
	BoolS1D		pinUsing2Mod		( npins, false );		//	RF_SOURCE_2TONE_MOD
	BoolS1D		pinUsingCWMod		( npins, false );		//	RF_SOURCE_2TONE_CW_MOD
	BoolS1D		pinDoingNoise		( npins, false );		//	RF_SOURCE_NOISE
    BoolS1D		pinDoingMeasure		( npins, false );		//	RF_MEASURE
    BoolS1D		pinDoingMeasVector	( npins, false );		//	RF_MEASURE_VECTOR

	BoolS1D		pinUsingModSrc1		( npins, false );		//	First source is modulated
	BoolS1D		pinUsingModSrc2		( npins, false );		//	Second source is modulated

        std::string	setupStrs[ 2 ];
	for (int type = RF_SETUP_SRC; type <=  RF_SETUP_MSR; type++)
	{
		StringS1D	setupStr( npins );
		if ( ! setup[ type - 1 ].empty() )
		{
			for ( int pin_index = 0; pin_index < npins; pin_index++ )
			{
				bool			foundSource = false;
				RFSetupModeS	locSetup	= setupMode[ type - 1 ][ pin_index ];

				setupStr[ pin_index ] = locSetup.GetText();
				int spot = setupStr[ pin_index ].Find( "::" );
				if ( spot > 0 )
				{
					setupStr[ pin_index ].Erase( 0, spot + 2 );
				}
				setupStrs[ type - 1 ] = setupStr[ pin_index ];
				if ( locSetup & RF_SETUP_SOURCE )
				{
					RFSetupModeS	srcSetup = (RFSetupModeS)( locSetup & ~RF_SETUP_MEASURE );

					if ( ((srcSetup & RF_SOURCE_CW) 			== RF_SOURCE_CW) 
						|| ((srcSetup & RF_SOURCE_MOD)			== RF_SOURCE_MOD) )
					{
						pinUsingSource[ pin_index ] = true; 
						pinUsingToneA [ pin_index ] = true; 
						foundSource = true;
					}
					if ( ((srcSetup & RF_SOURCE_2TONE) 			== RF_SOURCE_2TONE) 
						|| ((srcSetup & RF_SOURCE_2TONE_MOD)	== RF_SOURCE_2TONE_MOD)
						|| ((srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
					{
						pinUsingSource[ pin_index ] = true; 
						pinUsingToneA [ pin_index ] = true; 
						pinUsing2Tone [ pin_index ] = true; 
						foundSource = true;
					}
					if ( ((srcSetup & RF_SOURCE_MOD)			== RF_SOURCE_MOD) 
						|| ((srcSetup & RF_SOURCE_2TONE_MOD)	== RF_SOURCE_2TONE_MOD)
						|| ((srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsingMod    [ pin_index ] = true; 
						pinUsingModSrc1[ pin_index ] = true; 	//	mod 1st only
						foundSource = true;
					}
					if ( (srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsing2Tone  [ pin_index ] = true; 
						pinUsingCWMod  [ pin_index ] = true; 
						pinUsingModSrc2[ pin_index ] = true; 	//	mod 2nd only
						foundSource = true;
					}
					if ( (srcSetup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsing2Tone  [ pin_index ] = true; 
						pinUsing2Mod   [ pin_index ] = true; 
						pinUsingModSrc1[ pin_index ] = true; 	//	mod both
						pinUsingModSrc2[ pin_index ] = true; 
						foundSource = true;
					}
					if ( ! foundSource && ((srcSetup & RF_SOURCE_NOISE) == RF_SOURCE_NOISE) )
					{
						pinDoingNoise[ pin_index ] = true; 
					}
				}
				if ( (locSetup & RF_MEASURE_VECTOR) == RF_MEASURE_VECTOR )
				{
					pinDoingMeasVector[ pin_index ] = true; 
				}
				if ( locSetup & RF_SETUP_MEASURE )
				{
					pinDoingMeasure[ pin_index ] = true; 
				}
			}
		}
	}

#if 0
	std::cout << "\t  ####### Source  Setup : " << setup[ 0 ] << std::endl;
	std::cout << "\t  ####### Measure Setup : " << setup[ 1 ] << std::endl;
	
#if 0
	printf( "\n\t Source  Setup Mode   %s\n", 	  	setupStrs[ 0 ].c_str() );
	printf( "\t Measure Setup Mode   %s\n", 	 	setupStrs[ 1 ].c_str() );
#endif
	IO.Print( IO.Stdout, "\t ------------------------------\n"                     );
	IO.Print( IO.Stdout, "\t pinUsingSource       : %6d\n", 	pinUsingSource     );
	IO.Print( IO.Stdout, "\t pinUsingToneA        : %6d\n", 	pinUsingToneA      );
	IO.Print( IO.Stdout, "\t pinUsing2Tone        : %6d\n", 	pinUsing2Tone      );
	IO.Print( IO.Stdout, "\t pinDoingNoise        : %6d\n\n",   pinDoingNoise      );

	IO.Print( IO.Stdout, "\t pinUsingMod          : %6d\n", 	pinUsingMod        );
	IO.Print( IO.Stdout, "\t pinUsing2Mod         : %6d\n", 	pinUsing2Mod       );
	IO.Print( IO.Stdout, "\t pinUsingCWMod        : %6d\n", 	pinUsingCWMod      );
	IO.Print( IO.Stdout, "\t pinUsingModSrc1      : %6d\n", 	pinUsingModSrc1    );
	IO.Print( IO.Stdout, "\t pinUsingModSrc2      : %6d\n\n",   pinUsingModSrc2    );

	IO.Print( IO.Stdout, "\t pinDoingMeasure      : %6d\n",	    pinDoingMeasure    );
	IO.Print( IO.Stdout, "\t pinDoingMeasVector   : %6d\n\n",   pinDoingMeasVector );
#endif

	updatingGDT = true;

	//###################################################################################################################################################################################################
	//
	//	Source Setup information
	//
	//###################################################################################################################################################################################################
	//	
	//	list of setups
	//
	if ( PropertyExists( RF_GDT_PR_SOURCE_SETUP_NAMES ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_SOURCE_SETUP_NAMES, pins, StringS1D( npins, NOTHING_SELECTED ) );
		LoadEnums( RF_GDT_PR_SOURCE_SETUP_NAMES, setups );
		for ( int setup_index = 0 ; setup_index < setups.GetSize() ; setup_index++ )
		{
			if ( setups[ setup_index ] == setup[ 0 ].c_str() )
			{
				for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
				{
					if ( setupMode[0][pin_index] & RF_SETUP_SOURCE )
					{
						SetPropertyValueStringM( RF_GDT_PR_SOURCE_SETUP_NAMES,	pins[pin_index], setup[0].c_str() );
					}
				}
			}
		}
	}

	//	setup mode
	//
	if( PropertyExists( RF_GDT_PR_SOURCE_SETUP_MODE ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_SOURCE_SETUP_MODE, pins, StringS1D( npins, NOTHING_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( setupMode[0][pin_index] & RF_SETUP_SOURCE )
			{
				RFSetupModeS  srcMode = (RFSetupModeS)( setupMode[0][pin_index] & ~( RF_MEASURE | RF_SETUP_VECTOR ) ); 

				StringS str = RFSetupModeS( srcMode ).GetText();
				int spot = str.Find( "::" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 2 );
				}
				SetPropertyValueStringM( RF_GDT_PR_SOURCE_SETUP_MODE, pins[pin_index], str );
			}
			else
			{
				SetPropertyValueStringM( RF_GDT_PR_SOURCE_SETUP_MODE, pins[pin_index], NO_PORT_SOURCE );
			}
		}
	}

	//	resource mode
	//
	if( PropertyExists( RF_GDT_PR_SOURCE_SETUP_GEN_MODE ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_SOURCE_SETUP_GEN_MODE, pins, StringS1D( npins, NOTHING_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{				
			if ( setupMode[0][pin_index] & RF_SETUP_SOURCE )
			{
				StringS str = UTL_RF::GetResourceMode( pins[ pin_index ] ).GetText();
				int spot = str.Find( "::" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 2 );
				}
				SetPropertyValueStringS( RF_GDT_PR_SOURCE_SETUP_GEN_MODE, pin_index, *isite, str );
			}
			else
			{
				SetPropertyValueStringM( RF_GDT_PR_SOURCE_SETUP_GEN_MODE, pins[pin_index], NO_PORT_SOURCE );
			}
		}
	}

	//###################################################################################################################################################################################################
	//
	// TONES - AWGs information
	//
	//###################################################################################################################################################################################################
	//	
	//	AWG channel info
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_CHANNEL_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_CHANNEL_I exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_AWG_TONE1_CHANNEL_I, pins, StringM1D( npins, NO_PIN_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins		= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
					utl_IPinMLIter		iterAwgPin	= iAwgPins.Begin();
					const char *rName       		= iterAwgPin->GetResourceName();
    				SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_CHANNEL_I, pin_index, *isite, rName );
				}
			}
		}
	}
    if (PropertyExists(RF_GDT_PR_AWG_TONE1_CHANNEL_Q))
    {
        //	printf( "\t RF_GDT_PR_AWG_TONE1_CHANNEL_Q exists\n" );
        SetPropertyValueStringM1D(RF_GDT_PR_AWG_TONE1_CHANNEL_Q, pins, StringM1D(npins, NO_PIN_SELECTED));
        for (int pin_index = 0; pin_index < npins; pin_index++)
        {
            if (RFSetupManager->SelectPin(pins[pin_index], RF_SETUP_SOURCE, false))
            {
                PinML awgPins = RFSetupManager->GetAWGPins(RF_MODULATION_Q, RF_TONE_1);
                if (awgPins.GetNumPins() > 0)
                {
                    const utl_IPinML iAwgPins = UTL_GetInternalPinML(awgPins);
                    utl_IPinMLIter iterAwgPin = iAwgPins.Begin();
                    const char *rName = iterAwgPin->GetResourceName();
                    SetPropertyValueStringS(RF_GDT_PR_AWG_TONE1_CHANNEL_Q, pin_index, *isite, rName);

                }
            }
        }
    }
    if (PropertyExists(RF_GDT_PR_AWG_TONE2_CHANNEL_I))
    {
        //	printf( "\t RF_GDT_PR_AWG_TONE2_CHANNEL_I exists\n" );
        SetPropertyValueStringM1D(RF_GDT_PR_AWG_TONE2_CHANNEL_I, pins, StringM1D(npins, NO_PIN_SELECTED));
        for (int pin_index = 0; pin_index < npins; pin_index++)
        {
            if (RFSetupManager->SelectPin(pins[pin_index], RF_SETUP_SOURCE, false))
            {
                PinML awgPins = RFSetupManager->GetAWGPins(RF_MODULATION_I, RF_TONE_2);
                if (awgPins.GetNumPins() > 0)
                {
                    const utl_IPinML iAwgPins = UTL_GetInternalPinML(awgPins);
                    utl_IPinMLIter iterAwgPin = iAwgPins.Begin();
                    const char *rName = iterAwgPin->GetResourceName();
                    SetPropertyValueStringS(RF_GDT_PR_AWG_TONE2_CHANNEL_I, pin_index, *isite, rName);
                }

            }
        }
    }
    if (PropertyExists(RF_GDT_PR_AWG_TONE2_CHANNEL_Q))
    {
        //	printf( "\t RF_GDT_PR_AWG_TONE2_CHANNEL_Q exists\n" );
        SetPropertyValueStringM1D(RF_GDT_PR_AWG_TONE2_CHANNEL_Q, pins, StringM1D(npins, NO_PIN_SELECTED));
        for (int pin_index = 0; pin_index < npins; pin_index++)
        {
            if (RFSetupManager->SelectPin(pins[pin_index], RF_SETUP_SOURCE, false))
            {
                PinML awgPins = RFSetupManager->GetAWGPins(RF_MODULATION_Q, RF_TONE_2);
                if (awgPins.GetNumPins() > 0)
                {
                    const utl_IPinML iAwgPins = UTL_GetInternalPinML(awgPins);
                    utl_IPinMLIter iterAwgPin = iAwgPins.Begin();
                    const char *rName = iterAwgPin->GetResourceName();
                    SetPropertyValueStringS(RF_GDT_PR_AWG_TONE2_CHANNEL_Q, pin_index, *isite, rName);

                }
            }
        }
    }

    // sample rate
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	sampleRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_I, pins[ pin_index ], sampleRate[ 0 ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	sampleRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE1_SAMPLE_RATE_Q, pins[pin_index], sampleRate[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	sampleRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I, pins[pin_index], sampleRate[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	sampleRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_Q, pins[pin_index], sampleRate[ 0 ] );
		}
	}

  // converter rate
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_CONERTER_RATE_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	converterRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, awgPins, converterRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_I, pins[ pin_index ], converterRate[ 0 ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	converterRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, awgPins, converterRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE1_CONVERTER_RATE_Q, pins[pin_index], converterRate[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	converterRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, awgPins, converterRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_I, pins[pin_index], converterRate[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D	converterRate( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, awgPins, converterRate );
				}
			}
			SetPropertyValueFloatM( RF_GDT_PR_AWG_TONE2_CONVERTER_RATE_Q, pins[pin_index], converterRate[ 0 ] );
		}
	}

	// filter frequency
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_FILTER_FREQ_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D		  filterFreq( npins );
			DSPFilterTypeM1D  filterType( npins, DSP_FILTER_BYPASS );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );	
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, awgPins, filterFreq );
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  awgPins, filterType );
				}
			}
			SetPropertyValueFloatM ( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_I, pins[pin_index], filterFreq[ 0 ] );
			switch( filterType[ *isite ][ 0 ] )
			{
				case	DSP_FILTER_LOW_PASS :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_I, pin_index, *isite, " LowPass" );
					break;
				case	DSP_FILTER_BYPASS :
				default 				  :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_I, pin_index, *isite, " ByPass" );
					break;
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D		  filterFreq( npins );
			DSPFilterTypeM1D  filterType( npins, DSP_FILTER_BYPASS );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );	
				if ( awgPin.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
				}
			}
			SetPropertyValueFloatM ( RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q, pins[pin_index], filterFreq[ 0 ] );
			switch( filterType[ *isite ][ 0 ] )
			{
				case	DSP_FILTER_LOW_PASS :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_Q, pin_index, *isite, " LowPass" );
					break;
				case	DSP_FILTER_BYPASS :
				default 				  :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_FILTER_TYPE_Q, pin_index, *isite, " ByPass" );
					break;
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_FILTER_FREQ_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D		  filterFreq( npins );
			DSPFilterTypeM1D  filterType( npins, DSP_FILTER_BYPASS );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPin.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
				}
			}
			SetPropertyValueFloatM ( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_I, pins[pin_index], filterFreq[ 0 ] );
			switch( filterType[ *isite ][ 0 ] )
			{
				case	DSP_FILTER_LOW_PASS :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_I, pin_index, *isite, " LowPass" );
					break;
				case	DSP_FILTER_BYPASS :
				default 				  :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_I, pin_index, *isite, " ByPass" );
					break;
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_FILTER_FREQ_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			FloatM1D		  filterFreq( npins );
			DSPFilterTypeM1D  filterType( npins, DSP_FILTER_BYPASS );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );	
				if ( awgPin.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
					DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
				}
			}
			SetPropertyValueFloatM ( RF_GDT_PR_AWG_TONE2_FILTER_FREQ_Q, pins[pin_index], filterFreq[ 0 ] );
			switch( filterType[ *isite ][ 0 ] )
			{
				case	DSP_FILTER_LOW_PASS :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_Q, pin_index, *isite, " LowPass" );
					break;
				case	DSP_FILTER_BYPASS :
				default 				  :
					SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_FILTER_TYPE_Q, pin_index, *isite, " ByPass" );
					break;
			}
		}
	}

	// interpolation ratio
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_I, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_HW_Q, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_I, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_HW_Q, pins[pin_index], intrpRatio[ 0 ] );
		}
	}

	// interpolation ratio
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO_SW, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_I, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO_SW, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_SW_Q, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO_SW, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_I, pins[pin_index], intrpRatio[ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM1D	intrpRatio( npins );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO_SW, awgPins, intrpRatio );
				}
			}
			SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_SW_Q, pins[pin_index], intrpRatio[ 0 ] );
		}
	}

	//	common mode offset
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_CMOFFSET_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_CMOFFSET_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	cmOffset = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGCommonModeOffset( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_CMOFFSET_I, pin_index, *isite, cmOffset[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_CMOFFSET_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	cmOffset = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGCommonModeOffset( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q, pin_index, *isite, cmOffset[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_CMOFFSET_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_CMOFFSET_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	cmOffset = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGCommonModeOffset( pins[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_CMOFFSET_I, pin_index, *isite, cmOffset[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_CMOFFSET_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	cmOffset = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGCommonModeOffset( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q, pin_index, *isite, cmOffset[ *isite ] );
		}
	}

	//	analog gain
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_GAIN_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_GAIN_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	analogGain = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_GAIN_I, pin_index, *isite, analogGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_GAIN_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_GAIN_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	analogGain = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_GAIN_Q, pin_index, *isite, analogGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_GAIN_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_GAIN_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	analogGain = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_2 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_GAIN_I, pin_index, *isite, analogGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_GAIN_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_GAIN_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	analogGain = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_2 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_GAIN_Q, pin_index, *isite, analogGain[ *isite ] );
		}
	}

	//	pattern gain
	//
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	dspGain = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I, pin_index, *isite, dspGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	dspGain = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_1 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q, pin_index, *isite, dspGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	dspGain = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_2 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I, pin_index, *isite, dspGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	dspGain = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGGain( pins[ pin_index ], DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_2 ) : 1.0;
			SetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q, pin_index, *isite, dspGain[ *isite ] );
		}
	}

	// enable modulation
	//
	BoolM1D	 modState( npins, false );
	for (int pin_index = 0; pin_index < npins; pin_index++)
	{
		modState.SetValue( pin_index, UTL_RF::GetModulationState( pins[ pin_index ] ) );		//	enabled or disabled
	}

	if( PropertyExists( RF_GDT_PR_ENABLE_MODULATION_A ) )
	{
		//	printf( "\t RF_GDT_PR_ENABLE_MODULATION_A exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingModSrc1[ pin_index ] && modState[ *isite ][ pin_index ] )
			{
			  SetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_A, pin_index, *isite, 1 );
			  SetPropertyValueBoolS( RF_GDT_PR_CONNECT_SOURCEA, 	pin_index, *isite, CONNECT_OFF );
			}
			else
			{
			  SetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_A, pin_index, *isite, 0 );
			  SetPropertyValueBoolS( RF_GDT_PR_CONNECT_SOURCEA, 	pin_index, *isite, CONNECT_ON );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_ENABLE_MODULATION_B ) )
	{
		//	printf( "\t RF_GDT_PR_ENABLE_MODULATION_B exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingModSrc2[ pin_index ] && modState[ *isite ][ pin_index ] )
			{
				SetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_B, pin_index, *isite, 1 );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_SOURCEB, 	  pin_index, *isite, CONNECT_OFF );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_B, pin_index, *isite, 0 );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_SOURCEB, 	  pin_index, *isite, CONNECT_ON  );
			}
		}
	}

	// AWG I & Q connections
	//
	if( PropertyExists( RF_GDT_PR_TONE1_CONNECT_MOD_I ) && PropertyExists( RF_GDT_PR_TONE1_CONNECT_MOD_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_CONNECT_MOD_I & Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			ConnectStateM  modConnI  = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : CONNECT_OFF;
			ConnectStateM  modConnQ  = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : CONNECT_OFF;

			//bool	oneSideOn = false;
			if ( pinUsingModSrc1[ pin_index ] && modState[ *isite ][ pin_index ] && ( modConnI[ *isite ] == CONNECT_ON ) )
			{
				//	printf( "\t $$$$ Tone 1 I : ON\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE1_CONNECT_MOD_I, pin_index, *isite, CONNECT_ON  );
				//oneSideOn = true;
			}
			else
			{
				//	printf( "\t $$$$ Tone 1 I : OFF\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE1_CONNECT_MOD_I, pin_index, *isite, CONNECT_OFF );
			}
			if ( pinUsingModSrc1[ pin_index ] && modState[ *isite ][ pin_index ] && ( modConnQ[ *isite ] == CONNECT_ON ) )
			{
				//	printf( "\t $$$$ Tone 1 Q : ON\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE1_CONNECT_MOD_Q, pin_index, *isite, CONNECT_ON  );
				//oneSideOn = true;
			}
			else
			{
				//	printf( "\t $$$$ Tone 1 Q : OFF\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE1_CONNECT_MOD_Q, pin_index, *isite, CONNECT_OFF );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_CONNECT_MOD_I ) && PropertyExists( RF_GDT_PR_TONE2_CONNECT_MOD_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_CONNECT_MOD_I & Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			ConnectStateM  modConnI  = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : CONNECT_OFF;		//	
			ConnectStateM  modConnQ  = pinUsingModSrc2[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : CONNECT_OFF;		//	

			//bool	oneSideOn = false;
			if ( pinUsingModSrc2[ pin_index ] && modState[ *isite ][ pin_index ] && ( modConnI[ *isite ] == CONNECT_ON ) )
			{
				//	printf( "\t $$$$ Tone 2 I : ON\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE2_CONNECT_MOD_I, pin_index, *isite, CONNECT_ON );
				//oneSideOn = true;
			}
			else
			{
				//	printf( "\t $$$$ Tone 2 I : OFF\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE2_CONNECT_MOD_I, pin_index, *isite, CONNECT_OFF );
			}
			if ( pinUsingModSrc2[ pin_index ] && modState[ *isite ][ pin_index ] && ( modConnQ[ *isite ] == CONNECT_ON ) )
			{
				//	printf( "\t $$$$ Tone 2 Q : ON\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE2_CONNECT_MOD_Q, pin_index, *isite, CONNECT_ON );
				//oneSideOn = true;
			}
			else
			{
				//	printf( "\t $$$$ Tone 2 Q : OFF\n\n" );
				SetPropertyValueBoolS( RF_GDT_PR_TONE2_CONNECT_MOD_Q, pin_index, *isite, CONNECT_OFF );
			}
		}
	}


	// generator A id
	//
	if ( PropertyExists( RF_GDT_PR_GENERATOR_A_ID ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_GENERATOR_A_ID, pins, StringM1D( npins, NO_PIN_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( pinUsingSource[ pin_index ] )
			{
				RFGeneratorM1D generator(1);
				RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_ID_TONE_1, pins[pin_index], generator );

				StringS str = generator[ 0 ].GetText();
				int spot = str.RFind( "_" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 1 );
				}
				spot = str.RFind( "::" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 2 );
				}
				if ( (str == "NONE") || (str == "VOID")  )
				{
					str = " --";  
				}
				else
				{
					str = "Gen " + str;  
				}
				SetPropertyValueStringS( RF_GDT_PR_GENERATOR_A_ID, pin_index, *isite, str );
			}
		}
	}

	// generator B id
	//
	if ( PropertyExists( RF_GDT_PR_GENERATOR_B_ID ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_GENERATOR_B_ID, pins, StringM1D( npins, NO_PIN_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( pinUsingSource[ pin_index ] )
			{
				RFGeneratorM1D generator(1);
				RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_ID_TONE_2, pins[pin_index], generator );

				StringS str = generator[ 0 ].GetText();
				int spot = str.RFind( "_" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 1 );
				}
				spot = str.RFind( "::" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 2 );
				}
				if ( (str == "NONE") || (str == "VOID")  )
				{
					str = " --";  
				}
				else
				{
					str = "Gen " + str;  
				}
				SetPropertyValueStringS( RF_GDT_PR_GENERATOR_B_ID, pin_index, *isite, str );
			}
		}
	}

	// generator A level
	//
	if( PropertyExists( RF_GDT_PR_SOURCEA_POWER_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCEA_POWER_LEVEL exists\n" );

		FloatM1D	gen_level( npins ); 
		RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_LEVEL_TONE_1, pins, gen_level );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{
			//RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
          	SetPropertyValueFloatS( RF_GDT_PR_SOURCEA_POWER_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
		}
	}

	// generator B level
	//
	if( PropertyExists( RF_GDT_PR_SOURCEB_POWER_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCEB_POWER_LEVEL exists\n" );

		FloatM1D	gen_level( npins ); 
		RFPropertyManager->GetProperty(UTL_RF_PR_GENERATOR_LEVEL_TONE_2, pins, gen_level);

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++ )
		{
			//RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
			SetPropertyValueFloatS( RF_GDT_PR_SOURCEB_POWER_LEVEL, 	pin_index, *isite, gen_level[ *isite ][ pin_index ] );
		}
	}

	// generator A frequency
	//
  if( PropertyExists( RF_GDT_PR_SOURCEA_FREQUENCY ) )
  {
		//	printf( "\t RF_GDT_PR_SOURCEA_FREQUENCY exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			//RF_PORT	port 		 = (RF_PORT)(*i_pin).GetBoardChannel();
			FloatM  sourceAFreq	 = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_SOURCEA_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
		}
	}

	// generator B frequency
	//
	if( PropertyExists( RF_GDT_PR_SOURCEB_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCEB_FREQUENCY exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			//RF_PORT	port 		= (RF_PORT)(*i_pin).GetBoardChannel();
			FloatM  sourceBFreq = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_SOURCEB_FREQUENCY, 	pin_index, *isite, sourceBFreq[ *isite ] );
		}
	}

	// port A level
	//
	if( PropertyExists( RF_GDT_PR_SOURCEA_PORT_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCEA_PORT_LEVEL exists\n" );

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM  sourceALevel = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceLevel( pins[ pin_index ], RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_SOURCEA_PORT_LEVEL, pin_index, *isite, sourceALevel[ *isite ] );
		}
	}

	// port B level
	//
	if( PropertyExists( RF_GDT_PR_SOURCEB_PORT_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCEB_PORT_LEVEL exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  sourceBLevel = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceLevel( pins[ pin_index ], RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_SOURCEB_PORT_LEVEL, pin_index, *isite, sourceBLevel[ *isite ] );
		}
	}

	//	get the waveforms
	//
	StringS1D		currSeqWave1	( npins, NULL  );
	StringS1D		currSeqWave2	( npins, NULL  );
	StringS1D		currWaveform1	( npins, NULL  );
	StringS1D		currWaveform2	( npins, NULL  );
	BoolS1D			Tone1IsSequence	( npins, false );
	BoolS1D			Tone2IsSequence	( npins, false );

	//	tone 1 waveform
	//
	if ( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORMS ) )
	{
		//	get all awg waveforms
		//
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringS1D	waveforms = UTL_RF::GetWaveforms( pins[ pin_index ] );
			StringS1D	sequences = UTL_RF::GetSequences( pins[ pin_index ] );

			int	index;
			StringSL   seqWfmsList;
			for ( index = 0 ; index < sequences.GetSize(); index++ )
			{
				seqWfmsList.PushBack( sequences[ index ] );
			}
			for ( index = 0 ; index < waveforms.GetSize(); index++ )
			{
				seqWfmsList.PushBack( waveforms[ index ] );
			}
			seqWfmsList.AscendingSort( true );

			StringS1D	seqWfms;
			for ( StringSLIter iList = seqWfmsList.Begin(); ! iList.End(); ++iList )
			{
				seqWfms.Resize( seqWfms.GetSize() + 1 );
				seqWfms[ seqWfms.GetSize() - 1 ] = *iList;
			}

			StringM1D	selWfrms1I( npins );
			StringM1D	selWfrms1Q( npins );
			if ( pinUsingSource[ pin_index ] && RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins;

				awgPins	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SELECTED_PATTERN_NAME, awgPins, selWfrms1I );
					IntM	spot = selWfrms1I[ 0 ].RFind( "__" );
					if ( (spot > 0) && (spot > selWfrms1I[ 0 ].Length()) )
					{
						spot = selWfrms1I[ 0 ].Length();
					}
					selWfrms1I = selWfrms1I[ 0 ].Substring( 0, spot );
				}

				awgPins	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SELECTED_PATTERN_NAME, awgPins, selWfrms1Q );
					IntM	spot = selWfrms1Q[ 0 ].RFind( "__" );
					if ( (spot > 0) && (spot > selWfrms1Q[ 0 ].Length()) )
					{
						spot = selWfrms1Q[ 0 ].Length();
					}
					selWfrms1Q = selWfrms1Q[ 0 ].Substring( 0, spot );
				}
			}
			LoadEnums( RF_GDT_PR_TONE1_AWG_WAVEFORMS, seqWfms );
			IntS		idx = GetPropertyValueIndexS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ] );
			if ( selWfrms1I[ 0 ].Length() > 0 )
			{
				currSeqWave1[ pin_index ] = selWfrms1I[ 0 ][ *isite ];
				SetPropertyValueStringM( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ], selWfrms1I[ 0 ] );
			}
			else if ( selWfrms1Q[ 0 ].Length() > 0 )
			{
				currSeqWave1[ pin_index ] = selWfrms1Q[ 0 ][ *isite ];
				SetPropertyValueStringM( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ], selWfrms1Q[ 0 ] );
			}
			else if ( (idx < 0) || (seqWfms.GetSize() < 1 ) )
			{
				SetPropertyValueStringM( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ], StringM( NOTHING_SELECTED ) );
			}
			else
			{
				currSeqWave1[ pin_index ] = seqWfms[ idx ];
				SetPropertyValueStringM( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ], currSeqWave1[ pin_index ] );
			}

			StringS			   modName;
			UTL_SEQUENCE 	  *sequencePtr	= NULL;
			UTL_DSP_SEQUENCE  *pSeq			= NULL;
			UTL_WAVEFORM 	  *waveform		= NULL;
			UTL_DSP_WAVEFORM  *pWave		= NULL;
		
			if ( idx > -1 )
			{
				modName	= currSeqWave1[ pin_index ] + "__I";
				sequencePtr = WaveformManager->FindSequence( modName );
				if ( sequencePtr )
				{
					pSeq = dynamic_cast<UTL_DSP_SEQUENCE *>(sequencePtr);
				}
				waveform = WaveformManager->FindWaveform( modName );
				if ( waveform )
				{
					pWave = dynamic_cast<UTL_DSP_WAVEFORM *>(waveform);
				}
			}

			if ( pSeq )
			{
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_NAME, 			pins[ pin_index ],  currSeqWave1[ pin_index ] );
				Tone1IsSequence[ pin_index ] = true;

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], 0 				);
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], 0 				);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], false 			);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], false 			);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], 0 				);
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], 0 				);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], false 			);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], false 			);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				int	nWavelets =  pSeq->GetWaveletCount();
				if ( nWavelets > 0 )
				{
					StringS1D	waveletNames ( nWavelets );
					StringS1D	waveletNumber( nWavelets );
					StringS		locWaveletName;
					IntS		spot;
					for ( int wavelet = 0; wavelet< nWavelets; wavelet++ )
					{
						UTL_DSP_WAVELET	*pLocWavelet = (UTL_DSP_WAVELET *)pSeq->GetWavelet( wavelet );

						locWaveletName 	= pLocWavelet->GetWaveformName()[ *isite ];
						spot 			= locWaveletName.RFind( "__" );
						if ( (spot > 0) && (spot > locWaveletName.Length()) )
						{
							spot = locWaveletName.Length();
						}
						waveletNames[ wavelet ] = locWaveletName.Substring( 0, spot );

						char	wNum[] 		= "1"; 
								wNum[ 0 ]  += wavelet; 
						waveletNumber[ wavelet ] = wNum;
					}
					LoadEnums( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, waveletNumber );

					IntS wIdx = GetPropertyValueIndexS( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, pins[ pin_index ] );
					if ( wIdx < 0 )
					{
						wIdx = 0;
					}
					SetPropertyValueIndexS( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, pin_index, *isite, wIdx );

					DSPSequenceSetupStruct	settings;

					settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave1[ pin_index ], wIdx, RF_MODULATION_I, RF_TONE_1 		);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], settings.WaveletName 		);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], settings.LoopToWavelet 		);
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], settings.ExtraSamples  		);
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], settings.LoopCount 			);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], settings.EnableMarkers 		);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], settings.NotInPhase 			);
					SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE,		pin_index, *isite, settings.JumpMode[ *isite ]  );

					settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave1[ pin_index ], wIdx, RF_MODULATION_Q, RF_TONE_1		);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], settings.WaveletName 		);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], settings.LoopToWavelet		);
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], settings.ExtraSamples 		);
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], settings.LoopCount 			);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], settings.EnableMarkers		);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], settings.NotInPhase 			);
					SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE,		pin_index, *isite, settings.JumpMode[ *isite ]  );

					locWaveletName = settings.WaveformName;
					spot = locWaveletName.RFind( "__" );
					if ( (spot > 0) && (spot > locWaveletName.Length()) )
					{
						spot = locWaveletName.Length();
					}
					currWaveform1[ pin_index ] = locWaveletName.Substring( 0, spot );
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME,			pins[ pin_index ], currWaveform1[ pin_index ]  );
				}
				else
				{
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );
				}
			}
			else if ( pWave )
			{
				currWaveform1[ pin_index ] = currSeqWave1[ pin_index ];
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME,			pins[ pin_index ], currWaveform1[ pin_index ]  );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_NAME,			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS 		   );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS 		   );
			}
			else
			{
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME, 			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_NAME, 			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS 		   );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) 			   );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS 		   );
			}
		}
	}

	//	tone 2 waveform
	//
	if ( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORMS ) )
	{
		//	get all awg waveforms
		//
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			IntS		idx = GetPropertyValueIndexS( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ pin_index ] );
			StringS1D	waveforms = UTL_RF::GetWaveforms( pins[ pin_index ] );
			StringS1D	sequences = UTL_RF::GetSequences( pins[ pin_index ] );

			int	index;
			StringSL   seqWfmsList;
			for ( index = 0 ; index < sequences.GetSize(); index++ )
			{
				seqWfmsList.PushBack( sequences[ index ] );
			}
			for ( index = 0 ; index < waveforms.GetSize(); index++ )
			{
				seqWfmsList.PushBack( waveforms[ index ] );
			}
			seqWfmsList.AscendingSort( true );

			StringS1D	seqWfms;
			for ( StringSLIter iList = seqWfmsList.Begin(); ! iList.End(); ++iList )
			{
				seqWfms.Resize( seqWfms.GetSize() + 1 );
				seqWfms[ seqWfms.GetSize() - 1 ] = *iList;
			}

			StringM1D	selWfrms2I( npins );
			StringM1D	selWfrms2Q( npins );
			if ( pinUsingSource[ pin_index ] && RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML	awgPins;

				awgPins	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SELECTED_PATTERN_NAME, awgPins, selWfrms2I );
					IntM	spot = selWfrms2I[ 0 ].RFind( "__" );
					if ( (spot > 0) && (spot > selWfrms2I[ 0 ].Length()) )
					{
						spot = selWfrms2I[ 0 ].Length();
					}
					selWfrms2I = selWfrms2I[ 0 ].Substring( 0, spot );
				}

				awgPins	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SELECTED_PATTERN_NAME, awgPins, selWfrms2Q );
					IntM	spot = selWfrms2Q[ 0 ].RFind( "__" );
					if ( (spot > 0) && (spot > selWfrms2Q[ 0 ].Length()) )
					{
						spot = selWfrms2Q[ 0 ].Length();
					}
					selWfrms2Q = selWfrms2Q[ 0 ].Substring( 0, spot );
				}
			}

			LoadEnums( RF_GDT_PR_TONE2_AWG_WAVEFORMS, seqWfms );
			if ( selWfrms2I[ 0 ].Length() > 0 ) 
			{
				currSeqWave2[ pin_index ] = selWfrms2I[ 0 ][ *isite ];
				SetPropertyValueStringM( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ pin_index ], selWfrms2I[ 0 ] );
			}
			else if ( selWfrms2Q[ 0 ].Length() > 0 )
			{
				currSeqWave2[ pin_index ] = selWfrms2Q[ 0 ][ *isite ];
				SetPropertyValueStringM( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ pin_index ], selWfrms2Q[ 0 ] );
			}
			else if ( (idx < 0) || (seqWfms.GetSize() < 1 ) )
			{
				SetPropertyValueStringM( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ pin_index ], StringM( NOTHING_SELECTED ) );
			}
			else
			{
				currSeqWave2[ pin_index ] = seqWfms[ idx ];
				SetPropertyValueStringM( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ pin_index ], currSeqWave2[ pin_index ] );
			}

			StringS		modName;
			UTL_SEQUENCE 	  *sequencePtr	= NULL;
			UTL_DSP_SEQUENCE  *pSeq			= NULL;
			UTL_WAVEFORM 	  *waveform		= NULL;
			UTL_DSP_WAVEFORM  *pWave		= NULL;
		
			if ( idx > -1 )
			{
				modName	= currSeqWave2[ pin_index ] + "__I2";
				sequencePtr = WaveformManager->FindSequence( modName );
				if ( sequencePtr )
				{
					pSeq = dynamic_cast<UTL_DSP_SEQUENCE *>(sequencePtr);
				}
				waveform = WaveformManager->FindWaveform( modName );
				if ( waveform )
				{
					pWave = dynamic_cast<UTL_DSP_WAVEFORM *>(waveform);
				}
			}

			if ( pSeq )
			{
				SetPropertyValueStringM  ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pins[ pin_index ],  currSeqWave2[ pin_index ] );
				Tone2IsSequence[ pin_index ] = true;

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], 0 				);
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], 0 				);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], false 			);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], false 			);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], NOTHING_SELECTED );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], 0 				);
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], 0 				);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], false 			);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], false 			);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				int	nWavelets =  pSeq->GetWaveletCount();
				if ( nWavelets > 0 )
				{
					StringS1D	waveletNames( nWavelets );
					StringS1D	waveletNumber( nWavelets );
					StringS		locWaveletName;
					IntS		spot;
					for ( int wavelet = 0; wavelet< nWavelets; wavelet++ )
					{
						UTL_DSP_WAVELET	*pLocWavelet = (UTL_DSP_WAVELET *)pSeq->GetWavelet( wavelet );

						locWaveletName 	= pLocWavelet->GetWaveformName()[ *isite ];
						spot 			= locWaveletName.RFind( "__" );
						if ( (spot > 0) && (spot > locWaveletName.Length()) )
						{
							spot = locWaveletName.Length();
						}
						waveletNames[ wavelet ] = locWaveletName.Substring( 0, spot );

						char	wNum[] 		= "1"; 
								wNum[ 0 ]  += wavelet; 
						waveletNumber[ wavelet ] = wNum;
					}
					LoadEnums( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, waveletNumber );

					IntS wIdx = GetPropertyValueIndexS( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, pins[ pin_index ] );
					if ( wIdx < 0 )
					{
						wIdx = 0;
					}
					SetPropertyValueIndexS( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, pin_index, *isite, wIdx );

					DSPSequenceSetupStruct	settings;

					settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave2[ pin_index ], wIdx, RF_MODULATION_I, RF_TONE_2 );
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], settings.WaveletName 			);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], settings.LoopToWavelet );
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], settings.ExtraSamples  );
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], settings.LoopCount 	);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], settings.EnableMarkers );
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], settings.NotInPhase 	);
					SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE,		pin_index, *isite, settings.JumpMode[ *isite ]  );

					settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave2[ pin_index ], wIdx, RF_MODULATION_Q, RF_TONE_2 );
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], settings.WaveletName 			);
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], settings.LoopToWavelet );
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], settings.ExtraSamples  );
					SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], settings.LoopCount 	);
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], settings.EnableMarkers );
					SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], settings.NotInPhase 	);
					SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE,		pin_index, *isite, settings.JumpMode[ *isite ]  );

					locWaveletName = settings.WaveformName;
					spot = locWaveletName.RFind( "__" );
					if ( (spot > 0) && (spot > locWaveletName.Length()) )
					{
						spot = locWaveletName.Length();
					}
					currWaveform2[ pin_index ] = locWaveletName.Substring( 0, spot );
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME,			pins[ pin_index ], currWaveform2[ pin_index ]  );
				}
				else
				{
					SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );
				}
			}
			else if ( pWave )
			{
				currWaveform2[ pin_index ] = currSeqWave2[ pin_index ];
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME, 			pins[ pin_index ], currWaveform2[ pin_index ] );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );
			}
			else
			{
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME, 			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pins[ pin_index ], "  --" );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );

				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pins[ pin_index ], StringM( NOTHING_SELECTED ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pins[ pin_index ], UnsignedM( 0 ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pins[ pin_index ], BoolM( false ) );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pins[ pin_index ], BoolM( false ) );
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 	pin_index, *isite, DSP_JUMP_SEAMLESS );
			}
		}
	}

	//	AWG connection	= Tone 1
	//
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_CONNECT_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_AWG_CONNECT_MODE exists\n" );

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			ConnectStateM	iMod = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : CONNECT_OFF;
			ConnectStateM	qMod = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : CONNECT_OFF;

			if ( ( iMod[ *isite ] == CONNECT_ON)  && ( qMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE1_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I_Q );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_ON );
#endif
			}
			else if ( ( iMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE1_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_OFF );
#endif
			}
			else if ( ( qMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE1_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_Q );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_ON );
#endif
			}
			else		//	CONNECT_OFF state
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE1_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I_Q + 1 );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_OFF );
#endif
			}
		}
	}

	//	AWG connection	= Tone 2
	//
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_CONNECT_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_CONNECT_MODE exists\n" );

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			ConnectStateM	iMod = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : CONNECT_OFF;
			ConnectStateM	qMod = pinUsingModSrc1[ pin_index ] ? UTL_RF::GetAWGConnectState( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : CONNECT_OFF;

			if ( ( iMod[ *isite ] == CONNECT_ON)  && ( qMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE2_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I_Q );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_ON );
#endif
			}
			else if ( ( iMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE2_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_OFF );
#endif
			}
			else if ( ( qMod[ *isite ] == CONNECT_ON)  )
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE2_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_Q );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_ON );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_ON );
#endif
			}
			else		//	CONNECT_OFF state
			{
				SetPropertyValueIntS ( RF_GDT_PR_TONE2_AWG_CONNECT_MODE,	  pin_index, *isite, RF_MODULATION_I_Q + 1 );
#if 0
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE1_MOD_Q, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_I, pin_index, *isite, CONNECT_OFF );
				SetPropertyValueBoolS( RF_GDT_PR_CONNECT_TONE2_MOD_Q, pin_index, *isite, CONNECT_OFF );
#endif
			}
		}
	}
		
	//	source level offset
	//
	if( PropertyExists( RF_GDT_PR_SOURCE_LEVEL_OFFSET ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCE_LEVEL_OFFSET exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	levelOffset = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceLevelOffset( pins[ pin_index ] ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_SOURCE_LEVEL_OFFSET, pin_index, *isite, levelOffset[ *isite ] );
		}
	}

	//	measure level offset
	//
	if( PropertyExists( RF_GDT_PR_SOURCE_PATH_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_SOURCE_PATH_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFPathModeM	pathMode = pinUsingSource[ pin_index ] ? UTL_RF::GetPathMode( pins[ pin_index ] ) : RF_PATH_NORMAL;
			SetPropertyValueIntS( RF_GDT_PR_SOURCE_PATH_MODE, pin_index, *isite, pathMode[ *isite ] );
		}
	}

	//###################################################################################################################################################################################################
	//
	//	Measure Setup information
	//
	//###################################################################################################################################################################################################
	//
	// setup list
	//
	if( PropertyExists( RF_GDT_PR_MEASURE_SETUP_NAMES ) )
	{
		StringS1D	noneSelected( npins, NOTHING_SELECTED );
		SetPropertyValueStringM1D( RF_GDT_PR_MEASURE_SETUP_NAMES, pins, noneSelected );
		LoadEnums( RF_GDT_PR_MEASURE_SETUP_NAMES, setups );
		for ( int setup_index = 0; setup_index < setups.GetSize(); setup_index++ )
		{
			if ( setups[ setup_index ] == setup[ 1 ].c_str() )
			{
				for (int pin_index = 0; pin_index < npins; pin_index++)
				{
					if ( setupMode[1][pin_index] & RF_SETUP_MEASURE )
					{
						SetPropertyValueStringS( RF_GDT_PR_MEASURE_SETUP_NAMES, pin_index, *isite, setup[ 1 ].c_str() );
					}
				}
			}
		}
	}

	// setup mode
	//
	if( PropertyExists( RF_GDT_PR_MEASURE_SETUP_MODE ) )
	{
		SetPropertyValueStringM1D( RF_GDT_PR_MEASURE_SETUP_MODE, pins, StringS1D( npins, NOTHING_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( setupMode[1][pin_index] & RF_SETUP_MEASURE )
			{
				RFSetupModeS  msrMode = pinDoingMeasVector[ pin_index ] ? RF_MEASURE_VECTOR : RF_MEASURE;

				StringS str = RFSetupModeS( msrMode ).GetText();
				int spot = str.Find( "::" );
				if ( spot > 0 )
				{
					str.Erase( 0, spot + 2 );
				}
				SetPropertyValueStringM( RF_GDT_PR_MEASURE_SETUP_MODE, pins[pin_index], str );
			}
			else
			{
				SetPropertyValueStringM( RF_GDT_PR_MEASURE_SETUP_MODE, pins[pin_index], NO_PORT_MEASURE );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	PORT MODULE SOURCE BOX
	//

	UnsignedS1D		portModNums( npins, 0 );		//	track relevant port modules

	const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
	utl_IPinMLIter		i_pin = ipins.Begin();

	int	pin_index;
	for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
	{				
		int		port 					 = (*i_pin).GetBoardChannel() - 1;
				portModNums[ pin_index ] = port % 8;		//	0 to 7
	}

#if 0
	std::cout << "\t #### portModNums : " << portModNums << std::endl;
#endif

	//	if ( setup != UTL_VOID )
	{
		if ( PropertyExists( RF_GDT_PR_SOURCEA_SWITCH ) && PropertyExists( RF_GDT_PR_SOURCEB_SWITCH ) )
		{
			if ( PropertyExists( RF32_GDT_PR_SOURCE_SWITCH ) )
			{
				UnsignedS1D		sourcePath ( 8, 0 );
				UnsignedS1D		sourceAPath( 8, 0 );
				UnsignedS1D		sourceBPath( 8, 0 );
				UnsignedS1D		twoPortPath( 8, 0 );
				UnsignedS1D		acPortPath ( 8, 0 );
				UnsignedS1D		dbPortPath ( 8, 0 );
				UnsignedS1D		aSrcMsrPath( 8, 0 );
				UnsignedS1D		bSrcMsrPath( 8, 0 );
				UnsignedS1D		cSrcMsrPath( 8, 0 );
				UnsignedS1D		dSrcMsrPath( 8, 0 );

				const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
				utl_IPinMLIter		i_pin = ipins.Begin();

				int	pin_index;
				for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
				{				
					int		port 		= (*i_pin).GetBoardChannel() - 1;
					int		ABCOrD 		= port / 8;
					int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7

					bool	sourceMode = false;
					if ( pinUsingToneA[ pin_index ] )
					{
						sourcePath [ portModNum ] = 0;
						sourceAPath[ portModNum ] = CONNECT_ON;
						sourceBPath[ portModNum ] = CONNECT_OFF;
						sourceMode	= true;
					}
					if ( pinUsing2Tone[ pin_index ] )
					{
						sourcePath [ portModNum ] = 0;
						sourceAPath[ portModNum ] = CONNECT_ON;
						sourceBPath[ portModNum ] = CONNECT_ON;
						sourceMode	= true;
					}
					if ( pinDoingNoise[ pin_index ] )
					{
						sourcePath [ portModNum ] = 2;
						sourceAPath[ portModNum ] = CONNECT_OFF;
						sourceBPath[ portModNum ] = CONNECT_OFF;
						sourceMode	= true;
					}
					if ( sourceMode )
					{
						ConnectStateM connState = UTL_RF::GetSourceConnectState( pins[ pin_index ] ) | UTL_RF::GetSourceNoiseConnectState (pins[ pin_index ]);

						if ( ABCOrD == 0 )				//	A
						{
							twoPortPath[ portModNum ] = 0;
							acPortPath [ portModNum ] = 0;
							aSrcMsrPath[ portModNum ] = connState[ *isite ];
						}
						else if ( ABCOrD == 1 )			//	B
						{
							twoPortPath[ portModNum ] = 1;
							dbPortPath [ portModNum ] = 1;
							bSrcMsrPath[ portModNum ] = connState[ *isite ];
						}
						else if ( ABCOrD == 2 )			//	C
						{
							twoPortPath[ portModNum ] = 0;
							acPortPath [ portModNum ] = 1;
							cSrcMsrPath[ portModNum ] = connState[ *isite ];
						}
						else if ( ABCOrD == 3 )			//	D
						{
							twoPortPath[ portModNum ] = 1;
							dbPortPath [ portModNum ] = 0;
							dSrcMsrPath[ portModNum ] = connState[ *isite ];
						}
					}
				}
				if( 	PropertyExists( RF_GDT_PR_A_SRC_MSR_SWITCH ) 
					&&	PropertyExists( RF_GDT_PR_B_SRC_MSR_SWITCH ) 
					&&	PropertyExists( RF_GDT_PR_C_SRC_MSR_SWITCH ) 
					&&	PropertyExists( RF_GDT_PR_D_SRC_MSR_SWITCH ) 
					&&	PropertyExists( RF32_GDT_PR_SOURCE_AC_PORT_SWITCH ) 
					&&	PropertyExists( RF32_GDT_PR_SOURCE_DB_PORT_SWITCH ) 
					&&	PropertyExists( RF_GDT_PR_SOURCE_2PORT_SWITCH ) )
				{
					for ( pin_index = 0; pin_index < npins; pin_index++ )
					{				
						int		portModNum = portModNums[ pin_index ];

						SetPropertyValueUnsignedS( RF32_GDT_PR_SOURCE_SWITCH,   		pin_index, *isite, sourcePath [ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCEA_SWITCH,  			pin_index, *isite, sourceAPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCEB_SWITCH,  			pin_index, *isite, sourceBPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCE_2PORT_SWITCH,  		pin_index, *isite, twoPortPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF32_GDT_PR_SOURCE_AC_PORT_SWITCH, 	pin_index, *isite, acPortPath [ portModNum ] );
						SetPropertyValueBoolS	 ( RF32_GDT_PR_SOURCE_DB_PORT_SWITCH, 	pin_index, *isite, dbPortPath [ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_A_SRC_MSR_SWITCH,  		pin_index, *isite, aSrcMsrPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_B_SRC_MSR_SWITCH,  		pin_index, *isite, bSrcMsrPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_C_SRC_MSR_SWITCH,  		pin_index, *isite, cSrcMsrPath[ portModNum ] );
						SetPropertyValueBoolS	 ( RF_GDT_PR_D_SRC_MSR_SWITCH,  		pin_index, *isite, dSrcMsrPath[ portModNum ] );
					}
				}
			}
			else
			{
				UnsignedS1D		noisePath  ( 8, 0 );
				UnsignedS1D		sourcePath ( 8, 0 );
				UnsignedS1D		sourceAPath( 8, 0 );
				UnsignedS1D		sourceBPath( 8, 0 );
				UnsignedS1D		twoPortPath( 8, 0 );
				UnsignedS1D		aSrcMsrPath( 8, 0 );
				UnsignedS1D		bSrcMsrPath( 8, 0 );

				const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
				utl_IPinMLIter		i_pin = ipins.Begin();

				int	pin_index;
				for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
				{				
					int		port 		= (*i_pin).GetBoardChannel();
					int		AorB 		= ( port - 1 ) / 8;
					int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7

#if 0
					printf( "\t #### pin index %2d AorB %c portModNum %d  site %d\n", pin_index, AorB ? 'B' : 'A', portModNum, *isite );
#endif

					unsigned	int	portMode;
					unsigned	int	srcMode;
					unsigned	int	msrMode;
					unsigned	int	range1;
					unsigned	int	range2;
					int			portNum;
					for ( portNum = 1; portNum <= 16; portNum++ )
					{				
						GetPortMode    ( (RF_PORT)portNum, portMode );
						GetPortSrcMode ( (RF_PORT)portNum, srcMode  );
						GetPortMeasMode( (RF_PORT)portNum, msrMode  );
						GetPortRange1  ( (RF_PORT)portNum, range1   );
						GetPortRange2  ( (RF_PORT)portNum, range2   );

#if 0
						printf( "\t #### port %2d  :  mode %2d  srcMode %2d  msrMode %2d  r1 %2d  r2 %2d\n",
							portNum, portMode, srcMode, msrMode, range1, range2 );
#endif

						switch ( portMode )
						{
							case	0 	: case	1 	: case	2 	: case	3 	: case	4 	: case	5 	:
								break;
							default 	:
								portMode = 0;
								break;
						}
						SetPropertyValueIntS( RF16_GDT_PR_PORT_MODE1 + portNum - 1, pin_index, *isite, portMode );
						switch ( srcMode )
						{
							case	0 	: case	1 	: srcMode = 0;	break;
							case	2 	: case	3 	: srcMode = 1;	break;
							case	4 	: case	5 	: srcMode = 2;	break;
							case	6 	: case	7 	: srcMode = 3;	break;
							case	8 	: case	9 	: srcMode = 4;	break;
							case	10 	: default 	: srcMode = 5;	break;
						}
						SetPropertyValueIntS( RF16_GDT_PR_SRC_MODE1  + portNum - 1, pin_index, *isite, srcMode  );
						switch ( msrMode )
						{
							case	0 	: 			  msrMode = 0; break;
							case	1 	: case	2 	: msrMode = 1;	break;
							case	3 	: case	5 	: msrMode = 2;	break;
							case	4 	: case	6 	: msrMode = 3;	break;
							case	7 	: case	9 	: msrMode = 4;	break;
							case	8 	: case	10 	: default 	: msrMode = 5; break;
						}
						SetPropertyValueIntS( RF16_GDT_PR_MSR_MODE1  + portNum - 1, pin_index, *isite, msrMode  );
					}

					bool	sourceMode = false;
					if ( pinUsingToneA[ pin_index ] )
					{
						sourcePath [ portModNum ] = 0;
						sourceAPath[ portModNum ] = CONNECT_ON;
						sourceBPath[ portModNum ] = CONNECT_OFF;
						sourceMode	= true;
					}
					if ( pinUsing2Tone[ pin_index ] )
					{
						sourcePath [ portModNum ] = 0;
						sourceAPath[ portModNum ] = CONNECT_ON;
						sourceBPath[ portModNum ] = CONNECT_ON;
						sourceMode	= true;
					}
					if ( pinDoingNoise[ pin_index ] )
					{
						noisePath  [ portModNum ] = AorB;
						sourceAPath[ portModNum ] = CONNECT_OFF;
						sourceBPath[ portModNum ] = CONNECT_OFF;
					}
					if( 	PropertyExists( RF_GDT_PR_A_SRC_MSR_SWITCH ) 
						&&	PropertyExists( RF_GDT_PR_B_SRC_MSR_SWITCH ) 
						&&	PropertyExists( RF_GDT_PR_SOURCE_2PORT_SWITCH ) )
					{
						ConnectStateM connState 	 = UTL_RF::GetSourceConnectState	 ( pins[ pin_index ] );
						ConnectStateM noiseConnState = UTL_RF::GetSourceNoiseConnectState( pins[ pin_index ] );
						if ( sourceMode )
						{
							if ( AorB == 0 )				//	A
							{
								twoPortPath[ portModNum ] = 0;
								aSrcMsrPath[ portModNum ] = connState[ *isite ];
							}
							else if ( AorB == 1 )			//	B
							{
								twoPortPath[ portModNum ] = 1;
								bSrcMsrPath[ portModNum ] = connState[ *isite ];
							}
						}

#if 0
						std::cout << "\t ##### SITE           : " << *isite 					 	 << std::endl;
						std::cout << "\t ##### Port           : " << port 					 	 	 << std::endl;
						std::cout << "\t ##### portModNum     : " << portModNum 				 	 << std::endl;
						std::cout << "\t ##### AorB           : " << AorB 					 	 	 << std::endl;
						std::cout << "\t ##### sourceMode     : " << sourceMode 				 	 << std::endl;
						std::cout << "\t ##### sourcePath     : " << sourcePath 	  [ portModNum ] << std::endl;
						std::cout << "\t ##### sourceAPath    : " << sourceBPath	  [ portModNum ] << std::endl;
						std::cout << "\t ##### sourceBPath    : " << sourceBPath	  [ portModNum ] << std::endl;
						std::cout << "\t ##### twoPortPath    : " << twoPortPath	  [ portModNum ] << std::endl;
						std::cout << "\t ##### aSrcMsrPath    : " << aSrcMsrPath	  [ portModNum ] << std::endl;
						std::cout << "\t ##### bSrcMsrPath    : " << bSrcMsrPath	  [ portModNum ] << std::endl;
						std::cout << "\t ##### noisePath      : " << noisePath  	  [ portModNum ] << std::endl;
						std::cout << "\t ##### connState      : " << connState  	  [ *isite ] 	 << std::endl;
						std::cout << "\t ##### noiseConnState : " << noiseConnState[ *isite ] 	 	 << std::endl;
						std::cout << std::endl;
#endif
					}
				}
				i_pin = ipins.Begin();
				for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
				{				
					int		portModNum = portModNums[ pin_index ];

#if 0
					int		port 	= (*i_pin).GetBoardChannel();
					int		AorB 	= ( port - 1 ) / 8;

					printf("\t #### portModNum %2d : srcA  %2d  aSrcMsr %2d\n",		portModNum,					sourceAPath[ portModNum ],	aSrcMsrPath[ portModNum ] );
					printf( "\t ####               : srcB  %2d  bSrcMsr %2d\n",		sourceBPath[ portModNum ],	bSrcMsrPath[ portModNum ]	);
					printf( "\t ####               : 2Tone %2d  noise   %2d\n",		twoPortPath[ portModNum ],	noisePath[ portModNum ]		);
					printf( "\t ####               : port  %2d  AorB    %2d\n\n",	port,						AorB );
#endif

					SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCEA_SWITCH,  			pin_index, *isite, sourceAPath[ portModNum ] );
					SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCEB_SWITCH,  			pin_index, *isite, sourceBPath[ portModNum ] );
					SetPropertyValueBoolS	 ( RF_GDT_PR_SOURCE_2PORT_SWITCH,  		pin_index, *isite, twoPortPath[ portModNum ] );
					SetPropertyValueBoolS	 ( RF16_GDT_PR_NOISE_SOURCE,  			pin_index, *isite, noisePath  [ portModNum ] );

					SetPropertyValueBoolS	 ( RF_GDT_PR_A_SRC_MSR_SWITCH,  		pin_index, *isite, aSrcMsrPath[ portModNum ] );
					SetPropertyValueBoolS	 ( RF_GDT_PR_B_SRC_MSR_SWITCH,  		pin_index, *isite, bSrcMsrPath[ portModNum ] );

#if 0
					SetPropertyValueBoolS	 ( RF16_GDT_PR_PORTA_SRC_ATTEN_SWITCH, 	pin_index, *isite, aSrcMsrPath[ portModNum ] );
					SetPropertyValueBoolS	 ( RF16_GDT_PR_PORTB_SRC_ATTEN_SWITCH, 	pin_index, *isite, bSrcMsrPath[ portModNum ] );
#endif
				}
			}
		}
	}

	//	show DSA values on the port module
	//
	if ( PropertyExists( RF32_GDT_PR_PORT_DSA1 ) 
	  && PropertyExists( RF32_GDT_PR_PORT_DSA2 ) 
	  && PropertyExists( RF32_GDT_PR_PORT_DSA3 ) 
	  && PropertyExists( RF32_GDT_PR_PORT_DSA4 ) 
	  && PropertyExists( RF32_GDT_PR_PORT_DSA5 ) 
	  && PropertyExists( RF32_GDT_PR_PORT_DSA6 ) )
	  //		&& PropertyExists( RF32_GDT_PR_IF_DSA 	 ) ) 
	{
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int	pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		port = (*i_pin).GetBoardChannel();

			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA1,	pin_index, *isite, GetDSA( port, 1 ) );
			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA2,	pin_index, *isite, GetDSA( port, 2 ) );
			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA3,	pin_index, *isite, GetDSA( port, 3 ) );
			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA4,	pin_index, *isite, GetDSA( port, 4 ) );
			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA5,	pin_index, *isite, GetDSA( port, 5 ) );
			SetPropertyValueFloatS( RF32_GDT_PR_PORT_DSA6,	pin_index, *isite, GetDSA( port, 6 ) );
		}
	}

	// Red Dragon
	if ( PropertyExists( RF_GDT_PR_PORT_DSA8 )
	  && PropertyExists( RF_GDT_PR_PORT_DSA9 )
	  && PropertyExists( RF_GDT_PR_PORT_DSA10 )
	  && PropertyExists( RF_GDT_PR_PORT_DSA11 )
	   )
	{
		const utl_IPinML    ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter      i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{
			int		port = (*i_pin).GetBoardChannel();

			SetPropertyValueFloatS( RF_GDT_PR_PORT_DSA8,   pin_index, *isite, GetDSA( port, 8 ) );
			SetPropertyValueFloatS( RF_GDT_PR_PORT_DSA9,   pin_index, *isite, GetDSA( port, 9 ) );
			SetPropertyValueFloatS( RF_GDT_PR_PORT_DSA10,  pin_index, *isite, GetDSA( port, 10 ) );
			SetPropertyValueFloatS( RF_GDT_PR_PORT_DSA11,  pin_index, *isite, GetDSA( port, 11 ) );
		}
	}


	//	show LO frequency either high or low
	//
	if ( PropertyExists( RF32_GDT_PR_LO_LOW_FREQ ) )
	{
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int	pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		port 	= (*i_pin).GetBoardChannel();
			//bool	lowFreq = GetLOLowFrequency( port );

			SetPropertyValueBoolS( RF32_GDT_PR_LO_LOW_FREQ,	pin_index, *isite, GetLOLowFrequency( port ) );
		}
	}

	//	show generators on the port module
	//
	if ( PropertyExists( RF_GDT_PR_GEN1_FREQ ) && PropertyExists( RF_GDT_PR_GEN1_LEVEL ) ) 
	{
		double	frequency = 0.0;
		double	level	  = 0.0;

		GetGeneratorSettings( RF_GENERATOR_1, frequency, level );
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueFloatS( RF_GDT_PR_GEN1_FREQ,	pin_index, *isite, frequency  );
			SetPropertyValueFloatS( RF_GDT_PR_GEN1_LEVEL,	pin_index, *isite, level	  );
		}
	}
	if ( PropertyExists( RF_GDT_PR_GEN2_FREQ ) && PropertyExists( RF_GDT_PR_GEN2_LEVEL ) ) 
	{
		double	frequency = 0.0;
		double	level	  = 0.0;

		GetGeneratorSettings( RF_GENERATOR_2, frequency, level );
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueFloatS( RF_GDT_PR_GEN2_FREQ,	pin_index, *isite, frequency  );
			SetPropertyValueFloatS( RF_GDT_PR_GEN2_LEVEL,	pin_index, *isite, level	  );
		}
	}
	if ( PropertyExists( RF_GDT_PR_GEN3_FREQ ) && PropertyExists( RF_GDT_PR_GEN3_LEVEL ) ) 
	{
		double	frequency = 0.0;
		double	level	  = 0.0;

		GetGeneratorSettings( RF_GENERATOR_3, frequency, level );
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueFloatS( RF_GDT_PR_GEN3_FREQ,	pin_index, *isite, frequency  );
			SetPropertyValueFloatS( RF_GDT_PR_GEN3_LEVEL,	pin_index, *isite, level	  );
		}
	}
	if ( PropertyExists( RF_GDT_PR_GEN4_FREQ ) && PropertyExists( RF_GDT_PR_GEN4_LEVEL ) ) 
	{
		double	frequency = 0.0;
		double	level	  = 0.0;

		GetGeneratorSettings( RF_GENERATOR_4, frequency, level );
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueFloatS( RF_GDT_PR_GEN4_FREQ,	pin_index, *isite, frequency  );
			SetPropertyValueFloatS( RF_GDT_PR_GEN4_LEVEL,	pin_index, *isite, level	  );
		}
	}
	if( PropertyExists( RF_GDT_PR_LO_FREQUENCY ) && PropertyExists( RF_GDT_PR_LO_FREQUENCY ) )
	{
		double	frequency = 0.0;
		double	level	  = 0.0;

		GetGeneratorSettings( RF_GENERATOR_5, frequency, level );
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueFloatS( RF_GDT_PR_LO_FREQUENCY,	pin_index, *isite, frequency  );
			SetPropertyValueFloatS( RF_GDT_PR_LO_LEVEL,		pin_index, *isite, level  );
		}
	}

	////////////////////////////////////////////////////////////////////////////
	//
	//	determine tone generator connections
	//
	IntS2D	GenConnections	 ( 4, 4, (RF_PORT)RF_PORT_NONE );
	IntS1D	numGenConnections( 4, 0 );
	if ( ! setup[ 0 ].empty() )
	{
		for ( int portNum = 1; portNum <= 32; portNum++ )
		{
			for ( int tone = RF_TONE_1; tone < RF_TONE_BOTH; tone++ )
			{
				RF_GENERATOR  gen = RFSetupManager->GetGenerator( (RF_PORT)portNum, (RF_TONE)tone );
				if ( gen != RF_GENERATOR_NONE )
				{
					int		portModule =  ((portNum - 1) % 8);
					GenConnections[ gen - 1 ][ portModule / 2 ] = portNum;
				}
			}
		}
	}

	if ( PropertyExists( RF_GDT_PR_GEN1_PM1 ) )
	{
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueIndexS( RF_GDT_PR_GEN1_PM1, pin_index, *isite, GenConnections[ 0 ][ 0 ] );
			if ( PropertyExists( RF_GDT_PR_GEN1_PM2 ) && PropertyExists( RF_GDT_PR_GEN1_PM3 ) && PropertyExists( RF_GDT_PR_GEN1_PM4 ) )
			{
				SetPropertyValueIndexS( RF_GDT_PR_GEN1_PM2, pin_index, *isite, GenConnections[ 0 ][ 1 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN1_PM3, pin_index, *isite, GenConnections[ 0 ][ 2 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN1_PM4, pin_index, *isite, GenConnections[ 0 ][ 3 ] );
			}
		}
	}
	
	if ( PropertyExists( RF_GDT_PR_GEN2_PM1 ) )
	{
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueIndexS( RF_GDT_PR_GEN2_PM1, pin_index, *isite, GenConnections[ 1 ][ 0 ] );
			if ( PropertyExists( RF_GDT_PR_GEN2_PM2 ) && PropertyExists( RF_GDT_PR_GEN2_PM3 ) && PropertyExists( RF_GDT_PR_GEN2_PM4 ) )
			{
				SetPropertyValueIndexS( RF_GDT_PR_GEN2_PM2, pin_index, *isite, GenConnections[ 1 ][ 1 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN2_PM3, pin_index, *isite, GenConnections[ 1 ][ 2 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN2_PM4, pin_index, *isite, GenConnections[ 1 ][ 3 ] );
			}
		}
	}
	
	if ( PropertyExists( RF_GDT_PR_GEN3_PM1 ) )
	{
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueIndexS( RF_GDT_PR_GEN3_PM1, pin_index, *isite, GenConnections[ 2 ][ 0 ] );
			if ( PropertyExists( RF_GDT_PR_GEN3_PM2 ) && PropertyExists( RF_GDT_PR_GEN3_PM3 ) && PropertyExists( RF_GDT_PR_GEN3_PM4 ) )
			{
				SetPropertyValueIndexS( RF_GDT_PR_GEN3_PM2, pin_index, *isite, GenConnections[ 2 ][ 1 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN3_PM3, pin_index, *isite, GenConnections[ 2 ][ 2 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN3_PM4, pin_index, *isite, GenConnections[ 2 ][ 3 ] );
			}
		}
	}
	
	if ( PropertyExists( RF_GDT_PR_GEN4_PM1 ) )
	{
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueIndexS( RF_GDT_PR_GEN4_PM1, pin_index, *isite, GenConnections[ 3 ][ 0 ] );
			if ( PropertyExists( RF_GDT_PR_GEN4_PM2 ) && PropertyExists( RF_GDT_PR_GEN4_PM3 ) && PropertyExists( RF_GDT_PR_GEN4_PM4 ) )
			{
				SetPropertyValueIndexS( RF_GDT_PR_GEN4_PM2, pin_index, *isite, GenConnections[ 3 ][ 1 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN4_PM3, pin_index, *isite, GenConnections[ 3 ][ 2 ] );
				SetPropertyValueIndexS( RF_GDT_PR_GEN4_PM4, pin_index, *isite, GenConnections[ 3 ][ 3 ] );
			}
		}
	}
	
	IntS1D	loConnections	( 8, (int)RF_PORT_NONE );
	IntS	numLOConnections( 0 );

	for ( int portNum = 1; portNum <= 8; portNum++ )
	{
		RF_PORT				msrPort = RF_PORT_NONE;
		RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
		RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

		GetMeasure( (RF_PORT)portNum, msrPort, msrMode, msrGain );
		if ( msrPort > 0 )
		{
			int		portModule =  ((portNum + (msrPort - 1) * 8) - 1) % 8;
			loConnections[ portModule ] = portNum + (msrPort - 1) * 8;
		}
	}

	if ( PropertyExists( RF32_GDT_PR_LO_GEN_PM1 ) )
	{
		for ( int	pin_index = 0; pin_index < npins; pin_index++ )
		{				
			SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM1, pin_index, *isite, loConnections[ 0 ] );
			if ( PropertyExists( RF32_GDT_PR_LO_GEN_PM2 ) && PropertyExists( RF32_GDT_PR_LO_GEN_PM3 ) 
			  && PropertyExists( RF32_GDT_PR_LO_GEN_PM4 ) && PropertyExists( RF32_GDT_PR_LO_GEN_PM5 ) 
			  && PropertyExists( RF32_GDT_PR_LO_GEN_PM6 ) && PropertyExists( RF32_GDT_PR_LO_GEN_PM7 ) 
			  && PropertyExists( RF32_GDT_PR_LO_GEN_PM8 ) )
			{
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM2, pin_index, *isite, loConnections[ 1 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM3, pin_index, *isite, loConnections[ 2 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM4, pin_index, *isite, loConnections[ 3 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM5, pin_index, *isite, loConnections[ 4 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM6, pin_index, *isite, loConnections[ 5 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM7, pin_index, *isite, loConnections[ 6 ] );
				SetPropertyValueIndexS( RF32_GDT_PR_LO_GEN_PM8, pin_index, *isite, loConnections[ 7 ] );
			}
		}
	}

	//	port module measure switches
	//
	if ( PropertyExists( RF32_GDT_PR_MEASURE_PORT_SWITCH ) )
	{
		const utl_IPinML	ipins		= UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin		= ipins.Begin();
		UnsignedS1D			portModMsr ( 8, 0 );

		int	pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			RF_PORT	msrPort		= RF_PORT_NONE;
			int		port		= (*i_pin).GetBoardChannel();
			int		portNum 	= (( port - 1 ) % 8 ) + 1;		//	the A port for this Port Module
			int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7

			GetMeasure( (RF_PORT)( portNum ), msrPort, msrMode, msrGain );

			switch( (int)msrPort )
			{
				case 1 :
					portModMsr[ portModNum ] = 0;		//	A
					break;
				case 2 :
					portModMsr[ portModNum ] = 3;		//	B
					break;
				case 3 :
					portModMsr[ portModNum ] = 1;		//	C
					break;
				case 4 :
					portModMsr[ portModNum ] = 2;		//	D
					break;
			}
		}

		for ( pin_index = 0; pin_index < npins; pin_index++ )
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueUnsignedS( RF32_GDT_PR_MEASURE_PORT_SWITCH, pin_index, *isite, portModMsr[ portModNum ] );
		}
	}

	if ( PropertyExists( RF32_GDT_PR_PORTA_SELECT_SWITCH ) && PropertyExists( RF32_GDT_PR_PORTA_DIRECT_SWITCH ) )	//	rf32
	{
		UnsignedS1D		selectPath ( 8,  1 );
		UnsignedS1D		directPath ( 8,  0 );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT				msrPort = RF_PORT_NONE;
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			int		port		= (*i_pin).GetBoardChannel();
			int		portNum 	= (( port - 1 ) % 8 ) + 1;			//	the A port for this Port Module
			int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
			bool	gainOn		= false;

			GetMeasure( (RF_PORT)( portNum ), msrPort, msrMode, msrGain );
			if ( msrGain == RF_PORT_GAIN_OFF )
			{
				directPath[ portModNum ] = 2;
			}
			else if ( msrGain == RF_PORT_GAIN_ON )
			{
				directPath[ portModNum ] = 1;
				gainOn = true;
			}
			else
			{
				directPath[ portModNum ] = 0;
			}

			if ( msrPort >= 0 )
			{
				if ( msrMode == RF_PORT_RCV_MODE_INCIDENT )
				{
					selectPath[ portModNum ] = 2;
				} 
				else if ( msrMode == RF_PORT_RCV_MODE_REFLECTED )
				{
					selectPath[ portModNum ] = 3;
				}
				else if (msrMode == RF_PORT_RCV_MODE_REFLECTED_SRC)
				{
					selectPath[portModNum] = 3;
				}
				else if ( msrMode == RF_PORT_RCV_MODE_SCALAR )
				{
					selectPath[ portModNum ] = gainOn ? 0 : 1;
				}
			}
			else
			{
				selectPath[ portModNum ] = 1;
			}
		}
		for ( pin_index = 0; pin_index < npins; pin_index++ )
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTA_SELECT_SWITCH, pin_index, *isite, selectPath[ portModNum ] );
			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTA_DIRECT_SWITCH, pin_index, *isite, directPath[ portModNum ] );
		}
	}

	if ( PropertyExists( RF32_GDT_PR_PORTB_SELECT_SWITCH ) && PropertyExists( RF32_GDT_PR_PORTB_DIRECT_SWITCH ) )		//	rf32
	{
		UnsignedS1D		selectPath( 8, 1 );
		UnsignedS1D		directPath( 8, 0 );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT				msrPort = RF_PORT_NONE;
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			int		port		= (*i_pin).GetBoardChannel();
			int		portNum 	= (( port - 1 ) % 8 ) + 9;			//	the B port for this Port Module
			int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
			bool	gainOn		= false;

			GetMeasure( (RF_PORT)( portNum ), msrPort, msrMode, msrGain );
			if ( msrGain == RF_PORT_GAIN_OFF )
			{
				directPath[ portModNum ] = 2;
			}
			else if ( msrGain == RF_PORT_GAIN_ON )
			{
				directPath[ portModNum ] = 1;
				gainOn = true;
			}
			else
			{
				directPath[ portModNum ] = 0;
			}

			if (msrPort > 0)
			{
				if (msrMode == RF_PORT_RCV_MODE_INCIDENT)
				{
					selectPath[portModNum] = 2;
				}
				else if (msrMode == RF_PORT_RCV_MODE_REFLECTED)
				{
					selectPath[portModNum] = 3;
				}
				else if (msrMode == RF_PORT_RCV_MODE_REFLECTED_SRC)
				{
					selectPath[portModNum] = 3;
				}
				else if (msrMode == RF_PORT_RCV_MODE_SCALAR)
				{
					selectPath[portModNum] = gainOn ? 0 : 1;
				}
			}
			else
			{
				selectPath[ portModNum ] = 1;
			}
		}
		for ( pin_index = 0; pin_index < npins; pin_index++ )
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTB_SELECT_SWITCH, pin_index, *isite, selectPath[ portModNum ] );
			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTB_DIRECT_SWITCH, pin_index, *isite, directPath[ portModNum ] );
		}
	}

	if ( PropertyExists( RF32_GDT_PR_PORTC_SELECT_SWITCH ) && PropertyExists( RF32_GDT_PR_PORTC_DIRECT_SWITCH ) )		//	rf32
	{
		UnsignedS1D		selectPath( 8, 1 );
		UnsignedS1D		directPath( 8, 0 );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT				msrPort = RF_PORT_NONE;
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			int		port		= (*i_pin).GetBoardChannel();
			int		portNum 	= (( port - 1 ) % 8 ) + 17;			//	the C port for this Port Module
			int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
			bool	gainOn		= false;

			GetMeasure( (RF_PORT)( portNum ), msrPort, msrMode, msrGain );
			if ( msrGain == RF_PORT_GAIN_OFF )
			{
				directPath[ portModNum ] = 2;
			}
			else if ( msrGain == RF_PORT_GAIN_ON )
			{
				directPath[ portModNum ] = 1;
				gainOn = true;
			}
			else
			{
				directPath[ portModNum ] = 0;
			}

			if ( msrPort >= 0 )
			{
				if ( msrMode == RF_PORT_RCV_MODE_INCIDENT )
				{
					selectPath[ portModNum ] = 2;
				} 
				else if ( msrMode == RF_PORT_RCV_MODE_REFLECTED )
				{
					selectPath[ portModNum ] = 3;
				}
				else if (msrMode == RF_PORT_RCV_MODE_REFLECTED_SRC)
				{
				    selectPath[portModNum] = 3;
				}
				else if ( msrMode == RF_PORT_RCV_MODE_SCALAR )
				{
					selectPath[ portModNum ] = gainOn ? 0 : 1;
				}
			}
			else
			{
				selectPath[ portModNum ] = 1;
			}
		}
		for ( pin_index = 0; pin_index < npins; pin_index++ )
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTC_SELECT_SWITCH, pin_index, *isite, selectPath[ portModNum ] );
			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTC_DIRECT_SWITCH, pin_index, *isite, directPath[ portModNum ] );
		}
	}

	if ( PropertyExists( RF32_GDT_PR_PORTD_SELECT_SWITCH ) && PropertyExists( RF32_GDT_PR_PORTD_DIRECT_SWITCH ) )		//	rf32
	{
		UnsignedS1D		selectPath( 8, 1 );
		UnsignedS1D		directPath( 8, 0 );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		int pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT				msrPort = RF_PORT_NONE;
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			int		port		= (*i_pin).GetBoardChannel();
			int		portNum 	= (( port - 1 ) % 8 ) + 25;			//	the D port for this Port Module
			int		portModNum 	= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
			bool	gainOn		= false;

			GetMeasure( (RF_PORT)( portNum ), msrPort, msrMode, msrGain );
			if ( msrGain == RF_PORT_GAIN_OFF )
			{
				directPath[ portModNum ] = 2;
			}
			else if ( msrGain == RF_PORT_GAIN_ON )
			{
				directPath[ portModNum ] = 1;
				gainOn = true;
			}
			else
			{
				directPath[ portModNum ] = 0;
			}
			if ( msrPort >= 0 )
			{
				if ( msrMode == RF_PORT_RCV_MODE_INCIDENT )
				{
					selectPath[ portModNum ] = 2;
				} 
				else if ( msrMode == RF_PORT_RCV_MODE_REFLECTED )
				{
					selectPath[ portModNum ] = 3;
				}
				else if (msrMode == RF_PORT_RCV_MODE_REFLECTED_SRC)
				{
					selectPath[portModNum] = 3;
				}
				else if ( msrMode == RF_PORT_RCV_MODE_SCALAR )
				{
					selectPath[ portModNum ] = gainOn ? 0 : 1;
				}
			}
			else
			{
				selectPath[ portModNum ] = 1;
			}
		}
		for ( pin_index = 0; pin_index < npins; pin_index++ )
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTD_SELECT_SWITCH, pin_index, *isite, selectPath[ portModNum ] );
			SetPropertyValueUnsignedS( RF32_GDT_PR_PORTD_DIRECT_SWITCH, pin_index, *isite, directPath[ portModNum ] );
		}
	}

	if ( PropertyExists( RF16_GDT_PR_PORTA_MSR_MODE_SWITCH ) && PropertyExists( RF16_GDT_PR_PORTB_MSR_MODE_SWITCH ) )		//	rf16
	{
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		int					pin_index;
		for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			RF_PORT				msrPort = RF_PORT_NONE;
			RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
			RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

			int		port			= (*i_pin).GetBoardChannel();
			//int		portNum 		= (( port - 1 ) % 8 ) + 1;			//	the A port for this Port Module
			//int		portModNum 		= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
			int		measModePortA 	= 0;
			int		measModePortB 	= 0;

			GetMeasure( (RF_PORT)( port ), msrPort, msrMode, msrGain );

			if ( msrMode == RF_PORT_RCV_MODE_INCIDENT )
			{
				measModePortA =  msrPort < 9 ? 1 : 0;
				measModePortB =  msrPort > 8 ? 1 : 0;
			} 
			else if ( msrMode == RF_PORT_RCV_MODE_REFLECTED )
			{
				measModePortA =  msrPort < 9 ? 2 : 0;
				measModePortB =  msrPort > 8 ? 2 : 0;
			}
			else //	if ( msrMode == RF_PORT_RCV_MODE_SCALAR )
			{
			}

#if 0
			printf( "\t #####  RF16_GDT_PR_PORTA_MSR_MODE_SWITCH : port %2d measModePortA %2d measModePortB %2d msrPort %2d mode %2d  gain %2d\n", 
					port, measModePortA, measModePortB, msrPort, msrMode, msrGain );
#endif

			SetPropertyValueUnsignedS( RF16_GDT_PR_PORTA_MSR_MODE_SWITCH, pin_index, *isite, measModePortA );
			SetPropertyValueUnsignedS( RF16_GDT_PR_PORTB_MSR_MODE_SWITCH, pin_index, *isite, measModePortB );
		}
	}


	//	port module resource
	//
	if ( PropertyExists( RF_GDT_PR_PORTA_NUM ) && PropertyExists( RF_GDT_PR_PORTA_PINNAME ) 
	  && PropertyExists( RF_GDT_PR_PORTB_NUM ) && PropertyExists( RF_GDT_PR_PORTB_PINNAME ) )
	{
		if ( PropertyExists( RF_GDT_PR_PORTC_NUM ) && PropertyExists( RF_GDT_PR_PORTC_PINNAME ) 
		  && PropertyExists( RF_GDT_PR_PORTD_NUM ) && PropertyExists( RF_GDT_PR_PORTD_PINNAME ) )
		{
			//	this would be the RF32 case with 4 port modules;
			//	RF16 only has 2 port modules
			//
			IntS1D				portArr( npins );
			StringS1D			pinStr ( npins );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			int	pin_index;
			for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{				
				int	port = (*i_pin).GetBoardChannel() - 1;

				portArr[ pin_index ] = port + 1;
				pinStr [ pin_index ] = (*i_pin).GetPinName();

				port %= 8;
				
				SetPropertyValueStringS( RF_GDT_PR_PORTA_PINNAME, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTB_PINNAME, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTC_PINNAME, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTD_PINNAME, pin_index, *isite, NO_PIN_SELECTED );

				SetPropertyValueIndexS( RF_GDT_PR_PORTA_NUM, pin_index, *isite, port );
				SetPropertyValueIndexS( RF_GDT_PR_PORTB_NUM, pin_index, *isite, port );
				SetPropertyValueIndexS( RF_GDT_PR_PORTC_NUM, pin_index, *isite, port );
				SetPropertyValueIndexS( RF_GDT_PR_PORTD_NUM, pin_index, *isite, port );
			}
			for ( pin_index = 0; pin_index < npins; pin_index++ )
			{
				for ( int idx = 0; idx < npins; idx++ )
				{
					if ( portArr[ idx ] < 9 )
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTA_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
					else if ( portArr[ idx ] < 17 )
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTB_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
					else if ( portArr[ idx ] < 25 )
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTC_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
					else
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTD_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
				}
			}
		}
		else 		//	this would be the RF16 case with 2 port modules;
		{
			IntS1D				portArr( npins );
			StringS1D			pinStr ( npins );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			int	pin_index;
			for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{				
				int	port = (*i_pin).GetBoardChannel() - 1;

				portArr[ pin_index ] = port + 1;
				pinStr [ pin_index ] = (*i_pin).GetPinName();

				port %= 8;
					
				SetPropertyValueStringS( RF_GDT_PR_PORTA_PINNAME, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTB_PINNAME, pin_index, *isite, NO_PIN_SELECTED );

				SetPropertyValueIndexS( RF_GDT_PR_PORTA_NUM, pin_index, *isite, port );
				SetPropertyValueIndexS( RF_GDT_PR_PORTB_NUM, pin_index, *isite, port );
			}
			for ( pin_index = 0; pin_index < npins; pin_index++ )
			{
				for ( int idx = 0; idx < npins; idx++ )
				{
					if ( portArr[ idx ] < 9 )
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTA_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
					else
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTB_PINNAME, pin_index, *isite, pinStr[ idx ] );
					}
				}
			}
		}
	}

	// port module mode
	//
	if( PropertyExists( RF_GDT_PR_PORTA_MODE ) && PropertyExists( RF_GDT_PR_PORTB_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_PORTA_MODE and RF_GDT_PR_PORTB_MODE exist\n" );

		if ( PropertyExists( RF_GDT_PR_PORTC_MODE ) && PropertyExists( RF_GDT_PR_PORTD_MODE ) )
		{
			StringS1D	modeStr( npins );
			IntS1D		port   ( npins );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			int	pin_index;
			for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				RFSetupModeS	locSetupMode = (RFSetupModeS)(setupMode[ 0 ][ pin_index ] | setupMode[ 1 ][ pin_index ]);

				SetPropertyValueStringS( RF_GDT_PR_PORTA_MODE, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTB_MODE, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTC_MODE, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTD_MODE, pin_index, *isite, NO_PIN_SELECTED );

				port[ pin_index ] = (*i_pin).GetBoardChannel();
				modeStr[ pin_index ] = NO_PIN_SELECTED;

				bool src = false;
				if ( locSetupMode & RF_SETUP_SOURCE )
				{
					RFSetupModeS  srcMode = (RFSetupModeS)( locSetupMode & ~( RF_SETUP_VECTOR | RF_MEASURE ) );

					StringS	srcStr = RFSetupModeS( srcMode ).GetText();
					int	spot		  = srcStr.Find( "::RF_" );
					if ( spot > 0 )
					{
						srcStr.Erase( 0, spot + 5 );
					}
					modeStr[ pin_index ] = srcStr;
					src = true;
				}
				if ( locSetupMode & RF_SETUP_MEASURE )
				{
					RFSetupModeS  msrMode = pinDoingMeasVector[ pin_index ] ? RF_MEASURE_VECTOR : RF_MEASURE;

					StringS	msrStr = RFSetupModeS( msrMode ).GetText();
					int	spot		  = msrStr.Find( "::RF_" );
					if ( spot > 0 )
					{
						msrStr.Erase( 0, spot + 5 );
					}
					if ( src )
					{
						modeStr[ pin_index ] += "+" + msrStr;
					}
					else
					{
						modeStr[ pin_index ] = msrStr;
					}
				}
			}
			for (pin_index = 0; pin_index < npins; pin_index++)
			{
				if (port[pin_index] < 9)
				{
					SetPropertyValueStringS(RF_GDT_PR_PORTA_MODE, pin_index, *isite, modeStr[pin_index]);
				}
				else if (port[pin_index] < 17)
				{
					SetPropertyValueStringS(RF_GDT_PR_PORTB_MODE, pin_index, *isite, modeStr[pin_index]);
				}
				else if (port[pin_index] < 25)
				{
					SetPropertyValueStringS(RF_GDT_PR_PORTC_MODE, pin_index, *isite, modeStr[pin_index]);
				}
				else
				{
					SetPropertyValueStringS(RF_GDT_PR_PORTD_MODE, pin_index, *isite, modeStr[pin_index]);
				}
			}
		}
		else 
		{
			StringS1D	modeStr( npins );
			IntS1D		port   ( npins );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			int	pin_index;
			for ( pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				RFSetupModeS	locSetupMode = (RFSetupModeS)(setupMode[ 0 ][ pin_index ] | setupMode[ 1 ][ pin_index ]);

				SetPropertyValueStringS( RF_GDT_PR_PORTA_MODE, pin_index, *isite, NO_PIN_SELECTED );
				SetPropertyValueStringS( RF_GDT_PR_PORTB_MODE, pin_index, *isite, NO_PIN_SELECTED );

				port[ pin_index ] = (*i_pin).GetBoardChannel();
				modeStr[ pin_index ] = NO_PIN_SELECTED;

				bool src = false;
				if ( locSetupMode & RF_SETUP_SOURCE )
				{
					RFSetupModeS  srcMode = (RFSetupModeS)( locSetupMode & ~( RF_SETUP_VECTOR | RF_MEASURE ) );

					StringS	srcStr = RFSetupModeS( srcMode ).GetText();
					int	spot		  = srcStr.Find( "::RF_" );
					if ( spot > 0 )
					{
						srcStr.Erase( 0, spot + 5 );
					}
					modeStr[ pin_index ] = srcStr;
					src = true;
				}
				if ( locSetupMode & RF_SETUP_MEASURE )
				{
					RFSetupModeS  msrMode = pinDoingMeasVector[ pin_index ] ? RF_MEASURE_VECTOR : RF_MEASURE;

					StringS	msrStr = RFSetupModeS( msrMode ).GetText();
					int	spot		  = msrStr.Find( "::RF_" );
					if ( spot > 0 )
					{
						msrStr.Erase( 0, spot + 5 );
					}
					if ( src )
					{
						modeStr[ pin_index ] += "+" + msrStr;
					}
					else
					{
						modeStr[ pin_index ] = msrStr;
					}
				}
			}
			for ( pin_index = 0; pin_index < npins; pin_index++ )
			{
				for ( int idx = 0; idx < npins; idx++ )
				{
					if ( port[ idx ] < 9 )
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTA_MODE, pin_index, *isite, modeStr[ idx ] );
					} 
					else
					{
						SetPropertyValueStringS( RF_GDT_PR_PORTB_MODE, pin_index, *isite, modeStr[ idx ] );
					} 
				}
			}
		}
	}

	// generator A level
	//
	if( PropertyExists( RF_GDT_PR_PORTA_LEVEL ) && PropertyExists( RF_GDT_PR_PORTB_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_PORTA_LEVEL and RF_GDT_PR_PORTB_LEVEL exist\n" );

		if ( PropertyExists( RF_GDT_PR_PORTC_LEVEL ) && PropertyExists( RF_GDT_PR_PORTD_LEVEL ) )
		{
			FloatM1D	gen_level( npins ); 
			RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_LEVEL_TONE_1, pins, gen_level );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
				if ( port < 9 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTA_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				} 
				else if ( port < 17 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTB_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				} 
				else if ( port < 25 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTC_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				} 
				else
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTD_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				}
			}
		}
		else
		{
			FloatM1D	gen_level( npins ); 
			RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_LEVEL_TONE_1, pins, gen_level );

			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
				if ( port < 9 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTA_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				} 
				else
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTB_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
				} 
			}
		}
	}

	// port module frequency
	//
	if( PropertyExists( RF_GDT_PR_PORTA_FREQUENCY ) && PropertyExists( RF_GDT_PR_PORTB_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_PORTA_FREQUENCY and RF_GDT_PR_PORTB_FREQUENCY exists\n" );

		if ( PropertyExists( RF_GDT_PR_PORTC_FREQUENCY ) && PropertyExists( RF_GDT_PR_PORTD_FREQUENCY ) )
		{
			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				FloatM  sourceAFreq	= pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_1 ) : 0.0;
				RF_PORT	port		= (RF_PORT)(*i_pin).GetBoardChannel();
				if ( port < 9 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTA_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				} 
				else if ( port < 17 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTB_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				} 
				else if ( port < 25 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTC_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				} 
				else
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTD_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				}
			}
		}
		else
		{
			const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
			utl_IPinMLIter		i_pin = ipins.Begin();

			for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
			{
				FloatM  sourceAFreq	= pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_1 ) : 0.0;
				RF_PORT	port		= (RF_PORT)(*i_pin).GetBoardChannel();
				if ( port < 9 )
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTA_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				} 
				else
				{
					SetPropertyValueFloatS( RF_GDT_PR_PORTB_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
				} 
			}
		}
	}

	//	Noise source connect
	//
	if( PropertyExists( RF_GDT_PR_NOISE_SOURCE_SW ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_SOURCE_SW exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			ConnectStateM	noiseConn = UTL_RF::GetSourceNoiseConnectState( pins[ pin_index ] );
			//	std::cout << "\t #### pin_index " << pin_index << "  site " << *isite << " : " << noiseConn << std::endl;
			if ( noiseConn[ *isite ] == CONNECT_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_NOISE_SOURCE_SW,  pin_index, *isite, 1 );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_NOISE_SOURCE_SW,  pin_index, *isite, 0 );
			}
		}
	}

	//	Noise source on or off
	//
	if( PropertyExists( RF_GDT_PR_NOISE_SOURCE_ON_OFF ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_SOURCE_ON_OFF exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFNoiseSourceM	noiseConn = UTL_RF::GetNoiseSource( pins[ pin_index ] );
			if ( noiseConn[ *isite ] == RF_NOISE_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_NOISE_SOURCE_ON_OFF,  pin_index, *isite, 1 );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_NOISE_SOURCE_ON_OFF,  pin_index, *isite, 0 );
			}
		}
	}

	UnsignedS1D		diplexerFreq ( 8, 0 );
	UnsignedS1D		discriminator( 8, 0 );
	FloatS1D		ifFilterFreq ( 8, 0 );
	UnsignedS1D		ifFilterType ( 8, 0 );

	for ( int portNum = 1; portNum <= 8; portNum++ )
	{
		//RF_PORT				msrPort	= RF_PORT_NONE;
		//RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
		//RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;

		RF_PORT_DISCRIMINATOR	discrim		= RF_PORT_DISCRIMINATOR_3_2GHZ;
		RF_PORT_DIPLEXER		diplexer	= RF_PORT_DIPLEXER_7MHZ;
		FloatS					filterFreq  = 1.0e6;
		UnsignedS				filterType  = 1;
		FloatS					gain  		= 0.0;

		//	GetMeasure( (RF_PORT)portNum, msrPort, msrMode, msrGain );
		//	if ( msrPort > 0 )
		{
			GetPortModuleDiscriminator( (RF_PORT)portNum, discrim  );
			GetPortModuleDiplexer	  ( (RF_PORT)portNum, diplexer );
			GetIFFilter	  			  ( (RF_PORT)portNum, filterFreq, filterType );
		}
		diplexerFreq [ portNum - 1 ] = diplexer;
		discriminator[ portNum - 1 ] = discrim;
		ifFilterFreq [ portNum - 1 ] = filterFreq;
		ifFilterType [ portNum - 1 ] = filterType;
	}

#if 0
	std::cout << "\t diplexer        : " << diplexerFreq  << std::endl;
	std::cout << "\t discriminator   : " << discriminator << std::endl;
	std::cout << "\t if filter freq  : " << ifFilterFreq  << std::endl;
	std::cout << "\t if filter type  : " << ifFilterType  << std::endl;
	std::cout << "\t port mod num    : " << portModNums   << std::endl;
#endif

	if( PropertyExists( RF_GDT_PR_MEAS_RF_GAIN ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_RF_GAIN exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	measRFGain = UTL_RF::GetMeasureRFGain( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_RF_GAIN, pin_index, *isite, measRFGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_PORT_DIPLEXER_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			int		portModNum = portModNums[ pin_index ];

			switch( diplexerFreq[ portModNum ] )
			{
				case RF_PORT_DIPLEXER_3200MHZ:
					SetPropertyValueFloatS(RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 3200.0e6);
					break;

				case RF_PORT_DIPLEXER_800MHZ:
					SetPropertyValueFloatS(RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 800.0e6);
					break;
				case RF_PORT_DIPLEXER_400MHZ:
					SetPropertyValueFloatS(RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 400.0e6);
					break;

				case	RF_PORT_DIPLEXER_200MHZ :
					SetPropertyValueFloatS( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 200.0e6 );
					break;

				case	RF_PORT_DIPLEXER_50MHZ :
					SetPropertyValueFloatS( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 50.0e6 );
					break;

				case	RF_PORT_DIPLEXER_7MHZ :
				default	:
					SetPropertyValueFloatS( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 7.0e6 );
					break;

				case	RF_PORT_DIPLEXER_BYPASS :
					SetPropertyValueFloatS( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY, pin_index, *isite, 0.0 );
					break;
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_PORT_RF_FILTER_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			int		portModNum = portModNums[ pin_index ];

			switch( discriminator[ portModNum ] )
			{
				case RF_PORT_DISCRIMINATOR_5GHZ:
					SetPropertyValueFloatS(RF_GDT_PR_PORT_RF_FILTER_FREQUENCY, pin_index, *isite, 5.0e9);
					SetPropertyValueStringS(RF_GDT_PR_PORT_RF_FILTER_TYPE, pin_index, *isite, " HighPass");
					break;

				case	RF_PORT_DISCRIMINATOR_3_2GHZ :
					SetPropertyValueFloatS ( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY, pin_index, *isite, 3.2e9 );
					SetPropertyValueStringS( RF_GDT_PR_PORT_RF_FILTER_TYPE, 	 pin_index, *isite, " HighPass" );
					break;

				case	RF_PORT_DISCRIMINATOR_1_6GHZ :
					SetPropertyValueFloatS ( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY, pin_index, *isite, 1.6e9 );
					SetPropertyValueStringS( RF_GDT_PR_PORT_RF_FILTER_TYPE, 	 pin_index, *isite, " HighPass" );
					break;

				case	RF_PORT_DISCRIMINATOR_BYPASS :
					SetPropertyValueFloatS ( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY, pin_index, *isite, 0.0e9 );
					SetPropertyValueStringS( RF_GDT_PR_PORT_RF_FILTER_TYPE, 	 pin_index, *isite, " ByPass" );
					break;
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_IF_FILTER ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_IF_FILTER exists\n" );
		//	printf( "\t RF_GDT_PR_MEAS_IF_FILTER_TYPE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			int		portModNum = portModNums[ pin_index ];

			SetPropertyValueFloatS ( RF_GDT_PR_MEAS_IF_FILTER, 	pin_index, *isite, ifFilterFreq[ portModNum ] );
			switch( ifFilterType[ portModNum ] )
			{
				case	0 :
					SetPropertyValueStringS( RF_GDT_PR_MEAS_IF_FILTER_TYPE, pin_index, *isite, " ByPass" );
					break;
				case	1 :
					SetPropertyValueStringS( RF_GDT_PR_MEAS_IF_FILTER_TYPE, pin_index, *isite, " BandPass" );
					break;
				case	2  :
					SetPropertyValueStringS( RF_GDT_PR_MEAS_IF_FILTER_TYPE, pin_index, *isite, " LowPass" );
					break;
				case	3 :
					SetPropertyValueStringS( RF_GDT_PR_MEAS_IF_FILTER_TYPE, pin_index, *isite, " HighPass" );
					break;
				case	4 :
					SetPropertyValueStringS( RF_GDT_PR_MEAS_IF_FILTER_TYPE, pin_index, *isite, "   Open" );
					break;
			}
		}
	}

	if( PropertyExists( RF_GDT_PR_MEASURE_LEVEL_OFFSET ) )
	{
		//	printf( "\t RF_GDT_PR_MEASURE_LEVEL_OFFSET exists\n" );

		FloatS1D	levelOffset( 8, 0.0 );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinDoingMeasure[ pin_index ] || pinDoingMeasVector[ pin_index ] )
			{
				int		portModNum	= portModNums[ pin_index ];
				FloatM	offset		= UTL_RF::GetMeasureLevelOffset( pins[ pin_index ] );

				levelOffset[ portModNum ] = offset[ *isite ];
			}
		}
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			int		portModNum = portModNums[ pin_index ];
			SetPropertyValueFloatS( RF_GDT_PR_MEASURE_LEVEL_OFFSET, pin_index, *isite, levelOffset[ portModNum ] );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	IF output connect information
	//
	if(  PropertyExists( RF_GDT_PR_IF_OUTPUT_DIGITIZER ) 				//	for RF32 
	  && PropertyExists( RF_GDT_PR_HIGH_GAIN_DIGITIZER ) )
	{
		//	printf( "\t RF_GDT_PR_IF_OUTPUT_DIGITIZER exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			const utl_IPinML		iPins	= UTL_GetInternalPinML( pins[ pin_index ] );
				  utl_IPinMLIter	iterPin	= iPins.Begin();
				  int				port	= (*iterPin).GetBoardChannel();

			if ( IsDigitizerHighGain( port ) )
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, false );
				SetPropertyValueBoolS( RF_GDT_PR_HIGH_GAIN_DIGITIZER, pin_index, *isite, true  );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, true  );
				SetPropertyValueBoolS( RF_GDT_PR_HIGH_GAIN_DIGITIZER, pin_index, *isite, false );
			}
		}
	}
	else if( PropertyExists( RF_GDT_PR_IF_OUTPUT_DIGITIZER ) )			//	for RF16 
	{
		//	printf( "\t RF_GDT_PR_IF_OUTPUT_DIGITIZER exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			const utl_IPinML		iPins	= UTL_GetInternalPinML( pins[ pin_index ] );
				  utl_IPinMLIter	iterPin	= iPins.Begin();
				  int				port	= (*iterPin).GetBoardChannel();

			ConnectStateM	connState = UTL_RF::GetIFOutputConnectState( pins[ pin_index ] );
			if ( connState == CONNECT_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, IsDigitizerSet( port ) );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, false );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_IF_OUTPUT_MONITOR ) )
	{
		//	printf( "\t RF_GDT_PR_IF_OUTPUT_MONITOR exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			const utl_IPinML		iPins	= UTL_GetInternalPinML( pins[ pin_index ] );
				  utl_IPinMLIter	iterPin	= iPins.Begin();
				  int				port	= (*iterPin).GetBoardChannel();

			ConnectStateM	connState = UTL_RF::GetIFOutputConnectState( pins[ pin_index ] );
			if ( connState == CONNECT_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_MONITOR, pin_index, *isite, IsMonitorSet( port ) );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_MONITOR, pin_index, *isite, false );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_IF_OUTPUT_EXTERNAL ) )		//	RF16 only
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			const utl_IPinML		iPins	= UTL_GetInternalPinML( pins[ pin_index ] );
				  utl_IPinMLIter	iterPin	= iPins.Begin();
				  int				port	= (*iterPin).GetBoardChannel();

			ConnectStateM	connState = UTL_RF::GetIFOutputConnectState( pins[ pin_index ] );
			if ( connState == CONNECT_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_EXTERNAL, pin_index, *isite, IsExternalSet( port ) );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_EXTERNAL, pin_index, *isite, false );
			}
		}
	}

	if( PropertyExists( RF_GDT_PR_LOG_AMP_DIGITIZER ) && PropertyExists( RF_GDT_PR_IF_OUTPUT_DIGITIZER ) )
	{
		//	printf( "\t RF_GDT_PR_LOG_AMP_DIGITIZER exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			ConnectStateM	connState = UTL_RF::GetLogAmpConnectState( pins[ pin_index ] );
			if ( connState[ *isite ] == CONNECT_ON )
			{
				SetPropertyValueBoolS( RF_GDT_PR_LOG_AMP_DIGITIZER,	  pin_index, *isite, 1 );
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, 0 );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_LOG_AMP_DIGITIZER,	  pin_index, *isite, 0 );
				SetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_DIGITIZER, pin_index, *isite, 1 );
			}
		}
	}

#if 0
	if( PropertyExists( RF_GDT_PR_LOG_AMP_ABUS1 ) )			//	RF16 only
	{
		//	printf( "\t RF_GDT_PR_LOG_AMP_ABUS1 exists\n" );
		//	ConnectStateM1D	connState = UTL_RF::GetIFOutputConnectState( pins );
		//	SetPropertyValueBoolM1D( RF_GDT_PR_LOG_AMP_ABUS1, pins, (BoolM1D)(UTL_RF::GetLogAmpConnectState( pins, RF_LOG_AMP_ABUS1 )) );
	}
	if( PropertyExists( RF_GDT_PR_LOG_AMP_ABUS3 ) )			//	RF16 only
	{
		//	printf( "\t RF_GDT_PR_LOG_AMP_ABUS3 exists\n" );
		//	ConnectStateM1D	connState = UTL_RF::GetIFOutputConnectState( pins );
		//	SetPropertyValueBoolM1D( RF_GDT_PR_LOG_AMP_ABUS3, pins, (BoolM1D)(UTL_RF::GetLogAmpConnectState( pins, RF_LOG_AMP_ABUS3 )) );
	}
#endif

	//	markers and quiet mode information
	//
#if 0
	if( PropertyExists( RF_GDT_PR_TONE1_ENABLE_MARKER1 ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_ENABLE_MARKER1 exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE1_ENABLE_MARKER1, pins, UTL_RF::GetAWGMarker( pins, DSP_MARKER_1 ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_ENABLE_MARKER2 ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_ENABLE_MARKER2 exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE1_ENABLE_MARKER2, pins, UTL_RF::GetAWGMarker( pins, DSP_MARKER_1 ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_ENABLE_MARKER1 ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_ENABLE_MARKER1 exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE2_ENABLE_MARKER1, pins, UTL_RF::GetAWGMarker( pins, DSP_MARKER_1 ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_ENABLE_MARKER2 ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_ENABLE_MARKER2 exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE2_ENABLE_MARKER2, pins, UTL_RF::GetAWGMarker( pins, DSP_MARKER_1 ) );
	}
#endif

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	AWG information
	//
	//		Tone 1
	//
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_MODULATION_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_MODULATION_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( ! pinUsingModSrc1[ pin_index ] )							//	if using modulation, set it else forget about it
			{
				SetPropertyValueStringS( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, pin_index, *isite, NOTHING_SELECTED );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_START_SYNC_REF ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_START_SYNC_REF exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_START_SYNC_REF, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_START_SYNC_REF, pins, UTL_RF::GetAWGSyncRef( pins, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_STEP_SYNC_REF, pins, UTL_RF::GetAWGSyncRef( pins, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_STEP_STATUS exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_STATUS, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE1_AWG_STATUS, pins, UTL_RF::GetAWGStatus( pins ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_I_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_I_AWG_STEP_STATUS exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D channelStatus(npins, "   N/A");
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
					DSPPropertyManager->ReadProperty( UTL_DSP_PR_STATUS, iAwgPins, channelStatus );
				}
			}
			SetPropertyValueStringS( RF_GDT_PR_TONE1_I_AWG_STATUS, pin_index, *isite, channelStatus[ *isite ][ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_Q_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_Q_AWG_STEP_STATUS exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D channelStatus(npins, "   N/A");
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
					DSPPropertyManager->ReadProperty( UTL_DSP_PR_STATUS, iAwgPins, channelStatus );
				}
			}
			SetPropertyValueStringS( RF_GDT_PR_TONE1_Q_AWG_STATUS, pin_index, *isite, channelStatus[ *isite ][ 0 ] );
		}
	}

    // Trigger state properties
	if (PropertyExists( RF_GDT_PR_TONE1_START_TRIGGER_I )) 
	{
		//	printf( "\t RF_GDT_PR_TONE1_START_TRIGGER_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_START_TRIGGER_I, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE1_START_TRIGGER_Q )) 
	{
		//	printf( "\t RF_GDT_PR_TONE1_START_TRIGGER_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_START_TRIGGER_Q, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE1_NEXT_TRIGGER_I )) 
	{
		//	printf( "\t RF_GDT_PR_TONE1_NEXT_TRIGGER_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_NEXT, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_NEXT_TRIGGER_I, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q )) 
	{
		//	printf( "\t RF_GDT_PR_TONE1_NEXT_TRIGGER_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_NEXT, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}

	// Trigger syncref properties
	if (PropertyExists(RF_GDT_PR_TONE1_START_SYNC_REF_I))
	{
		//	printf( "\t RF_GDT_PR_TONE1_START_SYNC_REF_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE1_START_SYNC_REF_I, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE1_START_SYNC_REF_I, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE1_START_SYNC_REF_Q))
	{
		//	printf( "\t RF_GDT_PR_TONE1_START_SYNC_REF_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE1_START_SYNC_REF_Q, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE1_START_SYNC_REF_Q, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE1_NEXT_SYNC_REF_I))
	{
		//	printf( "\t RF_GDT_PR_TONE1_NEXT_SYNC_REF_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q))
	{
		//	printf( "\t RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}

	//		Tone 2
	//
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_MODULATION_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_MODULATION_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( ! pinUsingModSrc1[ pin_index ] )							//	if not using modulation, set it else forget about it
			{
				SetPropertyValueStringS( RF_GDT_PR_TONE2_AWG_MODULATION_MODE, pin_index, *isite, NOTHING_SELECTED );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_START_SYNC_REF ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_START_SYNC_REF exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_START_SYNC_REF, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_START_SYNC_REF, pins, UTL_RF::GetAWGSyncRef( pins, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_STEP_SYNC_REF, pins, UTL_RF::GetAWGSyncRef( pins, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_STEP_STATUS exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_STATUS, pins, StringM1D( npins, NOTHING_SELECTED ) );
		//	SetPropertyValueStringM1D( RF_GDT_PR_TONE2_AWG_STATUS, pins, UTL_RF::GetAWGStatus( pins ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_I_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_I_AWG_STEP_STATUS exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D channelStatus(npins, "   N/A");
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
					DSPPropertyManager->ReadProperty( UTL_DSP_PR_STATUS, iAwgPins, channelStatus );
				}
			}
			SetPropertyValueStringS( RF_GDT_PR_TONE2_I_AWG_STATUS, pin_index, *isite, channelStatus[ *isite ][ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_Q_AWG_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_Q_AWG_STEP_STATUS exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D channelStatus(npins, "   N/A");
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
					DSPPropertyManager->ReadProperty( UTL_DSP_PR_STATUS, iAwgPins, channelStatus );
				}
			}
			SetPropertyValueStringS( RF_GDT_PR_TONE2_Q_AWG_STATUS, pin_index, *isite, channelStatus[ *isite ][ 0 ] );
		}
	}


    // Trigger state properties
	if (PropertyExists( RF_GDT_PR_TONE2_START_TRIGGER_I )) 
	{
		//	printf( "\t RF_GDT_PR_TONE2_START_TRIGGER_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_START_TRIGGER_I, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE2_START_TRIGGER_Q )) 
	{
		//	printf( "\t RF_GDT_PR_TONE2_START_TRIGGER_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_START_TRIGGER_Q, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE2_NEXT_TRIGGER_I )) 
	{
		//	printf( "\t RF_GDT_PR_TONE2_NEXT_TRIGGER_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_NEXT, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_NEXT_TRIGGER_I, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}
	if (PropertyExists( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q )) 
	{
		//	printf( "\t RF_GDT_PR_TONE2_NEXT_TRIGGER_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_NEXT, awgPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}

	// Trigger syncref properties
	if (PropertyExists(RF_GDT_PR_TONE2_START_SYNC_REF_I))
	{
		//	printf( "\t RF_GDT_PR_TONE2_START_SYNC_REF_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE2_START_SYNC_REF_I, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE2_START_SYNC_REF_I, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE2_START_SYNC_REF_Q))
	{
		//	printf( "\t RF_GDT_PR_TONE2_START_SYNC_REF_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE2_START_SYNC_REF_Q, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE2_START_SYNC_REF_Q, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE2_NEXT_SYNC_REF_I))
	{
		//	printf( "\t RF_GDT_PR_TONE2_NEXT_SYNC_REF_I exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	if (PropertyExists(RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q))
	{
		//	printf( "\t RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
			{
				PinML		awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
				if ( awgPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, awgPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	TONE 1 Waveform & Sequence Information
	//
#if 	0
	if( PropertyExists( RF_GDT_PR_TONE1_WAVEFORM_NAME ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_WAVEFORM_NAME exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE1_WAVEFORM_NAME, pins, StringS1D( npins, NOTHING_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringS1D	waveforms = UTL_RF::GetWaveforms( pins[ pin_index ] );
			for ( int wvfrm_index = 0 ; wvfrm_index < waveforms.GetSize() ; wvfrm_index++ )
			{
				if ( waveforms[ wvfrm_index ] == currWaveform1[ pin_index ] )
				{
					SetPropertyValueStringM( RF_GDT_PR_TONE1_WAVEFORM_NAME, pins[pin_index], currWaveform1[ pin_index ] );
					break;
				}
			}
		}
	}
#endif
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	sampleRate = (pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ) ? UTL_RF::GetWaveformSampleRate( currWaveform1[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : 0.0;
			if ( sampleRate == UTL_VOID )
			{
				sampleRate = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I, pin_index, *isite, sampleRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	sampleRate = (pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL) ? UTL_RF::GetWaveformSampleRate( currWaveform1[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : 0.0;
			if ( sampleRate == UTL_VOID )
			{
				sampleRate = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q, pin_index, *isite, sampleRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	filterFreq = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetWaveformFilterFrequency( currWaveform1[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : 0.0;
			if ( filterFreq == UTL_VOID )
			{
				filterFreq = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I, pin_index, *isite, filterFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	filterFreq = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetWaveformFilterFrequency( currWaveform1[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : 0.0;
			if ( filterFreq == UTL_VOID )
			{
				filterFreq = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q, pin_index, *isite, filterFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	maxVolts = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetWaveformMaxVoltage( currWaveform1[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : 0.0;
			if ( maxVolts == UTL_VOID )
			{
				maxVolts = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I, pin_index, *isite, maxVolts[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	maxVolts = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetWaveformMaxVoltage( currWaveform1[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : 0.0;
			if ( maxVolts == UTL_VOID )
			{
				maxVolts = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q, pin_index, *isite, maxVolts[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM	loopCount = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? (UTL_RF::GetWaveformLoopCount( currWaveform1[ pin_index ], RF_MODULATION_I, RF_TONE_1 )) : 1;
			if ( loopCount == UTL_VOID )
			{
				loopCount = 0;
			}
			SetPropertyValueUnsignedS( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I, pin_index, *isite, loopCount[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM	loopCount = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? (UTL_RF::GetWaveformLoopCount( currWaveform1[ pin_index ], RF_MODULATION_Q, RF_TONE_1 )) : 1;
			if ( loopCount == UTL_VOID )
			{
				loopCount = 0;
			}
			SetPropertyValueUnsignedS( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q, pin_index, *isite, loopCount[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I exists\n" );
		RFSamplingModeM1D	sampleMode( npins, (RFSamplingModeM)RF_SAMPLING_AUTO );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingSource[ pin_index ] )
			{
				sampleMode = UTL_RF::GetAWGSamplingMode( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 );
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I, pin_index, *isite, sampleMode[ *isite ][ pin_index ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q exists\n" );
		RFSamplingModeM1D	sampleMode( npins, (RFSamplingModeM)RF_SAMPLING_AUTO );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingSource[ pin_index ] )
			{
				sampleMode = UTL_RF::GetAWGSamplingMode( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 );
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q, pin_index, *isite, sampleMode[ *isite ][ pin_index ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	carrier = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetAWGCarrier( pins[ pin_index ], RF_MODULATION_I, RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I, pin_index, *isite, carrier[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	carrier = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetAWGCarrier( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q, pin_index, *isite, carrier[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	scaleFactor = 1.00;	//	( pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] > 0 ) ? UTL_RF::GetWaveformScaleFactor( selectedWaveform[ pin_index ], RF_MODULATION_I ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I, pin_index, *isite, scaleFactor[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	scaleFactor = 1.00;	//	( pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] > 0 ) ? UTL_RF::GetWaveformScaleFactor( selectedWaveform[ pin_index ], RF_MODULATION_Q ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_Q, pin_index, *isite, scaleFactor[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			DSPQInversionM	qmode = pinUsingSource[ pin_index ] && currWaveform1[ pin_index ] != NULL ? UTL_RF::GetAWGQInversion( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_1 ) : (DSPQInversionM)DSP_Q_NORMAL;
			SetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE, pin_index, *isite, qmode[ *isite ] );
		}
	}

#if 0
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_I exists\n" );
		//	SetPropertyValueUnsignedM1D( RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_I, pins, UTL_RF::GetWaveformOffset( selectedWaveform, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_Q exists\n" );
		//	SetPropertyValueUnsignedM1D( RF_GDT_PR_TONE1_AWG_WAVEFORM_OFFSET_Q, pins, UTL_RF::GetWaveformOffset( selectedWaveform, RF_MODULATION_Q ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_I exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_I, pins, UTL_RF::GetWaveformSamples( selectedWaveform, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_Q exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLES_Q, pins, UTL_RF::GetWaveformSamples( selectedWaveform, RF_MODULATION_Q ) );
	}
#endif


	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	TONE 2 Waveform & Sequence Information
	//
#if 	0
	if( PropertyExists( RF_GDT_PR_TONE2_WAVEFORM_NAME ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_WAVEFORM_NAME exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_TONE2_WAVEFORM_NAME, pins, StringS1D( npins, NOTHING_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringS1D	waveforms = UTL_RF::GetWaveforms( pins[ pin_index ] );
			for ( int wvfrm_index = 0 ; wvfrm_index < waveforms.GetSize() ; wvfrm_index++ )
			{
				if ( waveforms[ wvfrm_index ] == currWaveform2[ pin_index ] )
				{
					SetPropertyValueStringM( RF_GDT_PR_TONE2_WAVEFORM_NAME, pins[pin_index], currWaveform2[ pin_index ] );
					break;
				}
			}
		}
	}
#endif
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	sampleRate = (pinUsingSource[ pin_index ] && currWaveform2 != NULL) ? UTL_RF::GetWaveformSampleRate( currWaveform2[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : 0.0;
			if ( sampleRate == UTL_VOID )
			{
				sampleRate = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I, pin_index, *isite, sampleRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	sampleRate = (pinUsingSource[ pin_index ] && currWaveform2 != NULL) ? UTL_RF::GetWaveformSampleRate( currWaveform2[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : 0.0;
			if ( sampleRate == UTL_VOID )
			{
				sampleRate = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q, pin_index, *isite, sampleRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	filterFreq = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetWaveformFilterFrequency( currWaveform2[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : 0.0;
			if ( filterFreq == UTL_VOID )
			{
				filterFreq = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I, pin_index, *isite, filterFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	filterFreq = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetWaveformFilterFrequency( currWaveform2[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : 0.0;
			if ( filterFreq == UTL_VOID )
			{
				filterFreq = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q, pin_index, *isite, filterFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	maxVolts = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetWaveformMaxVoltage( currWaveform2[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : 0.0;
			if ( maxVolts == UTL_VOID )
			{
				maxVolts = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I, pin_index, *isite, maxVolts[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	maxVolts = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetWaveformMaxVoltage( currWaveform2[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : 0.0;
			if ( maxVolts == UTL_VOID )
			{
				maxVolts = 0.0;
			}
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q, pin_index, *isite, maxVolts[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I ) )
	{
		//      printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM       loopCount = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? (UTL_RF::GetWaveformLoopCount( currWaveform2[ pin_index ], RF_MODULATION_I, RF_TONE_2 )) : 1;
			if ( loopCount == UTL_VOID )
			{
				loopCount = 0;
			}
			SetPropertyValueUnsignedS( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I, pin_index, *isite, loopCount[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q ) )
	{
		//      printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			UnsignedM       loopCount = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? (UTL_RF::GetWaveformLoopCount( currWaveform2[ pin_index ], RF_MODULATION_Q, RF_TONE_2 )) : 1;
			if ( loopCount == UTL_VOID )
			{
				loopCount = 0;
			}
			SetPropertyValueUnsignedS( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q, pin_index, *isite, loopCount[ *isite ] );
			}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I exists\n" );
		RFSamplingModeM1D	sampleMode( npins, (RFSamplingModeM)RF_SAMPLING_AUTO );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingSource[ pin_index ] )
			{
				sampleMode = UTL_RF::GetAWGSamplingMode( pins[ pin_index ], RF_MODULATION_I, RF_TONE_2 );
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I, pin_index, *isite, sampleMode[ *isite ][ pin_index ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q exists\n" );
		RFSamplingModeM1D	sampleMode( npins, (RFSamplingModeM)RF_SAMPLING_AUTO );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( pinUsingSource[ pin_index ] )
			{
				sampleMode = UTL_RF::GetAWGSamplingMode( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_2 );
			}
			SetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q, pin_index, *isite, sampleMode[ *isite ][ pin_index ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	carrier = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetAWGCarrier( pins[ pin_index ], RF_MODULATION_I, RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I, pin_index, *isite, carrier[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	carrier = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetAWGCarrier( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q, pin_index, *isite, carrier[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	scaleFactor = 1.0;	//	( pinUsingSource[ pin_index ] && currWaveform2[ pin_index ] > 0 ) ? UTL_RF::GetWaveformScaleFactor( selectedWaveform[ pin_index ], RF_MODULATION_I ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I, pin_index, *isite, scaleFactor[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_Q exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	scaleFactor = 1.0;	//	( pinUsingSource[ pin_index ] && currWaveform2[ pin_index ] > 0 ) ? UTL_RF::GetWaveformScaleFactor( selectedWaveform[ pin_index ], RF_MODULATION_Q ) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_Q, pin_index, *isite, scaleFactor[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			DSPQInversionM	qmode = pinUsingSource[ pin_index ] && currWaveform2 != NULL ? UTL_RF::GetAWGQInversion( pins[ pin_index ], RF_MODULATION_Q, RF_TONE_2 ) : (DSPQInversionM)DSP_Q_NORMAL;
			SetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE, pin_index, *isite, qmode[ *isite ] );
		}
	}

#if 0
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_I exists\n" );
		//	SetPropertyValueUnsignedM1D( RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_I, pins, UTL_RF::GetWaveformOffset( selectedWaveform, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_Q exists\n" );
		//	SetPropertyValueUnsignedM1D( RF_GDT_PR_TONE2_AWG_WAVEFORM_OFFSET_Q, pins, UTL_RF::GetWaveformOffset( selectedWaveform, RF_MODULATION_Q ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_I ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_I exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_I, pins, UTL_RF::GetWaveformSamples( selectedWaveform, RF_MODULATION_I ) );
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_Q ) )
	{
		//	printf( "\t RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_Q exists\n" );
		//	SetPropertyValueFloatM1D( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLES_Q, pins, UTL_RF::GetWaveformSamples( selectedWaveform, RF_MODULATION_Q ) );
	}
#endif


	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	Measure information
	//
	if( PropertyExists( RF_GDT_PR_MEAS_RESBW_USER_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_RESBW_USER_MODE exists\n" );
		IntM1D	mode = GetPropertyValueIndexM1D( RF_GDT_PR_MEAS_RESBW_USER_MODE, pins );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			if ( ! pinDoingMeasure[ pin_index ] )									//	if not involved in measure, set it else forget about it
			{
				SetPropertyValueStringS( RF_GDT_PR_MEAS_RESBW_USER_MODE, pin_index, *isite, NOTHING_SELECTED );
			}
			else
			{
				SetPropertyValueIndexS( RF_GDT_PR_MEAS_RESBW_USER_MODE, pin_index, *isite, MeasureUserUsed );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFMeasureModeM	measMode = UTL_RF::GetMeasureMode( pins[ pin_index ] );
			//	measMode.Print();
			SetPropertyValueIntS( RF_GDT_PR_MEAS_MODE, pin_index, *isite, measMode[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	measFreq = UTL_RF::GetMeasureFrequency( pins[ pin_index ] );
			//	measFreq.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_FREQUENCY, pin_index, *isite, measFreq[ *isite ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_MEAS_LEVEL ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_LEVEL exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	measLevel = UTL_RF::GetMeasureLevel( pins[ pin_index ] );
			//	measLevel.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_LEVEL, pin_index, *isite, measLevel[ *isite ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_MEAS_IF_GAIN ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_IF_GAIN exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	measIFGain = UTL_RF::GetMeasureIFGain( pins[ pin_index ] );
			//	measIFGain.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_IF_GAIN, pin_index, *isite, measIFGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_AVERAGE_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_AVERAGE_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFAverageModeM	averageMode = UTL_RF::GetMeasureAverageMode( pins[ pin_index ] );
			//	averageMode.Print();
			SetPropertyValueIntS( RF_GDT_PR_MEAS_AVERAGE_MODE, pin_index, *isite, averageMode[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  averages = UTL_RF::GetMeasureAverages( pins[ pin_index ] );
			//	averages.Print();
			SetPropertyValueUnsignedS( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pin_index, *isite, averages[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_SYNC_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_SYNC_MODE exists\n" );
		RFSyncModeS		syncMode( RF_SYNC_MODE_SYNCHRONOUS );
		RFPropertyManager->GetProperty( UTL_RF_PR_SYNC_MODE, syncMode );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			if ( pinDoingMeasure[ pin_index ] )
			{
				SetPropertyValueBoolS( RF_GDT_PR_MEAS_SYNC_MODE, pin_index, *isite, syncMode == RF_SYNC_MODE_ASYNCHRONOUS );
			}
			else
			{
				SetPropertyValueBoolS( RF_GDT_PR_MEAS_SYNC_MODE, pin_index, *isite, false );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_SYNC_DDC ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_SYNC_DDC exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			BoolM1D		syncDDC( 1, false );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, (PinML)digPins, syncDDC );
				}
			}
			SetPropertyValueBoolS( RF_GDT_PR_MEAS_SYNC_DDC, pin_index, *isite, syncDDC[ *isite ][ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_UTP_SYNC ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_UTP_SYNC exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			BoolM1D		utpSync( 1, false );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, (PinML)digPins, utpSync );
				}
			}
			SetPropertyValueBoolS( RF_GDT_PR_MEAS_UTP_SYNC, pin_index, *isite, utpSync[ *isite ][ 0 ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_MEAS_RESBW ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_RESBW exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	resBW = UTL_RF::GetMeasureResolutionBandwidth( pins[ pin_index ] );
			//	resBW.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_RESBW, pin_index, *isite, resBW[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_SAMPLE_POINTS ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_SAMPLE_POINTS exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  samples = UTL_RF::GetMeasureSamples( pins[ pin_index ] );
			//	samples.Print();
			SetPropertyValueUnsignedS( RF_GDT_PR_MEAS_SAMPLE_POINTS, pin_index, *isite, samples[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_SAMPLE_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_SAMPLE_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	sampleFreq = UTL_RF::GetMeasureSampleRate( pins[ pin_index ] );
			//	sampleFreq.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_SAMPLE_FREQUENCY, pin_index, *isite, sampleFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_IF_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_IF_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	ifFreq = UTL_RF::GetMeasureIFFrequency( pins[ pin_index ] );
			//	ifFreq.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_IF_FREQUENCY, pin_index, *isite, ifFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_FOURIER_BIN ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_FOURIER_BIN exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  bin = UTL_RF::GetMeasureBin( pins[ pin_index ] );
			//	bin.Print();
			SetPropertyValueUnsignedS( RF_GDT_PR_MEAS_FOURIER_BIN, pin_index, *isite, bin[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_UTP ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_UTP exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM 	samples		= UTL_RF::GetMeasureSamples( pins[ pin_index ] );
			FloatM		sampleRate	= UTL_RF::GetMeasureSampleRate( pins[ pin_index ] );
			double		utp 		=  (sampleRate[ *isite ] > 0.0) ? (double)(samples[ *isite ] / sampleRate[ *isite ]) : 0.0;
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_UTP, pin_index, *isite, utp );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEASURE_PATH_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_MEASURE_PATH_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFPathModeM	pathMode = UTL_RF::GetPathMode( pins[ pin_index ] );
			SetPropertyValueIntS( RF_GDT_PR_MEASURE_PATH_MODE, pin_index, *isite, pathMode[ *isite ] );
		}
	}

	//	User measure information
	//
	if( PropertyExists( RF_GDT_PR_MEAS_LO_OFFSET ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_LO_OFFSET exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	loOffset = UTL_RF::GetMeasureLOOffset( pins[ pin_index ] );
			//	loOffset.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_LO_OFFSET, pin_index, *isite, loOffset[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_FILTER_TYPE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_FILTER_TYPE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFFilterTypeM	filterType = UTL_RF::GetMeasureFilterType( pins[ pin_index ] );
			//	filterType.Print();
			SetPropertyValueIntS( RF_GDT_PR_MEAS_FILTER_TYPE, pin_index, *isite, filterType[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_FILTER_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_FILTER_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	filterFreq = UTL_RF::GetMeasureFilterFrequency( pins[ pin_index ] );
			//	filterFreq.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_FILTER_FREQUENCY, pin_index, *isite, filterFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	diplexerFreq = UTL_RF::GetMeasureDiplexerFrequency( pins[ pin_index ] );
			//	diplexerFreq.Print();
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY, pin_index, *isite, diplexerFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_OCCUPIED_BW ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_OCCUPIED_BW exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	occupiedBW = UTL_RF::GetMeasureOccupiedBandwidth( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_MEAS_OCCUPIED_BW, pin_index, *isite, occupiedBW[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEAS_PERFORMANCE ) )
	{
		//	printf( "\t RF_GDT_PR_MEAS_PERFORMANCE exists\n" );
		RFPerformanceS	measPerformance;
		RFPropertyManager->GetProperty( UTL_RF_PR_MEASURE_PERFORMANCE, measPerformance );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			SetPropertyValueIntS( RF_GDT_PR_MEAS_PERFORMANCE, pin_index, *isite, measPerformance );
		}
	}

	if( PropertyExists( RF_GDT_PR_INVALID_MEASURE ) )
	{
		//	printf( "\t RF_GDT_PR_INVALID_MEASURE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	invalidMeas = UTL_RF::GetInvalidMeasureValue( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_INVALID_MEASURE, pin_index, *isite, invalidMeas[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_MEASURE_TIMEOUT ) )
	{
		//	printf( "\t RF_GDT_PR_MEASURE_TIMEOUT exists\n" );
		FloatM1D  timeoutM1D( npins,  (FloatM)(UTL_RF::GetTimeout()) );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			SetPropertyValueFloatS( RF_GDT_PR_MEASURE_TIMEOUT, pin_index, *isite, timeoutM1D[ *isite ][ pin_index ] );
		}
	}

	if( PropertyExists( RF_GDT_PR_ONE_PORT_DATA_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_ONE_PORT_DATA_MODE exists\n" );
		IntM1D 	mode( npins, RF_DATA_CALIBRATED );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			IntS	mode = (int)GetPropertyValueIntS( RF_GDT_PR_ONE_PORT_DATA_MODE, pins[ pin_index ] );
			if ( mode < 0 )
			{
				mode = RF_DATA_CALIBRATED;
			}
			SetPropertyValueIntS( RF_GDT_PR_ONE_PORT_DATA_MODE, pin_index, *isite, mode );
		}
	}
	if( PropertyExists( RF_GDT_PR_ONE_PORT_RESULT_TYPE ) )
	{
		//	printf( "\t RF_GDT_PR_ONE_PORT_RESULT_TYPE exists\n" );
		IntM1D 	type( npins, RF_VECTOR_CARTESIAN );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			IntS	type = (int)GetPropertyValueIntS( RF_GDT_PR_ONE_PORT_RESULT_TYPE, pins[ pin_index ] );
			if ( type < 0 )
			{
				type = RF_VECTOR_CARTESIAN;
			}
			SetPropertyValueIntS( RF_GDT_PR_ONE_PORT_RESULT_TYPE, pin_index, *isite, type );
		}
	}
	
#if 0
	if ( PropertyExists( RF_GDT_PR_MEASURE_RESULT_RE ) )
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatS	value = 3.141598;		//	GetPropertyValueFloatS	( RF_GDT_PR_MEASURE_RESULT_RE, pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_MEASURE_RESULT_RE, pin_index, *isite, value );
		}
	}
	if ( PropertyExists( RF_GDT_PR_MEASURE_RESULT_IM ) )
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatS	value = 2.719832;		//	GetPropertyValueFloatS	( RF_GDT_PR_MEASURE_RESULT_IM, pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_MEASURE_RESULT_IM, pin_index, *isite, value );
		}
	}
#endif

	if ( PropertyExists( RF_GDT_PR_NOISE_RESULT_FACTOR ) )
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatS	value = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_RESULT_FACTOR, pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_RESULT_FACTOR, pin_index, *isite, value );
		}
	}
	if ( PropertyExists( RF_GDT_PR_NOISE_RESULT_FIGURE ) )
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatS	value = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_RESULT_FIGURE, pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_RESULT_FIGURE, pin_index, *isite, value );
		}
	}
	if ( PropertyExists( RF_GDT_PR_NOISE_RESULT_DUT_GAIN ) )
	{
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatS	value = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_RESULT_DUT_GAIN, pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_RESULT_DUT_GAIN, pin_index, *isite, value );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	Noise measurements
	//
	if( PropertyExists( RF_GDT_PR_NOISE_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	noiseFreq = UTL_RF::GetMeasureFrequency( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_FREQUENCY, pin_index, *isite, noiseFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_NOISE_SOURCE_PINS ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_SOURCE_PINS exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			PinML	sourcePin	= GetNoiseSourcePins();
			StringS	srcPinName	= ( (UTL_VOID == sourcePin) && ! sourcePin.Valid() ) ? "------" : sourcePin.GetName(); 
			SetPropertyValueStringS( RF_GDT_PR_NOISE_SOURCE_PINS, pin_index, *isite, srcPinName );
		}
	}
	if( PropertyExists( RF_GDT_PR_NOISE_DUT_GAIN ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_DUT_GAIN exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	dutGain = UTL_RF::GetMeasureNoiseDUTGain( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_DUT_GAIN, pin_index, *isite, dutGain[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_NOISE_SOURCE_FREQUENCY ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_SOURCE_FREQUENCY exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM	srcFreq = UTL_RF::GetMeasureNoiseSourceFrequency( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, pin_index, *isite, srcFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_NOISE_NUM_AVERAGES ) )
	{
		//	printf( "\t RF_GDT_PR_NOISE_NUM_AVERAGES exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  averages = UTL_RF::GetMeasureAverages( pins[ pin_index ] );
			SetPropertyValueUnsignedS( RF_GDT_PR_NOISE_NUM_AVERAGES, pin_index, *isite, averages[ *isite ] );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// HMM Measure Information
	////////////////////////////////////////////////////////////////////////////////////////////////////

	if ( PropertyExists(RF32_GDT_PR_HMM_IF_FILTER) && PropertyExists(RF32_GDT_PR_HMM_IF_FILTER_TYPE))
	{
		//	printf( "\t Properties RF32_GDT_PR_HMM_IF_FILTER and  RF32_GDT_PR_HMM_IF_FILTER_TYPE exist\n" );
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++)
		{	
			RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
			FloatS ifFilter;
			UnsignedS filterType;
			std::string filterTypeString;
			GetHmmIFFilter(port, ifFilter, filterType);
			SetPropertyValueFloatS( RF32_GDT_PR_HMM_IF_FILTER, pin_index, *isite, ifFilter);
			
			switch (filterType)
			{
				case 1:
					filterTypeString = "RF_FILTER_LOW_PASS";
					break;
				case 2:
					 filterTypeString = "RF_FILTER_BYPASS";
					 break;
				case 0:
				default:
					 filterTypeString = "RF_FILTER_GND";
					 break;
			}
			SetPropertyValueStringS( RF32_GDT_PR_HMM_IF_FILTER_TYPE, pin_index, *isite, filterTypeString.c_str());
		}

	}

	if ( PropertyExists(RF32_GDT_PR_HMM_IF_DSA) )
	{
		//	printf( "\t Property RF32_GDT_PR_HMM_IF_DSA exists\n" );
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{	
			RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
			SetPropertyValueFloatS( RF32_GDT_PR_HMM_IF_DSA, pin_index, *isite, GetHmmIFDSA(port));
		}

	}

	if ( PropertyExists(RF32_GDT_PR_HMM_IN_USE) )
	{
		// printf( "\t Property RF32_GDT_PR_HMM_IN_USE exists\n" );
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{	
			RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
			bool hmmInUse = GetHmmInUse(port);
			SetPropertyValueBoolS( RF32_GDT_PR_HMM_IN_USE, pin_index, *isite, hmmInUse);
		}

	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	Digitizer information
	//
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//	
	//	DIG channel info
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_CHANNEL ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_CHANNEL exists\n" );
		SetPropertyValueStringM1D( RF_GDT_PR_DIGITIZER_CHANNEL, pins, StringM1D( npins, NO_PIN_SELECTED ) );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
                PinML digPins = RFSetupManager->GetDIGPins();
                if (digPins.GetNumPins() > 0)
                {
                    const utl_IPinML iDigPins = UTL_GetInternalPinML(digPins);
                    utl_IPinMLIter iterDigPin = iDigPins.Begin();
                    const char *rName = iterDigPin->GetResourceName();
                    SetPropertyValueStringS(RF_GDT_PR_DIGITIZER_CHANNEL, pin_index, *isite, rName);
                }
			}
		}
	}

	//	quiet mode state
	//
	if( PropertyExists( RF_GDT_PR_ENABLE_QUIET_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_ENABLE_QUIET_MODE exists\n" );
		BoolM1D	quietMode = BoolM1D( npins, (BoolM)(UTL_RF::GetQuietMode()) );
		SetPropertyValueBoolM1D( RF_GDT_PR_ENABLE_QUIET_MODE, pins, quietMode );
	}

	//	digitizer overrange state
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_OVERRANGE ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_OVERRANGE exists\n" );
		BoolM1D	overrange( npins );
		UTL_RF::ReadDigitizerOverrangeFlag( pins, overrange, (BoolM1D)false );
		SetPropertyValueBoolM1D( RF_GDT_PR_DIGITIZER_OVERRANGE, pins, overrange );
	}

	//	digitizer status
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_STATUS ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_STATUS exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D channelStatus(npins, "   N/A");
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML		digPins = RFSetupManager->GetDIGPins();
				if ( digPins.GetNumPins() > 0 )
				{
					const utl_IPinML	iDigPins	= UTL_GetInternalPinML( digPins );
					DSPPropertyManager->ReadProperty( UTL_DSP_PR_STATUS, iDigPins, channelStatus );
				}
			}
			SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_STATUS, pin_index, *isite, channelStatus[ *isite ][ 0 ] );
		}
	}

	// Trigger state properties
	if (PropertyExists( RF_GDT_PR_DIGITIZER_START_TRIGGER )) 
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_START_TRIGGER exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			ConnectStateM1D	trigConnState( npins, CONNECT_OFF );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML		digPins = RFSetupManager->GetDIGPins();
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, digPins, trigConnState );
				}
			}
			SetPropertyValueIntS( RF_GDT_PR_DIGITIZER_START_TRIGGER, pin_index, *isite, trigConnState[ *isite ][ 0 ] );
		}
	}

	// Trigger syncref properties
	if (PropertyExists(RF_GDT_PR_DIGITIZER_START_SYNC_REF))
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_START_SYNC_REF exists\n" );
		for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
		{
			StringM1D		currString = GetPropertyValueStringM1D( RF_GDT_PR_DIGITIZER_START_SYNC_REF, pins[ pin_index ] );
			if ( currString.Length() < 1 )
			{
				currString = NOTHING_SELECTED;
			}
			StringM1D	syncRef( npins, currString[ 0 ] );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML		digPins = RFSetupManager->GetDIGPins();
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, digPins, syncRef );
				}
			}
			SetPropertyValueStringM( RF_GDT_PR_DIGITIZER_START_SYNC_REF, pins[ pin_index ], syncRef[ 0 ] > 0 ? syncRef[ 0 ] : currString[ 0 ] );
		}
	}
	///////////////////////////////////
	//
	//		Waveform memory
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_SAMPLES ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_SAMPLES exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  samples = UTL_RF::GetMeasureSamples( pins[ pin_index ] );
			SetPropertyValueUnsignedS( RF_GDT_PR_DIGITIZER_SAMPLES, pin_index, *isite, samples[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_SAMPLE_RATE ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_SAMPLE_RATE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  sampleRate = UTL_RF::GetMeasureSampleRate( pins[ pin_index ] );
			//	sampleRate.Print();
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_SAMPLE_RATE, pin_index, *isite, sampleRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_UTP_AVERAGES ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_UTP_AVERAGES exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  averages = UTL_RF::GetMeasureAverages( pins[ pin_index ] );
			SetPropertyValueUnsignedS( RF_GDT_PR_DIGITIZER_UTP_AVERAGES, pin_index, *isite, averages[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_AVERAGE_MODE ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_AVERAGE_MODE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			RFAverageModeM	averageMode = UTL_RF::GetMeasureAverageMode( pins[ pin_index ] );
			//	averageMode.Print();
			SetPropertyValueIntS( RF_GDT_PR_DIGITIZER_AVERAGE_MODE, pin_index, *isite, averageMode[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_PRECISION ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_PRECISION exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			RFPrecisionM  precision = UTL_RF::GetDigitizerPrecision( pins[ pin_index ] );
			SetPropertyValueIntS( RF_GDT_PR_DIGITIZER_PRECISION, pin_index, *isite, precision[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  loops = UTL_RF::GetDigitizerLoops( pins[ pin_index ] );
			SetPropertyValueUnsignedS( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS, pin_index, *isite, loops[ *isite ] );
		}
	}

	///////////////////////////////////
	//
	//		ADC converter rate
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_ADC_RATE ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_ADC_RATE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  adcRate = 0.0;
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					adcRate = UTL_RF::GetDigitizerConverterRate( pins[ pin_index ] );
				}
			}
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_ADC_RATE, pin_index, *isite, adcRate[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_LOW_SAMPLING ) )
	{
		BoolM1D	lowSampling( 1, false );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_LOW_SAMPLING_MODE, (PinML)digPins, lowSampling );
				}
			}
			SetPropertyValueBoolS( RF_GDT_PR_DIGITIZER_LOW_SAMPLING, pin_index, *isite, lowSampling[ *isite ][ 0 ] );
		}
	}

	///////////////////////////////////
	//
	//		Digital filter for DDC
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_DIGITAL_FILTER ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_DIGITAL_FILTER exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  	converterRate( 0.0 );
			UnsignedM	ratio			= 1;
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					converterRate = UTL_RF::GetDigitizerConverterRate	( pins[ pin_index ] );
					ratio 		  = UTL_RF::GetDigitizerDecimationRatio	( pins[ pin_index ] );
				}
			}

			FloatM	digitalFilter( 0.0e8 );
			if ( (ratio[ *isite ] > 0) && (converterRate > 1.0e5) )
			{
				digitalFilter = converterRate[ *isite ] * 0.44 / ratio[ *isite ];
			}
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_DIGITAL_FILTER, pin_index, *isite, digitalFilter[ *isite ] );
		}
	}

	///////////////////////////////////
	//
	//		DDC converter
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_SYNC_DDC ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_SYNC_DDC exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			BoolM1D		syncDDC( 1, false );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, (PinML)digPins, syncDDC );
				}
			}
			SetPropertyValueBoolS( RF_GDT_PR_DIGITIZER_SYNC_DDC, pin_index, *isite, syncDDC[ *isite ][ 0 ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER exists\n" );
		BoolM1D		useDownConv( npins, false );
		RFPropertyManager->GetProperty( UTL_RF_PR_DOWN_CONVERSION, pins, useDownConv );

		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			SetPropertyValueBoolS( RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER, pin_index, *isite, useDownConv[ *isite ][ pin_index ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_DECIMATION_RATIO exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			UnsignedM  ratio = 1;
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					ratio = UTL_RF::GetDigitizerDecimationRatio( pins[ pin_index ] );
				}
			}
			SetPropertyValueUnsignedS( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO, pin_index, *isite, ratio[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_UTP_SYNC ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_UTP_SYNC exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			BoolM1D		utpSync( 1, false );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					DSPPropertyManager->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, (PinML)digPins, utpSync );
				}
			}
			SetPropertyValueBoolS( RF_GDT_PR_DIGITIZER_UTP_SYNC, pin_index, *isite, utpSync[ *isite ][ 0 ] );
		}
	}

	///////////////////////////////////
	//
	//		digital filter
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_FILTER_FREQ ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_FILTER_TYPE exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  filterFreq = 0.0;
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
				if ( digPins.GetNumPins() > 0 )
				{
					filterFreq = UTL_RF::GetDigitizerFilterFrequency( pins[ pin_index ] );
				}
			}
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_FILTER_FREQ, pin_index, *isite, filterFreq[ *isite ] );

			DSPFilterTypeM1D	filterType( 1, DSP_FILTER_BYPASS );
			if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
			{
				PinML	currPin = RFSetupManager->GetCurrentPin(RF_SETUP_MEASURE);
				if ( currPin != UTL_VOID )
				{
					PinML	digPin	= RFSetupManager->GetDIGPins();
					if ( digPin.GetNumPins() > 0 )
					{
						DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER, (PinML)digPin, filterType );
					}
				}
			}
			switch( filterType[ *isite ][ 0 ] )
			{
				case	DSP_FILTER_LOW_PASS :
					SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_FILTER_TYPE, pin_index, *isite, " LowPass" );
					break;
				case	DSP_FILTER_BANDPASS :
					SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_FILTER_TYPE, pin_index, *isite, " BandPass" );
					break;
				case	DSP_FILTER_NOISE :
					SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_FILTER_TYPE, pin_index, *isite, " Noise" );
					break;
				case	DSP_FILTER_BAND_REJECT :
					SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_FILTER_TYPE, pin_index, *isite, " BandReject" );
					break;
				case	DSP_FILTER_BYPASS :
				default 				  :
					SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_FILTER_TYPE, pin_index, *isite, " ByPass" );
					break;
			}
		}
	}

	///////////////////////////////////
	//
	//		DDS IF / LO / Carrier frequency
	//
	if(  PropertyExists( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO ) 
	  && PropertyExists( RF_GDT_PR_DIGITIZER_IF_FREQ ) 
	  && PropertyExists( RF_GDT_PR_DIGITIZER_LO_FREQ ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO and RF_GDT_PR_DIGITIZER_IF_OR_LO_FREQ exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{
			FloatM  loFreq 	= UTL_RF::GetDigitizerLOFrequency( pins[ pin_index ] );
			FloatM  ifFreq 	= UTL_RF::GetDigitizerIFFrequency( pins[ pin_index ] );
			SetPropertyValueIntS  ( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO, pin_index, *isite, (FreqTypeUsedLast == RF_IF_FREQUENCY) ? RF_IF_FREQUENCY : RF_LO_FREQUENCY );
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_IF_FREQ, pin_index, *isite, ifFreq[ *isite ] );
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_LO_FREQ, pin_index, *isite, loFreq[ *isite ] );
		}
	}
	if( PropertyExists( RF_GDT_PR_DIGITIZER_CARRIER_FREQ ) )
	{
		//	printf( "\t RF_GDT_PR_DIGITIZER_CARRIER_FREQ exists\n" );
		for (int pin_index = 0; pin_index < npins; pin_index++)
		{				
			FloatM  carrierRate = UTL_RF::GetDigitizerCarrier( pins[ pin_index ] );
			SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_CARRIER_FREQ, pin_index, *isite, carrierRate[ *isite ] );
		}
	}

	updatingGDT = false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF_GDT_Instrument::CheckProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	This method is called for one channel at a time.
//	The purpose is to find properties which are related with the ones which 
//	are not applied yet and modify them in the GDT. This method does not
//	interact with the hardware.
//
void UTL_RF_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties 
	// accordingly.
	// If a property does not exist for the given pin 
	// PropertyHasNewValue should return false.

#if 0
	printf( "\n *****     Calling RF GDT CheckProperties() : Pin = " );
	pin.Print();
#endif

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF_GDT_Instrument::ApplyProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	This method is called for one channel at a time.
//	The purpose is apply the new values to the hardware.  This will also be 
//	used for syntax generation, hence the use of the macros.
//

// The syntax generation macros were moved to UnisonGDTSupport.h 

void UTL_RF_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding 
	// properties exist and if any of them have new values, call the 
	// statement.
	//
	// Do the same for enums, getting the value as integer.
	//
#if 0
	printf( "\n *****     Calling RF GDT ApplyProperties() : Pin  = " );
	pin.Print();
#endif

  	// get list of available setups and current setup
	//
	StringS1D		setups		= UTL_RF::GetSetups();
	int				numSetups 	= setups.GetSize();
	RFSetupModeS	setupMode[2] = {UTL_VOID,UTL_VOID};
        std::string  	setup[ 2 ];

	if ( numSetups > 0 )
	{
		for (short type = 1 ; type <= 2 ; type++)
		{
			setup[ type - 1 ] = RFSetupManager->GetSetupName( type );
			if ( ! setup[ type - 1 ].empty() )
			{
				if ( RFSetupManager->SelectPin( pin, type, false ) )
				{
					setupMode[ type - 1 ] = RFSetupManager->GetSetupMode( type );
				}
			}
		}
	}

	const SiteIter isite = ActiveSites.Begin();			//	only one site at a time passes into ApplyProperties

	// check pin
	//
	BoolS		pinUsingSource		( false );
	BoolS		pinUsingToneA		( false );		//	RF_SOURCE_CW
	BoolS		pinUsing2Tone		( false );		//	RF_SOURCE_2TONE
	BoolS		pinUsingMod			( false );		//	RF_SOURCE_MOD
	BoolS		pinUsing2Mod		( false );		//	RF_SOURCE_2TONE_MOD
	BoolS		pinUsingCWMod		( false );		//	RF_SOURCE_2TONE_CW_MOD
	BoolS		pinDoingNoise		( false );		//	RF_SOURCE_NOISE
    BoolS		pinDoingMeasure		( false );		//	RF_MEASURE
    BoolS		pinDoingMeasVector	( false );		//	RF_MEASURE_VECTOR

	BoolS		pinUsingModSrc1		( false );		//	First source is modulated
	BoolS		pinUsingModSrc2		( false );		//	Second source is modulated

	for (int type = 1 ; type <= 2 ; type++)
	{
		if ( ! setup[ type - 1 ].empty() )
		{
			bool			foundSource = false;
			RFSetupModeS	setup		= setupMode[ type - 1 ];
			if (setup == UTL_VOID)
			{
				continue;
			}

			if ( setup & RF_SETUP_SOURCE )
			{
				if ( ((setup & RF_SOURCE_CW) 		== RF_SOURCE_CW) 
					|| ((setup & RF_SOURCE_MOD)		== RF_SOURCE_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingToneA 	= true; 
					foundSource		= true;
				}
				if ( ((setup & RF_SOURCE_2TONE) 		== RF_SOURCE_2TONE) 
					|| ((setup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
					|| ((setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingToneA 	= true; 
					pinUsing2Tone 	= true; 
					foundSource		= true;
				}
				if ( ((setup & RF_SOURCE_MOD)			== RF_SOURCE_MOD) 
					|| ((setup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
					|| ((setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
				{
					pinUsingSource	= true; 
					pinUsingMod    	= true; 
					pinUsingModSrc1	= true; 	//	mod 1st only
					foundSource		= true;
				}
				if ( (setup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD )
				{
					pinUsingSource  = true; 
					pinUsing2Tone   = true; 
					pinUsingCWMod   = true; 
					pinUsingModSrc2 = true; 	//	mod 2nd only
					foundSource		= true;
				}
				if ( (setup & RF_SOURCE_2TONE_MOD)	== RF_SOURCE_2TONE_MOD )
				{
					pinUsingSource  = true; 
					pinUsing2Tone   = true; 
					pinUsing2Mod    = true; 
					pinUsingModSrc1 = true; 	//	mod both
					pinUsingModSrc2 = true; 
					foundSource		= true;
				}
				if ( ! foundSource && ((setup & RF_SOURCE_NOISE) == RF_SOURCE_NOISE) )
				{
					pinDoingNoise	= true; 
				}
			}
			if ( (setup & RF_MEASURE_VECTOR) == RF_MEASURE_VECTOR )
			{
				pinDoingMeasVector	= true; 
			}
			if ( setup & RF_SETUP_MEASURE )
			{
				pinDoingMeasure		= true; 
			}
		}
	}

#if 0
	IO.Print( IO.Stdout, "\n\t SetupMode     %s\n", 	  		setupStr           );
	IO.Print( IO.Stdout, "\t pinUsingSource       : %6d\n", 	pinUsingSource     );
	IO.Print( IO.Stdout, "\t pinUsingToneA        : %6d\n", 	pinUsingToneA      );
	IO.Print( IO.Stdout, "\t pinUsing2Tone        : %6d\n", 	pinUsing2Tone      );
	IO.Print( IO.Stdout, "\t pinDoingNoise        : %6d\n\n",  	pinDoingNoise      );

	IO.Print( IO.Stdout, "\t pinUsingMod          : %6d\n", 	pinUsingMod        );
	IO.Print( IO.Stdout, "\t pinUsing2Mod         : %6d\n", 	pinUsing2Mod       );
	IO.Print( IO.Stdout, "\t pinUsingCWMod        : %6d\n", 	pinUsingCWMod      );
	IO.Print( IO.Stdout, "\t pinUsingModSrc1      : %6d\n", 	pinUsingModSrc1    );
	IO.Print( IO.Stdout, "\t pinUsingModSrc2      : %6d\n\n",   pinUsingModSrc2    );

	IO.Print( IO.Stdout, "\t pinDoingMeasure      : %6d\n",	  	pinDoingMeasure    );
	IO.Print( IO.Stdout, "\t pinDoingMeasVector   : %6d\n\n",  	pinDoingMeasVector );
#endif

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set quiet mode
	//
	if( PropertyExists( RF_GDT_PR_ENABLE_QUIET_MODE ) && PropertyHasNewValue( RF_GDT_PR_SOURCEB_FREQUENCY, pin) )
	{
		//	printf( "\t RF_GDT_PR_ENABLE_QUIET_MODE exists\n" );
		UTL_GDT_SYNTAX1( UTL_RF::SetQuietMode, GetPropertyValueBoolS( RF_GDT_PR_ENABLE_QUIET_MODE, pin ) );
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set source level and frequency
	//
	if ( pinUsingSource && PropertyExists ( RF_GDT_PR_SOURCEA_FREQUENCY ) && PropertyExists ( RF_GDT_PR_SOURCEA_PORT_LEVEL ) )
	{
		if ( pinUsing2Tone && PropertyExists ( RF_GDT_PR_SOURCEB_FREQUENCY ) && PropertyExists ( RF_GDT_PR_SOURCEB_PORT_LEVEL ) )
		{
			if ( 	PropertyHasNewValue( RF_GDT_PR_SOURCEA_FREQUENCY,  pin) || PropertyHasNewValue( RF_GDT_PR_SOURCEA_PORT_LEVEL, pin)
		 		||	PropertyHasNewValue( RF_GDT_PR_SOURCEB_FREQUENCY,  pin) || PropertyHasNewValue( RF_GDT_PR_SOURCEB_PORT_LEVEL, pin) )
			{
				FloatM	levelA =	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEA_PORT_LEVEL, pin );
				FloatM	freqA  =	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEA_FREQUENCY,  pin );
				FloatM	levelB =	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEB_PORT_LEVEL, pin );
				FloatM	freqB  =	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEB_FREQUENCY,  pin );

				UTL_GDT_SYNTAX5( UTL_RF::SetSource, pin, levelA, freqA, levelB, freqB );
			}
		}
		else if ( PropertyHasNewValue( RF_GDT_PR_SOURCEA_FREQUENCY, pin) || PropertyHasNewValue( RF_GDT_PR_SOURCEA_PORT_LEVEL, pin) )
		{
			FloatM	myFreq	=	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEA_FREQUENCY,  pin );
			FloatM	myLevel	=	GetPropertyValueFloatS ( RF_GDT_PR_SOURCEA_PORT_LEVEL, pin );

			UTL_GDT_SYNTAX3( UTL_RF::SetSource, pin, myLevel, myFreq );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set noise source
	//
	if ( pinDoingNoise && PropertyExists ( RF_GDT_PR_NOISE_SOURCE_SW ) )
	{
		if ( PropertyHasNewValue( RF_GDT_PR_NOISE_SOURCE_SW, pin) )
		{
			if ( GetPropertyValueBoolS( RF_GDT_PR_NOISE_SOURCE_SW,  pin ) )
			{
				UTL_GDT_SYNTAX2( UTL_RF::SetSourceNoise, pin, RF_NOISE_ON );
			}
			else
			{
				UTL_GDT_SYNTAX2( UTL_RF::SetSourceNoise, pin, RF_NOISE_OFF );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set modulation state
	//
	if( pinUsingSource && PropertyExists( RF_GDT_PR_ENABLE_MODULATION_A ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_ENABLE_MODULATION_A,  pin ) )
		{
			BoolS	modState = GetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_A, pin );
			if ( modState )
			{
				UTL_GDT_SYNTAX1( UTL_RF::EnableModulation, pin );
			}
			else
			{
				UTL_GDT_SYNTAX1( UTL_RF::DisableModulation, pin );
			}
		}
	}
	if( pinUsingSource && PropertyExists( RF_GDT_PR_ENABLE_MODULATION_B ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_ENABLE_MODULATION_B,  pin ) )
		{
			BoolS	modState = GetPropertyValueBoolS( RF_GDT_PR_ENABLE_MODULATION_B, pin );
			if ( modState )
			{
				UTL_GDT_SYNTAX1( UTL_RF::EnableModulation, pin );
			}
			else
			{
				UTL_GDT_SYNTAX1( UTL_RF::DisableModulation, pin );
			}
		}
	}

	//	AWG connection	= Tone 1
	//
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_CONNECT_MODE ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE1_AWG_CONNECT_MODE,  pin ) )
		{
			RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_CONNECT_MODE, pin ));
			if ( modMode < 3 )
			{
				UTL_GDT_SYNTAX3( UTL_RF::ConnectAWG, pin, modMode, RF_TONE_1 );
			}
			else
			{
				UTL_GDT_SYNTAX3( UTL_RF::DisconnectAWG, pin, RF_MODULATION_I_Q, RF_TONE_1 );
			}
		}
	}

	//	AWG connection	= Tone 2
	//
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_CONNECT_MODE ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE2_AWG_CONNECT_MODE,  pin ) )
		{
			RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_CONNECT_MODE, pin ));
			if ( modMode < 3 )
			{
				UTL_GDT_SYNTAX3( UTL_RF::ConnectAWG, pin, RF_MODULATION_I_Q, RF_TONE_2 );
			}
			else
			{
				UTL_GDT_SYNTAX3( UTL_RF::DisconnectAWG, pin, modMode, RF_TONE_2 );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	triggering
	//
	if( PropertyExists( RF_GDT_PR_TONE1_START_TRIGGER_I ) && PropertyExists( RF_GDT_PR_TONE1_START_SYNC_REF_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE1_START_TRIGGER_I,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE1_START_SYNC_REF_I,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE1_START_TRIGGER_I, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_START, GetPropertyValueStringS( RF_GDT_PR_TONE1_START_SYNC_REF_I, pin ), RF_MODULATION_I, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_START, RF_MODULATION_I, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_START_TRIGGER_Q ) && PropertyExists( RF_GDT_PR_TONE1_START_SYNC_REF_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE1_START_TRIGGER_Q,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE1_START_SYNC_REF_Q,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE1_START_TRIGGER_Q, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_START, GetPropertyValueStringS( RF_GDT_PR_TONE1_START_SYNC_REF_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_START, RF_MODULATION_Q, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_NEXT_TRIGGER_I ) && PropertyExists( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE1_NEXT_TRIGGER_I,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE1_NEXT_TRIGGER_I, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS( RF_GDT_PR_TONE1_NEXT_SYNC_REF_I, pin ), RF_MODULATION_I, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_NEXT, RF_MODULATION_I, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q ) && PropertyExists( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE1_NEXT_TRIGGER_Q, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS( RF_GDT_PR_TONE1_NEXT_SYNC_REF_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_NEXT, RF_MODULATION_Q, RF_TONE_1 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_START_TRIGGER_I ) && PropertyExists( RF_GDT_PR_TONE2_START_SYNC_REF_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE2_START_TRIGGER_I,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE2_START_SYNC_REF_I,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE2_START_TRIGGER_I, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_START, GetPropertyValueStringS( RF_GDT_PR_TONE2_START_SYNC_REF_I, pin ), RF_MODULATION_I, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_START, RF_MODULATION_I, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_START_TRIGGER_Q ) && PropertyExists( RF_GDT_PR_TONE2_START_SYNC_REF_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE2_START_TRIGGER_Q,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE2_START_SYNC_REF_Q,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE2_START_TRIGGER_Q, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_START, GetPropertyValueStringS( RF_GDT_PR_TONE2_START_SYNC_REF_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_START, RF_MODULATION_Q, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_NEXT_TRIGGER_I ) && PropertyExists( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE2_NEXT_TRIGGER_I,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE2_NEXT_TRIGGER_I, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS( RF_GDT_PR_TONE2_NEXT_SYNC_REF_I, pin ), RF_MODULATION_I, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_NEXT, RF_MODULATION_I, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q ) && PropertyExists( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q,  pin ) || PropertyHasNewValue ( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_TONE2_NEXT_TRIGGER_Q, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX5( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_NEXT, GetPropertyValueStringS( RF_GDT_PR_TONE2_NEXT_SYNC_REF_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX4( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_NEXT, RF_MODULATION_Q, RF_TONE_2 );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set awg common mode offset
	//
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_CMOFFSET_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_CMOFFSET_I,  pin ) )
		{
			UTL_GDT_SYNTAX4( UTL_RF::SetAWGCommonModeOffset, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_CMOFFSET_I, pin ), RF_MODULATION_I, RF_TONE_1 );
		}
	}
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q,  pin ) )
		{
			UTL_GDT_SYNTAX4( UTL_RF::SetAWGCommonModeOffset, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_CMOFFSET_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_CMOFFSET_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_CMOFFSET_I,  pin ) )
		{
			UTL_GDT_SYNTAX4( UTL_RF::SetAWGCommonModeOffset, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_CMOFFSET_I, pin ), RF_MODULATION_I, RF_TONE_2 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q,  pin ) )
		{
			UTL_GDT_SYNTAX4( UTL_RF::SetAWGCommonModeOffset, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_CMOFFSET_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set awg analog gain
	//
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_GAIN_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_GAIN_I,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_GAIN_I, pin ), DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1 );
		}
	}
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_GAIN_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_GAIN_Q,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_GAIN_Q, pin ), DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_GAIN_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_GAIN_I,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_GAIN_I, pin ), DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_2 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_GAIN_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_GAIN_Q,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_GAIN_Q, pin ), DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_2 );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set awg pattern gain
	//
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_I, pin ), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1 );
		}
	}
	if( pinUsingMod && PropertyExists( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE1_PATTERN_GAIN_Q, pin ), DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_1 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_I, pin ), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_2 );
		}
	}
	if( pinUsing2Mod && PropertyExists( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q,  pin ) )
		{
			UTL_GDT_SYNTAX5( UTL_RF::SetAWGGain, pin, GetPropertyValueFloatS( RF_GDT_PR_AWG_TONE2_PATTERN_GAIN_Q, pin ), DSP_DIGITAL_GAIN, RF_MODULATION_Q, RF_TONE_2 );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set awg sampling mode
	//
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I ) )
	{
		//	set sampling mode for Tone 1-I
		//
		if ( PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I, pin) )
		{
			//	UTL_GDT_SYNTAX4( UTL_RF::SetAWGSamplingMode, pin, (RF_SAMPLING_MODE)GetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I, pin ), RF_MODULATION_I, RF_TONE_1 );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q ) )
	{
		//	set sampling mode for Tone 1-Q
		//
		if ( PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q, pin) )
		{
			//	UTL_GDT_SYNTAX4( UTL_RF::SetAWGSamplingMode, pin, (RF_SAMPLING_MODE)GetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q, pin ), RF_MODULATION_I, RF_TONE_1 );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I ) )
	{
		//	set sampling mode for Tone 2-I
		//
		if ( PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I, pin) )
		{
			//	UTL_GDT_SYNTAX4( UTL_RF::SetAWGSamplingMode, pin, (RF_SAMPLING_MODE)GetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I, pin ), RF_MODULATION_I, RF_TONE_2 );
		}
	}
	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q ) )
	{
		//	set sampling mode for Tone 2-Q
		//
		if ( PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q, pin) )
		{
			//	UTL_GDT_SYNTAX4( UTL_RF::SetAWGSamplingMode, pin, (RF_SAMPLING_MODE)GetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q, pin ), RF_MODULATION_I, RF_TONE_2 );
		}
	}

	//	get the waveforms
	//
	StringS		currSeqWave1   ( NULL );
	StringS		currSeqWave2   ( NULL );
	StringS		currWaveform1  ( NULL );
	StringS		currWaveform2  ( NULL );
	BoolS		Tone1IsSequence( false );
	BoolS		Tone2IsSequence( false );

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	waveform Tone 1 (A)
	//
	if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORMS ) )
	{
		//	set sequence or waveform for Tone 1 (A)
		//
		StringS1D	seqWfms;
		StringS1D	waveforms = UTL_RF::GetWaveforms( pin );
		StringS1D	sequences = UTL_RF::GetSequences( pin );

		int	index;
		StringSL   seqWfmsList;
		for ( index = 0 ; index < sequences.GetSize(); index++ )
		{
			seqWfmsList.PushBack( sequences[ index ] );
		}
		for ( index = 0 ; index < waveforms.GetSize(); index++ )
		{
			seqWfmsList.PushBack( waveforms[ index ] );
		}
		seqWfmsList.AscendingSort( true );

		for ( StringSLIter iList = seqWfmsList.Begin(); ! iList.End(); ++iList )
		{
			seqWfms.Resize( seqWfms.GetSize() + 1 );
			seqWfms[ seqWfms.GetSize() - 1 ] = *iList;
		}

		currSeqWave1 = GetPropertyValueStringS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pin );
		IntS idx = GetPropertyValueIntS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pin );
		if ( seqWfms.GetSize() < 1 )
		{
			idx = -1;
		}
		if ( PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pin) )
		{
			if ( idx >= 0 )
			{
				SetPropertyValueStringM( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pin, seqWfms[ idx ] );
				currSeqWave1 = seqWfms[ idx ];
				UTL_GDT_SYNTAX4( UTL_RF::SelectWaveform, GetPropertyValueStringS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pin ), pin, RF_MODULATION_I_Q, RF_TONE_1  );
#if 0
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
#endif
			}
		}

		StringS			  modName;
		UTL_SEQUENCE 	  *sequencePtr	= NULL;
		UTL_DSP_SEQUENCE  *pSeq			= NULL;
		UTL_WAVEFORM 	  *waveform		= NULL;
		UTL_DSP_WAVEFORM  *pWave		= NULL;
		
		if ( idx > -1 )
		{
			modName	= currSeqWave1 + "__I";
			sequencePtr = WaveformManager->FindSequence( modName );
			if ( sequencePtr )
			{
				pSeq = dynamic_cast<UTL_DSP_SEQUENCE *>(sequencePtr);
			}
			waveform = WaveformManager->FindWaveform( modName );
			if ( waveform )
			{
				pWave = dynamic_cast<UTL_DSP_WAVEFORM *>(waveform);
			}
		}
		if ( pSeq )
		{
			SetPropertyValueStringM  ( RF_GDT_PR_TONE1_SEQUENCE_NAME, 			pin, currSeqWave1 );
			Tone1IsSequence = true;

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			int	nWavelets =  pSeq->GetWaveletCount();
			if ( nWavelets > 0 )
			{
				StringS1D	waveletNames ( nWavelets );
				StringS1D	waveletNumber( nWavelets );
				StringS		locWaveletName;
				IntS		spot;
				for ( int wavelet = 0; wavelet< nWavelets; wavelet++ )
				{
					UTL_DSP_WAVELET	*pLocWavelet = (UTL_DSP_WAVELET *)pSeq->GetWavelet( wavelet );

					locWaveletName 	= pLocWavelet->GetWaveformName()[ *isite ];
					spot 			= locWaveletName.RFind( "__" );
					if ( (spot > 0) && (spot > locWaveletName.Length()) )
					{
						spot = locWaveletName.Length();
					}
					waveletNames[ wavelet ] = locWaveletName.Substring( 0, spot );

					char	wNum[] 		= "1"; 
							wNum[ 0 ]  += wavelet; 
					waveletNumber[ wavelet ] = wNum;
				}
				LoadEnums( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, waveletNumber );

				IntS wIdx = GetPropertyValueIndexS( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, pin );
				if ( wIdx < 0 )
				{
					wIdx = 0;
				}
				SetPropertyValueIndexS( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER, 0, *isite, wIdx );

				DSPSequenceSetupStruct	settings;

				settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave1, wIdx, RF_MODULATION_I, RF_TONE_1 );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pin,	settings.WaveletName 			);
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pin,	settings.LoopToWavelet );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pin,	settings.ExtraSamples  );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pin,	settings.LoopCount 	);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pin,	settings.EnableMarkers );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pin,	settings.NotInPhase 	);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE,	0, *isite,	settings.JumpMode[ *isite ]  );

				settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave1, wIdx, RF_MODULATION_Q, RF_TONE_1 );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pin,	settings.WaveletName 			);
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pin,	settings.LoopToWavelet );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pin,	settings.ExtraSamples  );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pin,	settings.LoopCount 	);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pin,	settings.EnableMarkers );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pin,	settings.NotInPhase 	);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE,	0, *isite,	settings.JumpMode[ *isite ]  );

				locWaveletName = settings.WaveformName;
				spot = locWaveletName.RFind( "__" );
				if ( (spot > 0) && (spot > locWaveletName.Length()) )
				{
					spot = locWaveletName.Length();
				}
				currWaveform1 = locWaveletName.Substring( 0, spot );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME,			pin, currWaveform1 );
			}
			else
			{
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );
			}
		}
		else if ( pWave )
		{
			currWaveform1 = currSeqWave1;
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME, 			pin, currWaveform1 			 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_NAME, 			pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );
		}
		else
		{
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVEFORM_NAME, 			pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_NAME, 			pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_I_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_I_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE1_WAVELET_Q_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE1_WAVELET_Q_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE1_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );
		}

		if ( pWave || pSeq )
		{
#if 0
			IO.Print( IO.Stdout, "  Current waveform 1 is '%s'\n", currWaveform1 );
#endif
			//	set waveform sample rate
			//
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformSampleRate, currWaveform1, GetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_I, pin ), RF_MODULATION_I, RF_TONE_1 );
			}
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformSampleRate, currWaveform1, GetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
			}

			//	set waveform filter frequency
			//
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformFilterFrequency, currWaveform1, GetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I, pin ), RF_MODULATION_I, RF_TONE_1 );
			}
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformFilterFrequency, currWaveform1, GetPropertyValueFloatS( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
			}

			//	set waveform loop count
			//
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformLoopCount, currWaveform1, GetPropertyValueUnsignedS( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I, pin ), RF_MODULATION_I, RF_TONE_1 );
			}
			if( PropertyExists( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformLoopCount, currWaveform1, GetPropertyValueUnsignedS( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q, pin ), RF_MODULATION_Q, RF_TONE_1 );
			}
		}
	}

	if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORMS ) )
	{
		//	set sequence or waveform for Tone 2 (B)
		//
		StringS1D	seqWfms;
		StringS1D	waveforms = UTL_RF::GetWaveforms( pin );
		StringS1D	sequences = UTL_RF::GetSequences( pin );

#if 0
		std::cout << "\t ### Apply" << std::endl;
		std::cout << "\t ### Waveforms 2 : " << waveforms << std::endl;
		std::cout << "\t ### Sequences 2 : " << sequences << std::endl;
#endif

		int	index;
		StringSL   seqWfmsList;
		for ( index = 0 ; index < sequences.GetSize(); index++ )
		{
			seqWfmsList.PushBack( sequences[ index ] );
		}
		for ( index = 0 ; index < waveforms.GetSize(); index++ )
		{
			seqWfmsList.PushBack( waveforms[ index ] );
		}
		seqWfmsList.AscendingSort( true );

		for ( StringSLIter iList = seqWfmsList.Begin(); ! iList.End(); ++iList )
		{
			seqWfms.Resize( seqWfms.GetSize() + 1 );
			seqWfms[ seqWfms.GetSize() - 1 ] = *iList;
		}

		currSeqWave2 = GetPropertyValueStringS( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pin );
		IntS idx = GetPropertyValueIntS( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pin );
		if ( seqWfms.GetSize() < 1 )
		{
			idx = -1;
		}
		if ( PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pin) )
		{
			if ( idx >= 0 )
			{
				SetPropertyValueStringM( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pin, seqWfms[ idx ] );
				currSeqWave2 = seqWfms[ idx ];
				UTL_GDT_SYNTAX4( UTL_RF::SelectWaveform, GetPropertyValueStringS( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pin ), pin, RF_MODULATION_I_Q, RF_TONE_2  );
#if 0
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
#endif
			}
		}

		StringS			  modName;
		UTL_SEQUENCE 	  *sequencePtr	= NULL;
		UTL_DSP_SEQUENCE  *pSeq			= NULL;
		UTL_WAVEFORM 	  *waveform		= NULL;
		UTL_DSP_WAVEFORM  *pWave		= NULL;
		
		if ( idx > -1 )
		{
			modName	= currSeqWave2 + "__I2";
			sequencePtr = WaveformManager->FindSequence( modName );
			if ( sequencePtr )
			{
				pSeq = dynamic_cast<UTL_DSP_SEQUENCE *>(sequencePtr);
			}
			waveform = WaveformManager->FindWaveform( modName );
			if ( waveform )
			{
				pWave = dynamic_cast<UTL_DSP_WAVEFORM *>(waveform);
			}
		}
		if ( pSeq )
		{
			SetPropertyValueStringM  ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pin, currSeqWave2 );
			Tone2IsSequence = true;

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED 		 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 						 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pin, 0 						 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pin, false 					 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pin, false 					 );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			int	nWavelets =  pSeq->GetWaveletCount();
			if ( nWavelets > 0 )
			{

				StringS1D	waveletNames ( nWavelets );
				StringS1D	waveletNumber( nWavelets );
				StringS		locWaveletName;
				IntS		spot;
				for ( int wavelet = 0; wavelet< nWavelets; wavelet++ )
				{
					UTL_DSP_WAVELET	*pLocWavelet = (UTL_DSP_WAVELET *)pSeq->GetWavelet( wavelet );

					locWaveletName 	= pLocWavelet->GetWaveformName()[ *isite ];
					spot 			= locWaveletName.RFind( "__" );
					if ( (spot > 0) && (spot > locWaveletName.Length()) )
					{
						spot = locWaveletName.Length();
					}
					waveletNames[ wavelet ] = locWaveletName.Substring( 0, spot );

					char	wNum[] 		= "1"; 
							wNum[ 0 ]  += wavelet; 
					waveletNumber[ wavelet ] = wNum;
				}
				LoadEnums( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, waveletNumber );

				IntS wIdx = GetPropertyValueIndexS( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, pin );
				if ( wIdx < 0 )
				{
					wIdx = 0;
				}
				SetPropertyValueIndexS( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER, 0, *isite, wIdx );

				DSPSequenceSetupStruct	settings;

				settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave2, wIdx, RF_MODULATION_I, RF_TONE_1 );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pin,	settings.WaveletName 			);
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pin,	settings.LoopToWavelet );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pin,	settings.ExtraSamples  );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pin,	settings.LoopCount 	);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pin,	settings.EnableMarkers );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pin,	settings.NotInPhase 	);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE,	0, *isite,	settings.JumpMode[ *isite ]  );

				settings = UTL_RF::GetSequenceWaveletSettings( currSeqWave2, wIdx, RF_MODULATION_Q, RF_TONE_1 );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pin,	settings.WaveletName 			);
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pin,	settings.LoopToWavelet );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pin,	settings.ExtraSamples  );
				SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pin,	settings.LoopCount 	);
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pin,	settings.EnableMarkers );
				SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pin,	settings.NotInPhase 	);
				SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE,	0, *isite,	settings.JumpMode[ *isite ]  );

				locWaveletName = settings.WaveformName;
				spot = locWaveletName.RFind( "__" );
				if ( (spot > 0) && (spot > locWaveletName.Length()) )
				{
					spot = locWaveletName.Length();
				}
				currWaveform2 = locWaveletName.Substring( 0, spot );
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME,			pin, currWaveform2 );
			}
			else
			{
				SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );
			}
		}
		else if ( pWave )
		{
			currWaveform2 = currSeqWave2;
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME, 			pin, currWaveform2 );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pin, 0 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pin, 0 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pin, false );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pin, false );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pin, 0 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pin, false );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pin, false );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );
		}
		else
		{
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVEFORM_NAME, 			pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_NAME, 			pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_SEQUENCE_WAVELET_NUMBER,	pin, "  --" );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_WAVELET_NAME,	pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_WAVEFORM,	pin, NOTHING_SELECTED );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_EXTRA_SAMPLES,	pin, 0 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_I_LOOP_COUNT, 	pin, 0 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_ENABLE_MARKERS,pin, false );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_I_NOT_IN_PHASE, 	pin, false );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_I_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );

			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_WAVELET_NAME,	pin, NOTHING_SELECTED );
			SetPropertyValueStringM	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_WAVEFORM,	pin, NOTHING_SELECTED );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_EXTRA_SAMPLES,	pin, 0 );
			SetPropertyValueUnsignedM( RF_GDT_PR_TONE2_WAVELET_Q_LOOP_COUNT, 	pin, 0 );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_ENABLE_MARKERS,pin, false );
			SetPropertyValueBoolM	 ( RF_GDT_PR_TONE2_WAVELET_Q_NOT_IN_PHASE, 	pin, false );
			SetPropertyValueIntS	 ( RF_GDT_PR_TONE2_WAVELET_Q_JUMP_MODE, 0, *isite, DSP_JUMP_SEAMLESS );
		}

		if ( pWave || pSeq )
		{
#if 0
			IO.Print( IO.Stdout, "  Current waveform 2 is '%s'\n", currWaveform2 );
#endif

			//	set waveform sample rate
			//
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformSampleRate, currWaveform2, GetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_I, pin ), RF_MODULATION_I, RF_TONE_2 );
			}
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformSampleRate, currWaveform2, GetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
			}

			//	set waveform filter frequency
			//
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformFilterFrequency, currWaveform2, GetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I, pin ), RF_MODULATION_I, RF_TONE_2 );
			}
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformFilterFrequency, currWaveform2, GetPropertyValueFloatS( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
			}

			//	set waveform loop count
			//
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformLoopCount, currWaveform2, GetPropertyValueUnsignedS( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I, pin ), RF_MODULATION_I, RF_TONE_2 );
			}
			if( PropertyExists( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q ) && PropertyHasNewValue( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q, pin) )
			{
				UTL_GDT_SYNTAX4( UTL_RF::SetWaveformLoopCount, currWaveform2, GetPropertyValueUnsignedS( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q, pin ), RF_MODULATION_Q, RF_TONE_2 );
			}
		}
	}


	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set source level offset
	//
	if( pinUsingSource && PropertyExists( RF_GDT_PR_SOURCE_LEVEL_OFFSET ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_SOURCE_LEVEL_OFFSET, pin ) )
		{
			FloatS	levelOffset = GetPropertyValueFloatS( RF_GDT_PR_SOURCE_LEVEL_OFFSET, pin );
			UTL_GDT_SYNTAX2( UTL_RF::SetSourceLevelOffset, pin, levelOffset );
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set source path mode
	//
	if( pinUsingSource && PropertyExists( RF_GDT_PR_SOURCE_PATH_MODE ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_SOURCE_PATH_MODE, pin ) )
		{
			IntS	pathMode = GetPropertyValueIntS( RF_GDT_PR_SOURCE_PATH_MODE, pin );
			UTL_GDT_SYNTAX2( UTL_RF::SetPathMode, pin, (RFPathModeS)pathMode );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set digitizer
	//
	if ( PropertyExists( RF_GDT_PR_DIGITIZER_SAMPLES 		 )
	  && PropertyExists( RF_GDT_PR_DIGITIZER_FILTER_FREQ 	 )
	  && PropertyExists( RF_GDT_PR_DIGITIZER_PRECISION 		 )
	  && PropertyExists( RF_GDT_PR_DIGITIZER_UTP_AVERAGES 	 )
	  && PropertyExists( RF_GDT_PR_DIGITIZER_AVERAGE_MODE 	 )
	  && PropertyExists( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS ) 
	  && PropertyExists( RF_GDT_PR_DIGITIZER_SYNC_DDC 		 ) 
	  && PropertyExists( RF_GDT_PR_DIGITIZER_UTP_SYNC 		 ) ) 		 
	{
		bool	newDigValue		 	= false;
		//bool	newSampleRate  		= false;
		//bool	newConverterRate  	= false;
		//bool	newCarrier	 		= false;
		//bool	newFreqType 		= false;
		//bool	newIFFreq 	 		= false;
		//bool	newLOFreq 	 		= false;

		IntS	IForLO				= RF_LO_FREQUENCY;

		//	has any common value been changed?
		//
		if ( PropertyHasNewValue( RF_GDT_PR_DIGITIZER_SAMPLES,			pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_FILTER_FREQ,		pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_PRECISION,		pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_UTP_AVERAGES,		pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_AVERAGE_MODE,		pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS,	pin ) 
	  	  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_SYNC_DDC, 		pin )
		  || PropertyHasNewValue( RF_GDT_PR_DIGITIZER_UTP_SYNC, 		pin ) )
		{
			newDigValue = true;
		}

		//	determine if user called for SetDigitizer with sample rate or with converter rate/decimation ratio
		//	set it up so if both changed then sample rate has priority
		//
		if ( PropertyExists( RF_GDT_PR_DIGITIZER_SAMPLE_RATE 	 	)	&& PropertyHasNewValue( RF_GDT_PR_DIGITIZER_SAMPLE_RATE,		pin ) )
		{
			newDigValue 	  	= true;
			//newSampleRate		= true;
			ConverterRateUsed 	= false;
		}
		else if ( ( PropertyExists( RF_GDT_PR_DIGITIZER_ADC_RATE 	)	&& PropertyHasNewValue( RF_GDT_PR_DIGITIZER_ADC_RATE,			pin ) )
		  || ( PropertyExists( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO )	&& PropertyHasNewValue( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO,	pin ) ) )
		{
			newDigValue 		= true;
			//newConverterRate	= true;
			ConverterRateUsed	= true;
		}

		//	determine if user called for SetDigitizer with low sampling or with carrier/frequency 
		//	set it up so if both changed then low sampling has priority
		//
		if ( PropertyExists( RF_GDT_PR_DIGITIZER_LOW_SAMPLING 	) 	&& PropertyHasNewValue( RF_GDT_PR_DIGITIZER_LOW_SAMPLING,		pin ) )
		{
			newDigValue 	= true;
			LowSamplingUsed	= true;
		}
		else if ( PropertyExists( RF_GDT_PR_DIGITIZER_CARRIER_FREQ 	  )
			   || PropertyExists( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO )
			   || PropertyExists( RF_GDT_PR_DIGITIZER_IF_FREQ 		  )
			   || PropertyExists( RF_GDT_PR_DIGITIZER_LO_FREQ 		  ) )
		{
			if ( PropertyHasNewValue( RF_GDT_PR_DIGITIZER_CARRIER_FREQ,		pin ) )
			{
				newDigValue 	= true;
				//newCarrier		= true;
				LowSamplingUsed	= false;
			}
					
			if ( PropertyHasNewValue( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO,	pin ) )
			{
				newDigValue 	 = true;
				//newFreqType		 = true;
				LowSamplingUsed	 = false;
			}
			IForLO	= GetPropertyValueIntS( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO,	pin );
			   
			if (PropertyHasNewValue( RF_GDT_PR_DIGITIZER_IF_FREQ,			pin ) )
			{
				newDigValue 	= true;
				//newIFFreq	 	= false;
				LowSamplingUsed	= false;
				IForLO			= RF_IF_FREQUENCY;
			}
			   
			if (PropertyHasNewValue( RF_GDT_PR_DIGITIZER_LO_FREQ,			pin ) ) 
			{
				newDigValue 	= true;
				//newLOFreq	 	= false;
				LowSamplingUsed	= false;
				IForLO			= RF_LO_FREQUENCY;
			}
		}

		if ( newDigValue )		//	something changed so a SetDigitizer is going to be created
		{

			FloatS		sampleRate	= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_SAMPLE_RATE,		pin );
			FloatS		adcRate		= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_ADC_RATE,			pin );
			UnsignedS	ratio		= GetPropertyValueUnsignedS	( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO,	pin );
			UnsignedS	samples		= GetPropertyValueUnsignedS	( RF_GDT_PR_DIGITIZER_SAMPLES,			pin );
			FloatS		filterFreq	= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_FILTER_FREQ,		pin );
			IntS		precision	= GetPropertyValueIntS		( RF_GDT_PR_DIGITIZER_PRECISION,		pin );
			UnsignedS	averages	= GetPropertyValueUnsignedS	( RF_GDT_PR_DIGITIZER_UTP_AVERAGES,		pin );
			IntS		digAveMode	= GetPropertyValueIntS		( RF_GDT_PR_DIGITIZER_AVERAGE_MODE,		pin );
			UnsignedS	numLoops	= GetPropertyValueUnsignedS	( RF_GDT_PR_DIGITIZER_NUMBER_OF_LOOPS,	pin );
			BoolS		lowSampling = GetPropertyValueBoolS		( RF_GDT_PR_DIGITIZER_LOW_SAMPLING,		pin );
			FloatS		carrier		= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_CARRIER_FREQ,		pin );
			FloatS		ifFreq		= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_IF_FREQ,			pin );
			FloatS		loFreq		= GetPropertyValueFloatS	( RF_GDT_PR_DIGITIZER_LO_FREQ,			pin );
			BoolS		syncDDC		= GetPropertyValueBoolS		( RF_GDT_PR_DIGITIZER_SYNC_DDC, 		pin );
			BoolS		utpSync		= GetPropertyValueBoolS		( RF_GDT_PR_DIGITIZER_UTP_SYNC, 		pin );

			BoolS		downConvert = GetPropertyValueBoolS		( RF_GDT_PR_DIGITIZER_USE_DOWN_CONVERTER, pin );  //	IS THIS REALLY NEEDED HERE ??

#if 0
			printf( "\t ##### newDigValue %d  newSampleRate %d  newConverterRate %d  newCarrier %d  newFreqType %d  newIFFreq %d  newLOFreq %d\n",
					newDigValue, newSampleRate, newConverterRate, newCarrier, newFreqType, newIFFreq, newLOFreq);

			std::cout << std::endl;
			printf( "\t Sample rate  %10.5f MHz\n",	(float)sampleRate / 1.0e6	); 
			printf( "\t ADC rate     %10.5f MHz\n", (float)adcRate 	  / 1.0e6	);
			printf( "\t Dec Ratio    %10d\n", 		(int)ratio					);
			printf( "\t Samples      %10d\n", 		(int)samples				);
			printf( "\t Filter freq  %10.5f MHz\n", (float)filterFreq / 1.0e6	);
			printf( "\t Precision    %10d\n", 		(int)precision				);
			printf( "\t Averages     %10d\n", 		(int)averages				);
			printf( "\t Ave Mode     %10d\n",		(int)digAveMode				);
			printf( "\t Loops        %10d\n", 		(int)numLoops				);
			printf( "\t Low Sampling %10d\n",		(int)lowSampling			);
			printf( "\t Carrier      %10.5f MHz\n", (float)carrier 	  / 1.0e6	);
			printf( "\t IF or LO     %10d  %s\n", 	(int)IForLO, IForLO == RF_IF_FREQUENCY ? "IF" : "LO" );
			printf( "\t IF freq      %10.5f MHz\n", (float)ifFreq 	  / 1.0e6	);
			printf( "\t LO freq      %10.5f MHz\n", (float)loFreq 	  / 1.0e6	);
			printf( "\t Sync DDC     %10d\n", 		(int)syncDDC				);
			printf( "\t UTP Sync     %10d\n", 		(int)utpSync				);
			//	printf( "\t %-20s : ", "Down convert"	);		downConvert	.Print();
			std::cout << std::endl;
#endif

			if ( ConverterRateUsed )
			{
				if ( LowSamplingUsed )
				{
//	#define	SHOW_ACTION
#ifdef	SHOW_ACTION
					printf( "\t ########### Converter rate with low sampling\n" );
#endif
					UTL_GDT_SYNTAX12( UTL_RF::SetDigitizer, (PinML)pin, adcRate, ratio, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, lowSampling, syncDDC, utpSync );
				}
				else if ( IForLO == RF_IF_FREQUENCY )
				{
#ifdef	SHOW_ACTION
					printf( "\t ########### Converter rate with IF Frequency\n" );
#endif
					UTL_GDT_SYNTAX14( UTL_RF::SetDigitizer, (PinML)pin, adcRate, ratio, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, carrier, RF_IF_FREQUENCY, ifFreq, syncDDC, utpSync );
				}
				else
				{
#ifdef	SHOW_ACTION
					printf( "\t ########### Converter rate with LO Frequency\n" );
#endif
					UTL_GDT_SYNTAX14( UTL_RF::SetDigitizer, (PinML)pin, adcRate, ratio, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, carrier, RF_LO_FREQUENCY, ifFreq, syncDDC, utpSync );
				}
			}
			else
			{
				if ( LowSamplingUsed )
				{
#ifdef	SHOW_ACTION
					printf( "\t ########### Sample rate with low sampling\n" );
#endif
					UTL_GDT_SYNTAX11( UTL_RF::SetDigitizer, (PinML)pin, sampleRate, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, lowSampling, syncDDC, utpSync );
				}
				else if ( IForLO == RF_IF_FREQUENCY )
				{
#ifdef	SHOW_ACTION
					printf( "\t ########### Sample rate with IF Frequency\n" );
#endif
					UTL_GDT_SYNTAX13( UTL_RF::SetDigitizer, (PinML)pin, sampleRate, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, carrier, RF_IF_FREQUENCY, ifFreq, syncDDC, utpSync );
				}
				else
				{
#ifdef	SHOW_ACTION
					printf( "\t ########### Sample rate with LO Frequency\n" );
#endif
					UTL_GDT_SYNTAX13( UTL_RF::SetDigitizer, (PinML)pin, sampleRate, samples, filterFreq, (RFPrecisionS)precision, 	
																	averages, (RFAverageModeS)digAveMode, numLoops, carrier, RF_LO_FREQUENCY, ifFreq, syncDDC, utpSync );
				}
			}
			UTL_GDT_SYNTAX0( UTL_RF::Prepare );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set measure
	//

	//	common measurement settings
	//
	if ( PropertyExists( RF_GDT_PR_MEAS_RESBW_USER_MODE ) 
	  && PropertyExists( RF_GDT_PR_MEAS_MODE 			) 			
	  && PropertyExists( RF_GDT_PR_MEAS_FREQUENCY 		) 		
	  && PropertyExists( RF_GDT_PR_MEAS_LEVEL 			) 			
	  && PropertyExists( RF_GDT_PR_MEAS_SYNC_MODE 		) )
	{
		bool	newMeasValue	= false;
		bool	newFilterValue 	= false;
		//bool	newOccupiedBW  	= false;

		if ( PropertyHasNewValue( RF_GDT_PR_MEAS_RESBW_USER_MODE, pin ) )
		{
			IntM	mode	= GetPropertyValueIndexS( RF_GDT_PR_MEAS_RESBW_USER_MODE, pin );
			MeasureUserUsed = ( mode > 0 ) ? true : false;
			newMeasValue 	= true;
		}

		//	has any common value been changed?
		//
		if ( PropertyHasNewValue( RF_GDT_PR_MEAS_MODE, 				pin ) 
		  || PropertyHasNewValue( RF_GDT_PR_MEAS_FREQUENCY,			pin ) 
		  || PropertyHasNewValue( RF_GDT_PR_MEAS_LEVEL,				pin ) 
		  || PropertyHasNewValue( RF_GDT_PR_MEAS_SYNC_MODE,			pin ) )
		{
			newMeasValue	= true;
		}

		RFMeasureModeS	measMode	= (RFMeasureModeS)GetPropertyValueIntS	( RF_GDT_PR_MEAS_MODE,				pin );
		FloatM			measFreq	= GetPropertyValueFloatS				( RF_GDT_PR_MEAS_FREQUENCY,			pin );
		FloatM			measLevel	= GetPropertyValueFloatS				( RF_GDT_PR_MEAS_LEVEL,				pin );
		RFSyncModeS		syncMode 	= GetPropertyValueBoolS( RF_GDT_PR_MEAS_SYNC_MODE, pin ) ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS;

		//	has any user measurement value been changed?
		//
		if ( PropertyExists ( RF_GDT_PR_MEAS_LO_OFFSET 			)
		  && PropertyExists ( RF_GDT_PR_MEAS_FILTER_TYPE 		)
		  && PropertyExists ( RF_GDT_PR_MEAS_FILTER_FREQUENCY 	)
		  && PropertyExists ( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY )
		  && PropertyExists ( RF_GDT_PR_MEAS_OCCUPIED_BW 		)
		  && PropertyExists ( RF_GDT_PR_MEAS_PERFORMANCE 		) )
		{
			if ( PropertyHasNewValue( RF_GDT_PR_MEAS_LO_OFFSET,   pin )
			  || PropertyHasNewValue( RF_GDT_PR_MEAS_PERFORMANCE, pin ) )
			{
				newMeasValue	= true;
				MeasureUserUsed	= true;
			}

			if ( PropertyHasNewValue( RF_GDT_PR_MEAS_FILTER_TYPE,		 pin ) 
			  || PropertyHasNewValue( RF_GDT_PR_MEAS_FILTER_FREQUENCY,   pin )
			  || PropertyHasNewValue( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY, pin ) )
			{
				newMeasValue	= true;
				MeasureUserUsed = true;
				newFilterValue	= true;
			}
			
			if ( PropertyHasNewValue( RF_GDT_PR_MEAS_OCCUPIED_BW, pin ) ) 
			{
				newMeasValue 	= true;
				MeasureUserUsed	= true;
				//newOccupiedBW	= true;
			}
		}

		//	has any of the non-'user' values been changed?
		//
		if ( ( PropertyExists( RF_GDT_PR_MEAS_RESBW ) 			  && PropertyHasNewValue( RF_GDT_PR_MEAS_RESBW, 			pin ) ) 
		  || ( PropertyExists( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE ) && PropertyHasNewValue( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE ) && PropertyHasNewValue( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_SYNC_DDC ) 		  && PropertyHasNewValue( RF_GDT_PR_MEAS_SYNC_DDC, 			pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_UTP_SYNC ) 		  && PropertyHasNewValue( RF_GDT_PR_MEAS_UTP_SYNC, 			pin ) ) )
		{
			MeasureUserUsed = false;
		}

		if ( newMeasValue )
		{
#if 0
			printf( "\t ########### newMeasValue %d  MeasureUserUsed %d  newFilter %d  newOccBW %d\n", newMeasValue, MeasureUserUsed, newFilterValue, newOccupiedBW );
#endif

			//	above we figure out what the user changed now we figure out how to respond to it
			//	
			if ( ! MeasureUserUsed )
			{
				FloatM			resBW	 	= GetPropertyValueFloatS				( RF_GDT_PR_MEAS_RESBW,				pin );
				RFAverageModeS	measAveMode	= (RFAverageModeS)GetPropertyValueIntS	( RF_GDT_PR_MEAS_AVERAGE_MODE,		pin );
				UnsignedS		averages 	= GetPropertyValueUnsignedS				( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pin );
				BoolS			syncDDC		= GetPropertyValueBoolS					( RF_GDT_PR_MEAS_SYNC_DDC, 			pin );
				BoolS			utpSync		= GetPropertyValueBoolS					( RF_GDT_PR_MEAS_UTP_SYNC, 			pin );
#ifdef	SHOW_ACTION
				std::cout << "\t ######### SetMeasure\n" << std::endl;
#endif
				UTL_GDT_SYNTAX10( UTL_RF::SetMeasure, (PinML)pin, measMode, measLevel, measFreq, resBW, averages, measAveMode, syncMode, syncDDC, utpSync );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else 
			{
				RFFilterTypeS	filterType		= (RF_FILTER_TYPE) GetPropertyValueIntS( RF_GDT_PR_MEAS_FILTER_TYPE,	pin );
				FloatM			filterFreq 		= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_FILTER_FREQUENCY,			pin );
				FloatM			loOffset 		= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_LO_OFFSET,					pin );
				FloatM			diplexerFreq	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY,		pin );
				FloatM			occupiedBW		= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_OCCUPIED_BW,				pin );
				RFPerformanceS	measPerformance = (RF_PERFORMANCE) GetPropertyValueIntS( RF_GDT_PR_MEAS_PERFORMANCE,	pin );

				if ( newFilterValue || (! OccupiedBwUsed || (occupiedBW == 0.0) ) )
				{
#ifdef	SHOW_ACTION
					std::cout << "\t ######### SetMeasureUser : filter version\n" << std::endl;
#endif
					UTL_GDT_SYNTAX10( UTL_RF::SetMeasureUser, pin, measMode, measLevel, measFreq, loOffset, filterType, filterFreq, diplexerFreq, measPerformance, syncMode );
					UTL_GDT_SYNTAX0( UTL_RF::Prepare );
				}
				else 
				{
#ifdef	SHOW_ACTION
					std::cout << "\t ######### SetMeasureUser : occupied bandwidth version\n" << std::endl;
#endif
					UTL_GDT_SYNTAX8( UTL_RF::SetMeasureUser, pin, measMode, measLevel, measFreq, loOffset, occupiedBW, measPerformance, syncMode );
					UTL_GDT_SYNTAX0( UTL_RF::Prepare );
				}
			}
		}
	}


	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set noise measurement
	//
	if( 1  //	pinDoingNoise 
			&& PropertyExists( RF_GDT_PR_NOISE_FREQUENCY ) 
			&& PropertyExists( RF_GDT_PR_NOISE_SOURCE_PINS ) 
			&& PropertyExists( RF_GDT_PR_NOISE_DUT_GAIN ) 
			&& PropertyExists( RF_GDT_PR_NOISE_NUM_AVERAGES ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_NOISE_FREQUENCY,	   		pin ) 
	     || PropertyHasNewValue( RF_GDT_PR_NOISE_SOURCE_PINS,  		pin ) 
	     || PropertyHasNewValue( RF_GDT_PR_NOISE_DUT_GAIN,	   		pin ) 
		 || PropertyHasNewValue( RF_GDT_PR_NOISE_NUM_AVERAGES, 		pin ) 
		 || PropertyHasNewValue( RF_GDT_PR_NOISE_SOURCE_FREQUENCY,  pin ) )
		{
			PinML		srcPin   = GetPropertyValueStringS( RF_GDT_PR_NOISE_SOURCE_PINS, pin ); 

#if 0
			std::cout << "\t Source Pin : " << srcPin << std::endl;
			std::cout << "\t Source Pin valid : " << srcPin.Valid() << std::endl;
#endif

			if ( (srcPin != UTL_VOID) && ! srcPin.Valid() )
			{
				srcPin = UTL_VOID;
			}
			FloatS		measFreq = GetPropertyValueFloatS ( RF_GDT_PR_NOISE_FREQUENCY,		 pin );
			FloatS		dutGain	 = GetPropertyValueFloatS ( RF_GDT_PR_NOISE_DUT_GAIN,		 pin );
			UnsignedS	numAvg	 = GetPropertyValueUnsignedS( RF_GDT_PR_NOISE_NUM_AVERAGES,  pin );
			if ( PropertyExists( RF_GDT_PR_NOISE_SOURCE_FREQUENCY ) && PropertyHasNewValue( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, pin ) )
			{
				FloatS	srcFreq	 = GetPropertyValueFloatS ( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, pin );
				UTL_GDT_SYNTAX6( UTL_RF::SetMeasureNoiseYFactor, pin, measFreq, srcFreq, srcPin, dutGain, numAvg );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else 
			{
				UTL_GDT_SYNTAX5( UTL_RF::SetMeasureNoiseTermination, pin, measFreq, srcPin, dutGain, numAvg );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set 1 port vector measurement
	//
	if( pinDoingMeasVector && PropertyExists ( RF_GDT_PR_MEAS_RESBW_USER_MODE ) )
	{
		IntM	mode	= GetPropertyValueIndexS( RF_GDT_PR_MEAS_RESBW_USER_MODE, pin );

		if ( ( PropertyExists( RF_GDT_PR_MEAS_RESBW ) 				&& PropertyHasNewValue( RF_GDT_PR_MEAS_RESBW, 				pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_LEVEL ) 				&& PropertyHasNewValue( RF_GDT_PR_MEAS_LEVEL,				pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_FREQUENCY ) 			&& PropertyHasNewValue( RF_GDT_PR_MEAS_FREQUENCY,			pin ) )
		  || ( PropertyExists( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE )	&& PropertyHasNewValue( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE,	pin ) ) )
		{
			FloatS		measLevel	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_LEVEL,				pin );
			FloatS		measFreq 	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_FREQUENCY,			pin );
			FloatS		resBW	 	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_RESBW,				pin );
			UnsignedS	averages	= GetPropertyValueUnsignedS	( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pin );

#if 0
			printf( "\t %-20s : ", "Meas level" 	);		measLevel	.Print();
			printf( "\t %-20s : ", "Meas freq" 	);		measFreq	.Print();
			printf( "\t %-20s : ", "ResBW" 		);		resBW		.Print();
			printf( "\t %-20s : ", "Averages" 	);		averages	.Print();
			std::cout << std::endl;
#endif
			UTL_GDT_SYNTAX5( UTL_RF::SetMeasure1PortVector, (PinML)pin, measLevel, measFreq, resBW, averages );
			UTL_GDT_SYNTAX0( UTL_RF::Prepare );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set  measure gain
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_MEAS_RF_GAIN ) && PropertyExists( RF_GDT_PR_MEAS_IF_GAIN ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_MEAS_RF_GAIN, pin ) || PropertyHasNewValue( RF_GDT_PR_MEAS_IF_GAIN, pin ) )
		{
			FloatS	rfGain = GetPropertyValueFloatS( RF_GDT_PR_MEAS_RF_GAIN, pin );
			FloatS	ifGain = GetPropertyValueFloatS( RF_GDT_PR_MEAS_IF_GAIN, pin );
			UTL_GDT_SYNTAX3( UTL_RF::SetMeasureGain, pin, rfGain, ifGain );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set  measure level offset
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_MEASURE_LEVEL_OFFSET ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_MEASURE_LEVEL_OFFSET, pin ) )
		{
			FloatS	levelOffset = GetPropertyValueFloatS( RF_GDT_PR_MEASURE_LEVEL_OFFSET, pin );
			UTL_GDT_SYNTAX2( UTL_RF::SetMeasureLevelOffset, pin, levelOffset );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set measure path mode
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_MEASURE_PATH_MODE ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_MEASURE_PATH_MODE, pin ) )
		{
			IntS	pathMode = GetPropertyValueIntS( RF_GDT_PR_MEASURE_PATH_MODE, pin );
			UTL_GDT_SYNTAX2( UTL_RF::SetPathMode, pin, (RFPathModeS)pathMode );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	connect IF output to analog monitor
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_IF_OUTPUT_MONITOR ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_IF_OUTPUT_MONITOR, pin ) )
		{
			BoolS	ifOutState = GetPropertyValueBoolS( RF_GDT_PR_IF_OUTPUT_MONITOR, pin );
			if ( ifOutState )
			{
				UTL_GDT_SYNTAX2( UTL_RF::ConnectIFOutput, pin, (RFIFOutputS)RF_IF_TO_ANALOG_MONITOR );
			}
			else
			{
				UTL_GDT_SYNTAX1( UTL_RF::DisconnectIFOutput, pin );
			}
		}
	}

	//	digitizer triggering
	//
	if( PropertyExists( RF_GDT_PR_DIGITIZER_START_TRIGGER ) && PropertyExists( RF_GDT_PR_DIGITIZER_START_SYNC_REF ) )
	{
		if ( PropertyHasNewValue ( RF_GDT_PR_DIGITIZER_START_TRIGGER,  pin ) || PropertyHasNewValue ( RF_GDT_PR_DIGITIZER_START_SYNC_REF,  pin ) )
		{
			ConnectStateS	connState = (CONNECT_STATE)GetPropertyValueIntS( RF_GDT_PR_DIGITIZER_START_TRIGGER, pin );
			if ( connState == CONNECT_ON )
			{
				UTL_GDT_SYNTAX3( UTL_RF::ConnectTrigger, pin, DSP_TRIGGER_START, GetPropertyValueStringS( RF_GDT_PR_DIGITIZER_START_SYNC_REF, pin ) );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
			else
			{
				UTL_GDT_SYNTAX2( UTL_RF::DisconnectTrigger, pin, DSP_TRIGGER_START );
				UTL_GDT_SYNTAX0( UTL_RF::Prepare );
			}
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set invalid measurement
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_INVALID_MEASURE ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_INVALID_MEASURE, pin ) )
		{
			UTL_GDT_SYNTAX2( UTL_RF::SetInvalidMeasureValue, pin, GetPropertyValueFloatS( RF_GDT_PR_INVALID_MEASURE, pin ) );
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	set timeout path mode
	//
	if( pinDoingMeasure && PropertyExists( RF_GDT_PR_MEASURE_TIMEOUT ) )
	{
		if( PropertyHasNewValue( RF_GDT_PR_MEASURE_TIMEOUT, pin ) )
		{
			UTL_GDT_SYNTAX1( UTL_RF::SetTimeout, GetPropertyValueFloatS( RF_GDT_PR_MEASURE_TIMEOUT, pin ) );
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF_GDT_Instrument::DoOperation() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	The purpose of this method is to perform an operation on the given pins.
//	Its naturally called for one hardware type at a time since the operation
//	buttons are only available in the diagrams and those are hardware type 
//	specific.
//
void UTL_RF_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{

#if 0
	printf( "\n *****     Calling RF GDT DoOperation() : operation %d : Pins = ", operation );
	pins.Print();
#endif

	SiteIter isite	 = ActiveSites.Begin();			//	only one site at a time passes into DoOperation

  	// get list of available setups and current setup
	//
	StringS1D		setups		= UTL_RF::GetSetups();
	int				numSetups 	= setups.GetSize();
	int				npins 		= pins.GetNumPins();			//	actually only one pin at a time gets passed in
	StringS1D		setup(2, "");
	RFSetupModeS2D	setupMode( 2, npins );
	if ( numSetups > 0 )
	{
		for (short type = 1 ; type <= 2 ; type++)
		{
			setup[ type - 1 ] = RFSetupManager->GetSetupName( type );
			if ( setup[ type - 1 ] != UTL_VOID )
			{
				for (short index = 0 ; index < npins ; index++)
				{
					if ( RFSetupManager->SelectPin( pins[ index ], type, false ) )
					{
						setupMode[ type - 1 ][ index ] = RFSetupManager->GetSetupMode( type );
					}
				}
			}
		}
	}
	bool	CurrentSetupExists = ( setup[0].Length() > 0 || setup[1].Length() > 0 ) ? true : false;

	// check pins
	//
	BoolS1D		pinUsingSource		( npins, false );
	BoolS1D		pinUsingToneA		( npins, false );		//	RF_SOURCE_CW
	BoolS1D		pinUsing2Tone		( npins, false );		//	RF_SOURCE_2TONE
	BoolS1D		pinUsingMod			( npins, false );		//	RF_SOURCE_MOD
	BoolS1D		pinUsing2Mod		( npins, false );		//	RF_SOURCE_2TONE_MOD
	BoolS1D		pinUsingCWMod		( npins, false );		//	RF_SOURCE_2TONE_CW_MOD
	BoolS1D		pinDoingNoise		( npins, false );		//	RF_SOURCE_NOISE
    BoolS1D		pinDoingMeasure		( npins, false );		//	RF_MEASURE
    BoolS1D		pinDoingMeasVector	( npins, false );		//	RF_MEASURE_VECTOR

	BoolS1D		pinUsingModSrc1		( npins, false );		//	First source is modulated
	BoolS1D		pinUsingModSrc2		( npins, false );		//	Second source is modulated

	//	GDT operations
	//
	switch (operation)
	{
		case	RF_GDT_OP_INITIALIZE :		
		{
			UTL_RF::Initialize();
			return;
		}

		case	RF_GDT_OP_TERMINATE :		
		{
			UTL_RF::Terminate( pins );
			return;
		}
	}

	StringS1D	setupStr( npins );
	if ( CurrentSetupExists )
	{
		for (short type = 1 ; type <= 2 ; type++)
		{
			for ( int pin_index = 0; pin_index < npins; pin_index++ )
			{
				bool			foundSource = false;
				RFSetupModeS	locSetup	= setupMode[ type - 1 ][ pin_index ];

				setupStr[ pin_index ] = locSetup.GetText();
				int spot = setupStr[ pin_index ].Find( "::" );
				if ( spot > 0 )
				{
					setupStr[ pin_index ].Erase( 0, spot + 2 );
				}
				if ( locSetup & RF_SETUP_SOURCE )
				{
					RFSetupModeS	srcSetup = (RFSetupModeS)( locSetup & ~RF_SETUP_MEASURE );

					if ( ((srcSetup & RF_SOURCE_CW) 		== RF_SOURCE_CW) 
						|| ((srcSetup & RF_SOURCE_MOD)		== RF_SOURCE_MOD) )
					{
						pinUsingSource[ pin_index ] = true; 
						pinUsingToneA [ pin_index ] = true; 
						foundSource = true;
					}
					if ( ((srcSetup & RF_SOURCE_2TONE) 			== RF_SOURCE_2TONE) 
						|| ((srcSetup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
						|| ((srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
					{
						pinUsingSource[ pin_index ] = true; 
						pinUsingToneA [ pin_index ] = true; 
						pinUsing2Tone [ pin_index ] = true; 
						foundSource = true;
					}
					if ( ((srcSetup & RF_SOURCE_MOD)			== RF_SOURCE_MOD) 
						|| ((srcSetup & RF_SOURCE_2TONE_MOD)		== RF_SOURCE_2TONE_MOD)
						|| ((srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD) )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsingMod    [ pin_index ] = true; 
						pinUsingModSrc1[ pin_index ] = true; 	//	mod 1st only
						foundSource = true;
					}
					if ( (srcSetup & RF_SOURCE_2TONE_CW_MOD)	== RF_SOURCE_2TONE_CW_MOD )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsing2Tone  [ pin_index ] = true; 
						pinUsingCWMod  [ pin_index ] = true; 
						pinUsingModSrc2[ pin_index ] = true; 	//	mod 2nd only
						foundSource = true;
					}
					if ( (srcSetup & RF_SOURCE_2TONE_MOD)	== RF_SOURCE_2TONE_MOD )
					{
						pinUsingSource [ pin_index ] = true; 
						pinUsing2Tone  [ pin_index ] = true; 
						pinUsing2Mod   [ pin_index ] = true; 
						pinUsingModSrc1[ pin_index ] = true; 	//	mod both
						pinUsingModSrc2[ pin_index ] = true; 
						foundSource = true;
					}
					if ( ! foundSource && ((srcSetup & RF_SOURCE_NOISE) == RF_SOURCE_NOISE) )
					{
						pinDoingNoise[ pin_index ] = true; 
					}
				}
				if ( (locSetup & RF_MEASURE_VECTOR) == RF_MEASURE_VECTOR )
				{
					pinDoingMeasVector[ pin_index ] = true; 
				}
				if ( locSetup & RF_SETUP_MEASURE )
				{
					pinDoingMeasure[ pin_index ] = true; 
				}
			}
		}
	}
	else
	{
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No operations available without selecting a setup",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );

		return;		//	can't do anything here without a setup except Initialize or Terminate which was done above
	}

#if 0
	IO.Print( IO.Stdout, "\n\t SetupMode            :%s\n",  	setupStr           );
	IO.Print( IO.Stdout, "\t pinUsingSource       : %6d\n", 	pinUsingSource     );
	IO.Print( IO.Stdout, "\t pinUsingToneA        : %6d\n", 	pinUsingToneA      );
	IO.Print( IO.Stdout, "\t pinUsing2Tone        : %6d\n", 	pinUsing2Tone      );
	IO.Print( IO.Stdout, "\t pinDoingNoise        : %6d\n\n",   pinDoingNoise      );

	IO.Print( IO.Stdout, "\t pinUsingMod          : %6d\n", 	pinUsingMod        );
	IO.Print( IO.Stdout, "\t pinUsing2Mod         : %6d\n", 	pinUsing2Mod       );
	IO.Print( IO.Stdout, "\t pinUsingCWMod        : %6d\n", 	pinUsingCWMod      );
	IO.Print( IO.Stdout, "\t pinUsingModSrc1      : %6d\n", 	pinUsingModSrc1    );
	IO.Print( IO.Stdout, "\t pinUsingModSrc2      : %6d\n\n",   pinUsingModSrc2    );

	IO.Print( IO.Stdout, "\t pinDoingMeasure      : %6d\n",	    pinDoingMeasure    );
	IO.Print( IO.Stdout, "\t pinDoingMeasVector   : %6d\n\n",   pinDoingMeasVector );
#endif

	//	GDT operations
	//
	switch (operation)
	{
		/////////////////////////////////////////////////////////////////
		//
		//		Waveform A	
		//
		case	RF_GDT_OP_SELECT_SEQ_WFRM_A	:
		{	
			if ( pinUsingModSrc1[ 0 ] )
			{
				StringS 			wave 	= GetPropertyValueStringS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ 0 ] );
				RFModulationModeM 	modMode = UTL_RF::GetWaveformModulationMode( wave, RF_TONE_1 );
				if ( modMode[ *isite ] != UTL_VOID )
				{
					UTL_RF::SelectWaveform ( wave, pins, modMode[ *isite ], RF_TONE_1 );
				}
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No tone 1 modulation defined for setup of pin",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				return;
			}

			break;
		}
		case	 RF_GDT_OP_PREPARE_A :
		{
			if ( pinUsingModSrc1[ 0 ] )
			{
				try
				{
					UTL_RF::Prepare();
				}
				catch ( ... )
				{
					UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Error while trying to Prepare()", 
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				}
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No tone 1 modulation defined for setup of pin",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				return;
			}


			break;
		}
		case	RF_GDT_OP_START_IMMEDIATE_A :
		{
			if ( pinUsingModSrc1[ 0 ] )
			{
				RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIndexS( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, pins[ 0 ] ));
				if ( modMode >= 0 )
				{
					UTL_RF::StartAWG( pins, modMode, RF_TONE_1 );
				}
			}
			break;
		}
		case	RF_GDT_OP_START_SYNC_A :
		{
			break;
		}
		case	RF_GDT_OP_STOP_AWG_A :
		{
			if ( pinUsingModSrc1[ 0 ] )
			{
				RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIndexS( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, pins[ 0 ] ));
				if ( modMode >= 0 )
				{
					UTL_RF::StopAWG( pins, modMode, RF_TONE_1 );
				}
			}
			break;
		}

		/////////////////////////////////////////////////////////////////
		//
		//		Waveform B	
		//
		case	RF_GDT_OP_SELECT_SEQ_WFRM_B	:
		{	
			if ( pinUsingModSrc2[ 0 ] )
			{
				StringS 			wave 	= GetPropertyValueStringS( RF_GDT_PR_TONE2_AWG_WAVEFORMS, pins[ 0 ] );
				RFModulationModeM 	modMode = UTL_RF::GetWaveformModulationMode( wave, RF_TONE_2 );
				if ( modMode[ *isite ] != UTL_VOID )
				{
					UTL_RF::SelectWaveform ( wave, pins, modMode[ *isite ], RF_TONE_2 );
				}
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No tone 2 modulation defined for setup of pin",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				return;
			}
			break;
		}
		case	 RF_GDT_OP_PREPARE_B :
		{
			if ( pinUsingModSrc2[ 0 ] )
			{
				try
				{
					UTL_RF::Prepare();
				}
				catch ( ... )
				{
					UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Error while trying to Prepare()", 
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				}
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No tone 2 modulation defined for setup of pin",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				return;
			}

			break;
		}
		case	RF_GDT_OP_START_IMMEDIATE_B :
		{
			if ( pinUsingModSrc2[ 0 ] )
			{
				RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIndexS( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, pins[ 0 ] ));
				if ( modMode >= 0 )
				{
					UTL_RF::StartAWG( pins, modMode, RF_TONE_2 );
				}
			}
			break;
		}
		case	RF_GDT_OP_START_SYNC_B :
		{
			break;
		}
		case	RF_GDT_OP_STOP_AWG_B :
		{
			if ( pinUsingModSrc2[ 0 ] )
			{
				RFModulationModeS 	modMode = (RF_MODULATION_MODE)(GetPropertyValueIndexS( RF_GDT_PR_TONE2_AWG_MODULATION_MODE, pins[ 0 ] ));
				if ( modMode >= 0 )
				{
					UTL_RF::StopAWG( pins, modMode, RF_TONE_2 );
				}
			}
			break;
		}

		/////////////////////////////////////////////////////////////////
		//
		//		Digitizer
		//
		case	RF_GDT_OP_READ_POWER	:
		{	
			FloatM1D	powerResult( npins,  -999.0 );
			FloatM1D	simResult  ( npins,  -1.0 );
			if ( pinDoingMeasure[ 0 ] )
			{
				IntS mode = GetPropertyValueIntS( RF_GDT_PR_MEAS_RESBW_USER_MODE, pins[ 0 ] );
				if ( mode == 0 )		//	SetMeasure
				{
					RFMeasureModeS	measMode	= (RF_MEASURE_MODE)	GetPropertyValueIntS	 ( RF_GDT_PR_MEAS_MODE,				 pins[ 0 ] );
					FloatS			measLevel	= 					GetPropertyValueFloatS	 ( RF_GDT_PR_MEAS_LEVEL,			 pins[ 0 ] );
					FloatS			measFreq 	= 					GetPropertyValueFloatS	 ( RF_GDT_PR_MEAS_FREQUENCY,		 pins[ 0 ] );
					UnsignedS		averages	= 					GetPropertyValueUnsignedS( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pins[ 0 ] );
					RFAverageModeS	measAveMode	= (RF_AVERAGE_MODE)	GetPropertyValueIntS	 ( RF_GDT_PR_MEAS_AVERAGE_MODE,		 pins[ 0 ] );
					FloatS			resBW	 	= 					GetPropertyValueFloatS	 ( RF_GDT_PR_MEAS_RESBW,			 pins[ 0 ] );

#if 0
					printf( "\n\t %-20s : ", "Meas mode" );	measMode	.Print();
					printf( "\t %-20s : ", "Meas level" );	measLevel	.Print();
					printf( "\t %-20s : ", "Meas freq" );	measFreq	.Print();
					printf( "\t %-20s : ", "ResBW" );		resBW		.Print();
					printf( "\t %-20s : ", "Averages" );		averages	.Print();
					printf( "\t %-20s : ", "Ave mode" );		measAveMode		.Print();
					std::cout << std::endl;
#endif

					UTL_RF::SetMeasure( pins, measMode, measLevel, measFreq, resBW, averages, (RFAverageModeS)measAveMode );
				}
				else if ( mode == 1 )		//	SetMeasureUser
				{
					RFMeasureModeS	measMode		= (RF_MEASURE_MODE)	GetPropertyValueIntS	( RF_GDT_PR_MEAS_MODE,				pins[ 0 ] );
					RFFilterTypeS	filterType		= (RF_FILTER_TYPE) 	GetPropertyValueIntS	( RF_GDT_PR_MEAS_FILTER_TYPE,		pins[ 0 ] );
					FloatS			filterFreq 		= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_FILTER_FREQUENCY,	pins[ 0 ] );
					FloatS			measLevel		= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_LEVEL,				pins[ 0 ] );
					FloatS			measFreq 		= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_FREQUENCY,			pins[ 0 ] );
					FloatS			loOffset 		= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_LO_OFFSET,			pins[ 0 ] );
					FloatS			diplexerFreq	= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY,pins[ 0 ] );
					FloatS			occupiedBW		= 					GetPropertyValueFloatS	( RF_GDT_PR_MEAS_OCCUPIED_BW,		pins[ 0 ] );

#if 0
					printf( "\n\t %-20s : ", "Meas mode" );		measMode	.Print();
					printf( "\t %-20s : ", "Meas level" );		measLevel	.Print();
					printf( "\t %-20s : ", "Meas freq" );		measFreq	.Print();
					printf( "\t %-20s : ", "LO offset" );		loOffset	.Print();
					printf( "\t %-20s : ", "Filter type" );		filterType	.Print();
					printf( "\t %-20s : ", "Filter freq" );		filterFreq	.Print();
					printf( "\t %-20s : ", "Diplexer freq" );	diplexerFreq.Print();
					printf( "\t %-20s : ", "Occupied BW" );		occupiedBW	.Print();
					std::cout << std::endl;
#endif

					if ( occupiedBW > 0.0 )
					{
						UTL_RF::SetMeasureUser( pins, measMode, measLevel, measFreq, loOffset, occupiedBW );
					}
					else
					{
						UTL_RF::SetMeasureUser( pins, measMode, measLevel, measFreq, loOffset, filterType, filterFreq, diplexerFreq );
					}
				}
				UTL_RF::Prepare();									//	measure setup previously done
				UTL_RF::Wait( pins[ 0 ] );
				TIME.Wait( 20.0e-3 );
				UTL_RF::StartMeasure( pins[ 0 ] );
				UTL_RF::ReadPower( pins[ 0 ], powerResult, simResult );

				SetPropertyValueFloatM1D( RF_GDT_PR_MEASURE_RESULT_RE, pins, powerResult );
				SetPropertyValueFloatM1D( RF_GDT_PR_MEASURE_RESULT_IM, pins, FloatM1D( 1, 0.0 ) );
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Selected pin is not setup for measurement ",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
			}
			break;
		}

		case	RF_GDT_OP_READ_ONE_PORT_VECTOR	:
		{	
			FloatM1D	onePortResult( 2,  -999.0 );
			FloatM1D	simResult	 ( 2,  -1.0 );
			if ( pinDoingMeasVector[ 0 ] )
			{
				FloatS					measLevel	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_LEVEL,				pins[ 0 ] );
				FloatS					maxFreq 	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_FREQUENCY,			pins[ 0 ] );
				FloatS					resBW	 	= GetPropertyValueFloatS	( RF_GDT_PR_MEAS_RESBW,				pins[ 0 ] );
				UnsignedS				averages	= GetPropertyValueUnsignedS	( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE, pins[ 0 ] );

				RFVectorResultTypeS		resultType	= (RF_VECTOR_RESULT_TYPE)GetPropertyValueIntS( RF_GDT_PR_ONE_PORT_RESULT_TYPE,	pins[ 0 ] );
				RFDataModeS 			dataMode	= (RF_DATA_MODE)GetPropertyValueIntS		 ( RF_GDT_PR_ONE_PORT_DATA_MODE,	pins[ 0 ] );

#if 0
				std::cout <<  "\n\t ##### resultType : " <<  resultType << std::endl;
				std::cout <<  "\t ##### dataMode   : " <<  dataMode   << std::endl;
				std::cout <<  "\t ##### measLevel  : " <<  measLevel  << std::endl;
				std::cout <<  "\t ##### maxFreq    : " <<  maxFreq    << std::endl;
				std::cout <<  "\t ##### resBW      : " <<  resBW      << std::endl;
				std::cout <<  "\t ##### averages   : " <<  averages   << std::endl;
#endif

				UTL_RF::SetMeasure1PortVector( pins[ 0 ], measLevel, maxFreq, resBW, averages );
				UTL_RF::Prepare();									//	measure setup previously done
				UTL_RF::Wait( pins[ 0 ] );
				TIME.Wait( 20.0e-3 );
				UTL_RF::StartMeasure( pins[ 0 ] );
				UTL_RF::Read1PortVector( pins[ 0 ], resultType, dataMode, onePortResult, simResult );

				SetPropertyValueFloatM1D( RF_GDT_PR_MEASURE_RESULT_RE, pins, FloatM1D( 1, onePortResult[ 0 ] ) );
				SetPropertyValueFloatM1D( RF_GDT_PR_MEASURE_RESULT_IM, pins, FloatM1D( 1, onePortResult[ 1 ] ) );
			}
			else
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Selected pin is not setup for vector measurement ",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
			}
			break;
		}

		case	RF_GDT_OP_NOISE_TERMINATION	:
		{
			if ( CurrentSetupExists 
					&& PropertyExists( RF_GDT_PR_NOISE_FREQUENCY ) 
					&& PropertyExists( RF_GDT_PR_NOISE_DUT_GAIN ) 
					&& PropertyExists( RF_GDT_PR_NOISE_NUM_AVERAGES ) )
			{
				FloatM1D	noiseResult(3, -999.9 );
				if ( pinDoingMeasure[ 0 ] )
				{
					PinML		srcPins  = GetPropertyValueStringS	( RF_GDT_PR_NOISE_SOURCE_PINS, 	pins[ 0 ] );
					FloatS		measFreq = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_FREQUENCY, 	pins[ 0 ] );
					FloatS		dutGain	 = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_DUT_GAIN,		pins[ 0 ] );
					UnsignedS	numAvg	 = GetPropertyValueUnsignedS( RF_GDT_PR_NOISE_NUM_AVERAGES, pins[ 0 ] );
					
#if 0
				std::cout <<  "\n\t ##### NOISE TERM"  <<  std::endl;
				std::cout <<  "\t ##### srcPins  : " <<  srcPins  << std::endl;
				std::cout <<  "\t ##### measFreq : " <<  measFreq << std::endl;
				std::cout <<  "\t ##### dutGain  : " <<  dutGain  << std::endl;
				std::cout <<  "\t ##### numAvg   : " <<  numAvg   << std::endl;
#endif

					UTL_RF::SetMeasureNoiseTermination( pins[ 0 ], measFreq, srcPins, dutGain, numAvg );
					UTL_RF::Prepare();
					UTL_RF::Wait( pins[ 0 ] );
					TIME.Wait( 20.0e-3 );
					UTL_RF::StartMeasure( pins[ 0 ] );
					UTL_RF::ReadNoise( pins[ 0 ], noiseResult, FloatM1D(3, 0.321) );

#if 0
					std::cout << "\t $$$$$  Noise Termination = " << noiseResult << std::endl;
#endif

					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_FACTOR,	pins, FloatM1D( 1, noiseResult[ 0 ] ) );
					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_FIGURE,	pins, FloatM1D( 1, noiseResult[ 1 ] ) );
					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_DUT_GAIN,	pins, FloatM1D( 1, noiseResult[ 2 ] ) );
				}
				else
				{
					UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Selected pin is not setup for measurement ",
							UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				}
			}
			break;
		}

		case	RF_GDT_OP_NOISE_Y_FACTOR :
		{
			if ( CurrentSetupExists 
					&& PropertyExists( RF_GDT_PR_NOISE_FREQUENCY ) 
					&& PropertyExists( RF_GDT_PR_NOISE_DUT_GAIN ) 
					&& PropertyExists( RF_GDT_PR_NOISE_NUM_AVERAGES ) 
					&& PropertyExists( RF_GDT_PR_NOISE_SOURCE_FREQUENCY ) )
			{
				FloatM1D	noiseResult(3,  -999.0 );
				if ( pinDoingMeasure[ 0 ] )
				{
					PinML		srcPins  = GetPropertyValueStringS	( RF_GDT_PR_NOISE_SOURCE_PINS, 		pins[ 0 ] );
					FloatS		srcFreq	 = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, pins[ 0 ] );
					FloatS		measFreq = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_FREQUENCY,		pins[ 0 ] );
					FloatS		dutGain	 = GetPropertyValueFloatS	( RF_GDT_PR_NOISE_DUT_GAIN,			pins[ 0 ] );
					UnsignedS	numAvg	 = GetPropertyValueUnsignedS( RF_GDT_PR_NOISE_NUM_AVERAGES,		pins[ 0 ] );
					
#if 0
				std::cout <<  "\n\t ##### NOISE Y FACTOR"  		  << std::endl;
				std::cout <<  "\t ##### srcPins  : " <<  srcPins  << std::endl;
				std::cout <<  "\t ##### srcFreq  : " <<  srcFreq  << std::endl;
				std::cout <<  "\t ##### measFreq : " <<  measFreq << std::endl;
				std::cout <<  "\t ##### dutGain  : " <<  dutGain  << std::endl;
				std::cout <<  "\t ##### numAvg   : " <<  numAvg   << std::endl;
#endif
					UTL_RF::SetMeasureNoiseYFactor( pins[ 0 ], measFreq, srcFreq, srcPins, dutGain, numAvg );
					UTL_RF::Prepare();
					UTL_RF::Wait( pins[ 0 ] );
					TIME.Wait( 20.0e-3 );
					UTL_RF::StartMeasure( pins[ 0 ] );
					UTL_RF::ReadNoise( pins[ 0 ], noiseResult, FloatM1D(2, 0.3215) );

#if 0
					std::cout << "\t $$$$$  Noise Y Factor = " << noiseResult << std::endl;
#endif

					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_FACTOR,	pins, FloatM1D( 1, noiseResult[ 0 ] ) );
					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_FIGURE,	pins, FloatM1D( 1, noiseResult[ 1 ] ) );
					SetPropertyValueFloatM1D( RF_GDT_PR_NOISE_RESULT_DUT_GAIN,	pins, FloatM1D( 1, noiseResult[ 2 ] ) );
				}
				else
				{
					UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Selected pin is not setup for measurement ",
							UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );
				}
			}
			break;
		}



	}
}

void UTL_RF_GDT_Instrument::GetMeasureSettings(const PinM&  pin, RFMeasureModeS&	measMode, FloatM& resBW, UnsignedS&	averages,
                            RFAverageModeS&	measAveMode, RFSyncModeS&		syncMode, BoolS&	syncDDC, BoolS&	utpSync)
{
#if 0
	printf( "\n *****     Calling RF GDT GetMeasureSettings() : Pin  = " );
	pin.Print();
#endif

    measMode = UTL_RF::GetMeasureMode(pin)[SITE_1];
    resBW   = 	UTL_RF::GetMeasureResolutionBandwidth(pin);
    averages = UTL_RF::GetMeasureAverages(pin)[SITE_1];
	measAveMode	= UTL_RF::GetMeasureAverageMode(pin)[SITE_1];
	if(RFPropertyManager)
	{
        RFPropertyManager->GetProperty( UTL_RF_PR_SYNC_MODE, syncMode );
		BoolM1D		syncDDCM( 1, false );
        BoolM1D  utpSyncM( 1, false );
		
        if ( RFSetupManager->SelectPin(pin, RF_SETUP_MEASURE, false ) )
        {
            PinML digPins = RFSetupManager->GetDIGPins();  // just to keep from blowing up
            if ( digPins.GetNumPins() > 0 )
            {
                DSPPropertyManager->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, (PinML)digPins, syncDDCM );
                DSPPropertyManager->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, (PinML)digPins, utpSyncM);
                
            }
            syncDDC = syncDDCM[SITE_1][0];
            utpSync = utpSyncM[SITE_1][0];
        } 
    }

#if 0
    std::cout <<  "\n\t ##### GetMeasureSettings"      << std::endl;
    std::cout <<  "\t ##### measMode  : " <<  measMode  << std::endl;
    std::cout <<  "\t ##### resBW  : " <<  resBW  << std::endl;
    std::cout <<  "\t ##### averages : " <<  averages << std::endl;
    std::cout <<  "\t ##### measAveMode  : " <<  measAveMode  << std::endl;
    std::cout <<  "\t ##### syncMode   : " <<  syncMode   << std::endl;  
    std::cout <<  "\t ##### syncDDC  : " <<  syncDDC  << std::endl;
    std::cout <<  "\t ##### utpSync   : " <<  utpSync   << std::endl;  
#endif

}

void UTL_RF_GDT_Instrument::SetEditable(bool value)
{
    if (PropertyExists( RF_GDT_PR_SOURCEA_FREQUENCY) ||
        PropertyExists( RF_GDT_PR_SOURCEA_PORT_LEVEL)||	
        PropertyExists( RF_GDT_PR_SOURCEB_FREQUENCY) || 
        PropertyExists( RF_GDT_PR_SOURCEB_PORT_LEVEL) )
	{
        SetPropertyEditable( RF_GDT_PR_SOURCEA_PORT_LEVEL, value );
        SetPropertyEditable( RF_GDT_PR_SOURCEA_FREQUENCY,  value );
        SetPropertyEditable( RF_GDT_PR_SOURCEB_PORT_LEVEL, value );
        SetPropertyEditable( RF_GDT_PR_SOURCEB_FREQUENCY,  value );
    }
}
 


