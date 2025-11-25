 //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rfnh_gdt.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-01 KL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"
#include "rfnh_data.h"

#include "testerbus/manager/TesterBusIf.h"

#include <iomanip>
using namespace std;

#define	NO_PIN_SELECTED			"   ---"
#define	NOTHING_SELECTED		"     --------"
#define	NO_PORT_SOURCE			"PORT NOT SOURCING"
#define	NO_PORT_MEASURE			"PORT NOT MEASURING"

// RFNH hardware object pointer
//
extern	RFNH_HARDWARE* RFNHHW;
extern UTL_RF_SETUP_MANAGER *RFSetupManager;
extern UTL_PROPERTY_MANAGER *DSPPropertyManager;
extern UTL_PROPERTY_MANAGER *RFPropertyManager;
extern UTL_WAVEFORM_MANAGER *WaveformManager;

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

bool DEBUG_FLAG = true;
#define dcout if (DEBUG_FLAG) cout
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//   UTL_RFNH_GDT_Instrument::GetGeneratorSettings() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void UTL_RFNH_GDT_Instrument::GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level )
{	
	frequency =    0.0;
	level	  = -100.0;

	if ( RFNHHW != NULL )
	{
/*    
		RFNH_GEN	*pGen =	RFNHHW->GetGenerator( genNum );

		if ( pGen != NULL )
		{
			frequency = pGen->GetSetFrequency(); 
			level	  = pGen->GetSetLevel();
		}
*/
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_GDT_Instrument::GetPortModuleSource() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleSource( const RF_PORT portNum, RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain )
{	
	srcPort = RF_PORT_NONE;
	srcMode = RF_PORT_SRC_MODE_ISOLATED;
	srcGain = RF_PORT_SRC_NOISE;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_8 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		srcPort = pPortMod->GetSrcPort();
		srcMode = pPortMod->GetSrcMode();
		srcGain = pPortMod->GetSrcGain();

#if 0
		printf( "\t$$$$ %p portNum %2d : src %2d mode %2d gain %d\n", pPortMod, portNum, modNum, srcPort, srcMode, srcGain );
#endif

	}
*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_GDT_Instrument::GetPortModuleMeasure() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleMeasure( const RF_PORT portNum, RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain )
{	
	msrPort = RF_PORT_NONE;
	msrMode = RF_PORT_RCV_MODE_ISOLATED;
	msrGain = RF_PORT_GAIN_TERMINATED;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		int	modNum		= ( portNum - 1 ) >> 3;			// a number from 0 to 3 - 4 port per module

		msrPort = pPortMod->GetMsrPort();				//	returns relative measure port if any
		msrMode = pPortMod->GetMsrMode( modNum );		//	with corresponding mode
		msrGain = pPortMod->GetMsrGain( modNum );		//	and gain
		//	msrGain = pPortMod->GetMsrGain1();

#if 0
		if ( msrPort > 0 )
			printf( "\t$$$$ %p portNum %2d <%d> : msr %d mode %2d gain %d\n", pPortMod, portNum, modNum, msrPort, msrMode, msrGain );
#endif

	}
*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_GDT_Instrument::GetPortModuleNoiseOn() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleNoiseOn( const RF_PORT portNum, bool  &noiseOn )
{	
	noiseOn = false;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		noiseOn = pPortMod->GetSrcNoise();

#if 0
		printf( "\t$$$$ %p portNum %2d : srcNoise %d\n", pPortMod, portNum, noiseOn );
#endif

	}
*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NH_GDT_Instrument::GetPortModuleDiscriminator() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator )
{	
	discriminator = RF_PORT_DISCRIMINATOR_3_2GHZ;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		discriminator = pPortMod->GetMsrDiscriminator();

#if 0
		printf( "\t$$$$ %p portNum %2d : discriminator %d\n", pPortMod, portNum, discriminator );
#endif

	}
*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_GDT_Instrument::GetPortModuleDiplexer() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer )
{	
	diplexer = RF_PORT_DIPLEXER_7MHZ;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		diplexer = pPortMod->GetMsrDiplexer();

#if 0
		printf( "\t$$$$ %p portNum %2d : diplexer %d\n", pPortMod, portNum, diplexer );
#endif

	}
*/
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_GDT_Instrument::GetPortModuleIFFilter() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	UTL_RFNH_GDT_Instrument::GetPortModuleIFFilter( const RF_PORT portNum, RF_PORT_FILTER  &ifFilter )
{	
	ifFilter = RF_PORT_FILTER_BP_1MHZ;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}
/*
	RFNH_PORT_MODULE	*pPortMod = RFNHHW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		ifFilter = pPortMod->GetMsrIFFilter();

#if 0
		printf( "\t$$$$ %p portNum %2d : ifFilter %d\n", pPortMod, portNum, ifFilter );
#endif

	}
*/
}

//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//	Initialization for the RF GDTs
//

int UTL_RFNH_GDT_Instrument::Initialize( void )  
    {	
    
    printf( "\n *****     Calling  UTL_RFNH_GDT_Instrument::Initialize ()\n" );
    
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
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I, new UTL_GDT_PROPERTY( "Tone1AwgInterpRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I interpolation ratio for Tone1"  ) );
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
  RegisterProperty( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q,	new UTL_GDT_PROPERTY( "Tone1AwgInterpRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q interpolation ratio for Tone1"  ) );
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
  RegisterProperty( RF_GDT_PR_SOURCEA_POWER_LEVEL,      	new UTL_GDT_PROPERTY( "SourceAPowerLevel",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Source power level for A"  ) );
  RegisterProperty( RF_GDT_PR_SOURCEA_FREQUENCY,		new UTL_GDT_PROPERTY( "SourceAFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Source frequency for A"  ) );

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
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "T1WaveformIFilterFreq",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform filter frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_I,	new UTL_GDT_PROPERTY( "T1WaveformIMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_I,	new UTL_GDT_PROPERTY( "T1WaveformILoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I,	new UTL_GDT_PROPERTY( "T1WaveformISamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_I,		new UTL_GDT_PROPERTY( "T1WaveformICarrierFrequency",GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform carrier frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SCALE_FACTOR_I,new UTL_GDT_PROPERTY( "T1WaveformIScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_ENABLE_MARKER1,				new UTL_GDT_PROPERTY( "T1Enable Marker1",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker1"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE,			new UTL_GDT_PROPERTY( "T1WaveformQMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform Q mode"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQSampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "T1WaveformQFilterFreq",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform filter frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_MAX_VOLTAGE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_LOOP_COUNT_Q,	new UTL_GDT_PROPERTY( "T1WaveformQLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q,	new UTL_GDT_PROPERTY( "T1WaveformQSamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE1_AWG_WAVEFORM_CARRIER_Q,		new UTL_GDT_PROPERTY( "T1WaveformQCarrierFrequency",GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform carrier frequency for Q"  ) );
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
  RegisterProperty( RF_GDT_PR_TONE1_AWG_STATUS,					new UTL_GDT_PROPERTY( "T1AwgStatus",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG" ) );



  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TONE 2 - AWG I
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_AWG_TONE2_SAMPLE_RATE_I,	new UTL_GDT_PROPERTY( "Tone2AwgSampleRateI",	GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG I sample rate for Tone2"  ) );
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I,	new UTL_GDT_PROPERTY( "Tone2AwgInterpRatioI",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG I interpolation ratio for Tone2"  ) );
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
  RegisterProperty( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q,	new UTL_GDT_PROPERTY( "Tone2AwgInterpRatioQ",	GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"AWG Q interpolation ratio for Tone2"  ) );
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
  RegisterProperty( RF_GDT_PR_SOURCEB_FREQUENCY,		new UTL_GDT_PROPERTY( "SourceBFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Source frequency for B"  ) );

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
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_I,	new UTL_GDT_PROPERTY( "T2WaveformIFilterFreq",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform filter frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_I,	new UTL_GDT_PROPERTY( "T2WaveformIMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_I,	new UTL_GDT_PROPERTY( "T2WaveformILoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I,	new UTL_GDT_PROPERTY( "T2WaveformISamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_I,		new UTL_GDT_PROPERTY( "T2WaveformICarrierFrequency",GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform carrier frequency for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SCALE_FACTOR_I,new UTL_GDT_PROPERTY( "T2WaveformIScaleFactor",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"Waveform scale factor for I"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_ENABLE_MARKER1,				new UTL_GDT_PROPERTY( "T2Enable Marker1",			GDT_PROPERTY_TYPE_BOOLEAN,  NULL,	true,	"Enable Marker1"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_QMODE,			new UTL_GDT_PROPERTY( "T2WaveformQMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform Q mode"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_RATE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQSampleRate",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform sample rate for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_FILTER_FREQ_Q,	new UTL_GDT_PROPERTY( "T2WaveformQFilterFreq",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform filter frequency for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_MAX_VOLTAGE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQMaxVoltage",		GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Waveform maximum voltage for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_LOOP_COUNT_Q,	new UTL_GDT_PROPERTY( "T2WaveformQLoopCount",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform loop count for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q,	new UTL_GDT_PROPERTY( "T2WaveformQSamplingMode",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Waveform sample mode for Q"  ) );
  RegisterProperty( RF_GDT_PR_TONE2_AWG_WAVEFORM_CARRIER_Q,		new UTL_GDT_PROPERTY( "T2WaveformQCarrierFrequency",GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Waveform carrier frequency for Q"  ) );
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
  RegisterProperty( RF_GDT_PR_TONE2_AWG_STATUS,					new UTL_GDT_PROPERTY( "T2AwgStatus",				GDT_PROPERTY_TYPE_STRING,	NULL,	false,	"Status of the AWG" ) );


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - PORT MODULE (RF COMMON)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_RF_GAIN,						new UTL_GDT_PROPERTY( "MeasureRFGain",				GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"RF gain level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_PORT_DIPLEXER_FREQUENCY,  		new UTL_GDT_PROPERTY( "MeasureRFDiplexer",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Diplexer frequency for IF measure"  ) );
  RegisterProperty( RF_GDT_PR_LO_FREQUENCY,						new UTL_GDT_PROPERTY( "LOFrequency",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Frequency for LO generator"  ) );
  RegisterProperty( RF_GDT_PR_LO_LEVEL,							new UTL_GDT_PROPERTY( "LOLevel",					GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Level for LO generator"  ) );
  RegisterProperty( RF_GDT_PR_PORT_RF_FILTER_FREQUENCY,			new UTL_GDT_PROPERTY( "MeasureRFFilter",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Filter frequency for RF"  ) );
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
  RegisterProperty( RF32_GDT_PR_PORT_DSA5,						new UTL_GDT_PROPERTY( "Tone1DSA5",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Tone 1"  ) );
  RegisterProperty( RF32_GDT_PR_PORT_DSA6,						new UTL_GDT_PROPERTY( "Tone2DSA6",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for Tone 2"  ) );
  RegisterProperty( RF32_GDT_PR_IF_DSA,							new UTL_GDT_PROPERTY( "IfPathDSA",					GDT_PROPERTY_TYPE_FLOAT,	NULL,	false,	"DSA value for IF Path" ) );
  RegisterProperty( RF32_GDT_PR_LO_LOW_FREQ,					new UTL_GDT_PROPERTY( "LOLowFreq",					GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	false,	"Low LO Frequency if on" ) );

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
  RegisterProperty( RF_GDT_PR_PORTA_FREQUENCY,  		new UTL_GDT_PROPERTY( "PortAFrequency",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Port A Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_NUM,				new UTL_GDT_PROPERTY( "PortB",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port B numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_MODE,				new UTL_GDT_PROPERTY( "PortBMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port B Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_LEVEL,				new UTL_GDT_PROPERTY( "PortBLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port B Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTB_FREQUENCY,			new UTL_GDT_PROPERTY( "PortBFrequency",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Port B Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_NUM,				new UTL_GDT_PROPERTY( "PortC",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port C numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_MODE,				new UTL_GDT_PROPERTY( "PortCMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port C Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_LEVEL,				new UTL_GDT_PROPERTY( "PortCLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port C Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTC_FREQUENCY,			new UTL_GDT_PROPERTY( "PortCFrequency", 		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Port C Frequency"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_NUM,				new UTL_GDT_PROPERTY( "PortD",					GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port D numbering"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_MODE,				new UTL_GDT_PROPERTY( "PortDMode",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Port D Mode"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_LEVEL,				new UTL_GDT_PROPERTY( "PortDLevel",				GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Port D Level"  ) );
  RegisterProperty( RF_GDT_PR_PORTD_FREQUENCY,			new UTL_GDT_PROPERTY( "PortDFrequency",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Port D Frequency"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF PORT MODULE - GENERATORS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_GEN1_FREQ,			new UTL_GDT_PROPERTY( "Generator1Frequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Generator 1 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_LEVEL,			new UTL_GDT_PROPERTY( "Generator1Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 1 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM1,				new UTL_GDT_PROPERTY( "Generator1_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM2,				new UTL_GDT_PROPERTY( "Generator1_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM3,				new UTL_GDT_PROPERTY( "Generator1_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN1_PM4,				new UTL_GDT_PROPERTY( "Generator1_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 1 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_FREQ,			new UTL_GDT_PROPERTY( "Generator2Frequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Generator 2 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_LEVEL, 			new UTL_GDT_PROPERTY( "Generator2Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 2 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM1,				new UTL_GDT_PROPERTY( "Generator2_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM2,				new UTL_GDT_PROPERTY( "Generator2_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM3,				new UTL_GDT_PROPERTY( "Generator2_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN2_PM4,				new UTL_GDT_PROPERTY( "Generator2_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 2 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_FREQ,			new UTL_GDT_PROPERTY( "Generator3Frequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Generator 3 Frequency"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_LEVEL,			new UTL_GDT_PROPERTY( "Generator3Level",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Generator 3 Level"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM1,				new UTL_GDT_PROPERTY( "Generator3_PM1",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 first port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM2,				new UTL_GDT_PROPERTY( "Generator3_PM2",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 second port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM3,				new UTL_GDT_PROPERTY( "Generator3_PM3",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 third port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN3_PM4,				new UTL_GDT_PROPERTY( "Generator3_PM4",				GDT_PROPERTY_TYPE_ENUM,		NULL,	false,	"Generator 3 fourth port module connection"  ) );
  RegisterProperty( RF_GDT_PR_GEN4_FREQ,			new UTL_GDT_PROPERTY( "Generator4Frequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Generator 4 Frequency"  ) );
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
  // RF IF / DIGITIZER - SETUP
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEASURE_SETUP_NAMES,  new UTL_GDT_PROPERTY( "SetupNamesMeasure",  		GDT_PROPERTY_TYPE_ENUM,	NULL,	false,  "Name of Setup for Measure Pins"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_SETUP_MODE,	new UTL_GDT_PROPERTY( "SetupModeMeasure",			GDT_PROPERTY_TYPE_ENUM, NULL,	false,	"Mode for Setup for Measure Pins"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - PORT MODULE (IF)
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_IF_GAIN,			new UTL_GDT_PROPERTY( "MeasureIFGain",				GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"IF gain level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_IF_FILTER,		new UTL_GDT_PROPERTY( "MeasureIFFilter",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Filter frequency for Measure"  ) );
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
  RegisterProperty( RF_GDT_PR_DIGITIZER_CARRIER_FREQ,		new UTL_GDT_PROPERTY( "DigDdcCarrierFreq",		GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "Carrier frequency for digitizer down conversion" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_IF_FREQ,			new UTL_GDT_PROPERTY( "DigDdcIFFreq",			GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "IF frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_LO_FREQ,			new UTL_GDT_PROPERTY( "DigDdcLOFreq",			GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "LO frequency for digitizer" ) );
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
  RegisterProperty( RF_GDT_PR_DIGITIZER_FILTER_FREQ,		new UTL_GDT_PROPERTY( "DigitizerFilterFreq",	GDT_PROPERTY_TYPE_FLOAT,	  "Hz",	true,	  "Filter frequency for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_FILTER_TYPE,		new UTL_GDT_PROPERTY( "DigitizerFilterType",	GDT_PROPERTY_TYPE_STRING,	  NULL,	false,	  "Filter frequency type for digitizer" ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_CHANNEL,			new UTL_GDT_PROPERTY( "DigitizerChannel",		GDT_PROPERTY_TYPE_STRING,	  NULL,	false,    "Channel for digitizer"  ) );
  RegisterProperty( RF_GDT_PR_DIGITIZER_OVERRANGE,			new UTL_GDT_PROPERTY( "Digitizer Overrange",	GDT_PROPERTY_TYPE_BOOLEAN,	  NULL,	false,    "Digitizer overrange indicator"  ) );
  RegisterProperty( RF_GDT_PR_ENABLE_QUIET_MODE,			new UTL_GDT_PROPERTY( "Quiet Mode",				GDT_PROPERTY_TYPE_BOOLEAN,    NULL,	true,	  "Enable quiet mode"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - MEASURE SETTINGS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_MEAS_RESBW_USER_MODE,			new UTL_GDT_PROPERTY( "ResBWUserMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"ResBW or User Mode"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_MODE,					new UTL_GDT_PROPERTY( "MeasureMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FREQUENCY,				new UTL_GDT_PROPERTY( "MeasureFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_LEVEL,					new UTL_GDT_PROPERTY( "MeasureLevel",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	true,	"Level for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_AVERAGE_MODE,			new UTL_GDT_PROPERTY( "MeasureAverageMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Average Mode for Measure - shadows digitizer's mode"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_NUMBER_TO_AVERAGE,		new UTL_GDT_PROPERTY( "MeasureNumberAverages",  GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of samples to average for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SYNC_MODE,				new UTL_GDT_PROPERTY( "Sync Mode",  			GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Sync Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SYNC_DDC,				new UTL_GDT_PROPERTY( "Sync DDC  Measure",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"Sync DDC mode for measure" ) );
  RegisterProperty( RF_GDT_PR_MEAS_UTP_SYNC,				new UTL_GDT_PROPERTY( "UTP Sync  Measure",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	"UTP Sync mode for measure" ) );
  RegisterProperty( RF_GDT_PR_MEAS_DIG_MODE,				new UTL_GDT_PROPERTY( "MeasureDigMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Dig Mode for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_RESBW,					new UTL_GDT_PROPERTY( "ResBandWidth",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Resolution Bandwidth"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SAMPLE_POINTS,			new UTL_GDT_PROPERTY( "SamplePoints",			GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Sample points for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_SAMPLE_FREQUENCY,		new UTL_GDT_PROPERTY( "SampleFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"Sample frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_IF_FREQUENCY,			new UTL_GDT_PROPERTY( "IFFrequency",			GDT_PROPERTY_TYPE_FLOAT,	"Hz",	false,	"IF frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FOURIER_BIN,				new UTL_GDT_PROPERTY( "FourierBin",				GDT_PROPERTY_TYPE_UINT,		NULL,	false,	"Fourier bin for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_UTP,						new UTL_GDT_PROPERTY( "MeasureUTP",				GDT_PROPERTY_TYPE_FLOAT,	"s",	false,  "UTP for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_LO_OFFSET,				new UTL_GDT_PROPERTY( "LOOffset",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"LO Offset for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FILTER_TYPE,				new UTL_GDT_PROPERTY( "FilterType",				GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Filter type for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_FILTER_FREQUENCY,		new UTL_GDT_PROPERTY( "FilterFreq",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Filter frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_DIPLEXER_FREQUENCY,      new UTL_GDT_PROPERTY( "DiplexerFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Diplexer frequency for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_OCCUPIED_BW,				new UTL_GDT_PROPERTY( "OccupiedBW",				GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Occupied BW for Measure"  ) );
  RegisterProperty( RF_GDT_PR_MEAS_PERFORMANCE,				new UTL_GDT_PROPERTY( "DigitizerPerformance",	GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Measurement Performance - Linearity or SNR"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF IF / DIGITIZER - POWER / 1 PORT VECTOR
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  RegisterProperty( RF_GDT_PR_ONE_PORT_RESULT_TYPE, 	new UTL_GDT_PROPERTY( "MeasureResultType",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Result type for 1 port vector measurement"  ) );
  RegisterProperty( RF_GDT_PR_ONE_PORT_DATA_MODE,		new UTL_GDT_PROPERTY( "MeasureDataMode",			GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"Data mode for 1 port vector measurement"  ) );
  RegisterProperty( RF_GDT_PR_MEASURE_RESULT_RE,		new UTL_GDT_PROPERTY( "MeasureResultRe",			GDT_PROPERTY_TYPE_FLOAT,	"dB",	false,	"Measure result - Real or Magnitude"  ) );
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
  RegisterProperty( RF_GDT_PR_NOISE_FREQUENCY,			new UTL_GDT_PROPERTY( "MeasureNoiseFrequency",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Frequency for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_PINS,		new UTL_GDT_PROPERTY( "MeasureNoiseSourcePins",		GDT_PROPERTY_TYPE_STRING,	NULL,	true,	"Source Pins for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_DUT_GAIN,			new UTL_GDT_PROPERTY( "MeasureNoiseDUTGain",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"DUT Gain for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_NUM_AVERAGES,	  	new UTL_GDT_PROPERTY( "MeasureNoiseNumAverages",    GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Number of reading to average for noise measurement"  ) );
  RegisterProperty( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, 	new UTL_GDT_PROPERTY( "MeasureNoiseSourceFreq",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"Source Frequency for noise measurement"  ) );

  //RegisterProperty( RF_GDT_PR_AWG_TONE1_UP_CONV_CARRIER_I,	new UTL_GDT_PROPERTY( "Tone1AwgUpConvCarrier",		GDT_PROPERTY_TYPE_FLOAT,	"Hz",	true,	"AWG conversion carrier for Tone1 up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_I,		new UTL_GDT_PROPERTY( "Tone1AwgUpConvQMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"AWG conversion Qmode for Tone1 for up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE2_UP_CONV_CARRIER_I,	new UTL_GDT_PROPERTY( "Tone2AwgUpConvCarrier",		GDT_PROPERTY_TYPE_FLOAT,	NULL,	true,	"AWG conversion carrier for Tone2 up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_I,		new UTL_GDT_PROPERTY( "Tone2AwgUpConvQMode",		GDT_PROPERTY_TYPE_ENUM,		NULL,	true,	"AWG conversion Qmode for Tone2 for up conversion"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_OFFSET_I,		new UTL_GDT_PROPERTY( "WaveformIOffset",		GDT_PROPERTY_TYPE_UINT,		"dB",	true,	"Waveform offset for I"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_SAMPLES_I,		new UTL_GDT_PROPERTY( "WaveformISamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform samples for I"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_OFFSET_Q,		new UTL_GDT_PROPERTY( "WaveformQOffset",		GDT_PROPERTY_TYPE_UINT,		"dB",	true,	"Waveform offset for Q"  ) );
  //RegisterProperty( RF_GDT_PR_AWG_WAVEFORM_SAMPLES_Q,		new UTL_GDT_PROPERTY( "WaveformQSamples",		GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Waveform samples for Q"  ) );
  //RegisterProperty( RF_GDT_PR_MEAS_BIN,						new UTL_GDT_PROPERTY( "MeasureBin",					GDT_PROPERTY_TYPE_UINT,		NULL,	true,	"Bin for Measure"  ) );

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // RF NIGHTHAWK
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AWG Common
  RegisterProperty( RFNH_GDT_AWG1WAVEFORMNAME,         new UTL_GDT_PROPERTY("AWG1WaveformName",        GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG1WaveformName" ) );
  RegisterProperty( RFNH_GDT_AWG_COMMON_STATUS,        new UTL_GDT_PROPERTY("AWG_Common_Status",       GDT_PROPERTY_TYPE_STRING,     NULL,   false,   "AWG_Common_Status" ) );
  RegisterProperty( RFNH_GDT_AWG_COMMON_TRIGGER,       new UTL_GDT_PROPERTY("AWG_Common_Trigger",      GDT_PROPERTY_TYPE_STRING,     NULL,   true,   "AWG_Common_Trigger" ) );
  RegisterProperty( RFNH_GDT_AWG1SAMPLEMODE,           new UTL_GDT_PROPERTY("AWG1SampleMode",          GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG1SampleMode" ) );
  RegisterProperty( RFNH_GDT_AWGSAMPLERATE,            new UTL_GDT_PROPERTY("AwgSampleRate",           GDT_PROPERTY_TYPE_FLOAT,    "Hz",	true,   "AWG Sample Rate" ) );
  RegisterProperty( RFNH_GDT_AWGINTERPRATIOHW,         new UTL_GDT_PROPERTY("AwgInterpRatioHW",        GDT_PROPERTY_TYPE_UINT,	     NULL,	true,   "Hardware interp ratio" ) );
  RegisterProperty( RFNH_GDT_AWGINTERPRATIOSW,         new UTL_GDT_PROPERTY("AwgInterpRatioSW",        GDT_PROPERTY_TYPE_UINT,	     NULL,	true,   "Software interp ratio" ) );
  RegisterProperty( RFNH_GDT_LOOPCOUNT,                new UTL_GDT_PROPERTY("AWGLoopCount",            GDT_PROPERTY_TYPE_UINT,     NULL,   true,   "AWGLoopCount" ) );
  RegisterProperty( RFNH_GDT_AWGDACRATE,               new UTL_GDT_PROPERTY("AwgDACRate",              GDT_PROPERTY_TYPE_FLOAT,    "Hz",	true,   "AWG DAC Rate" ) );
 
  RegisterProperty( RFNH_GDT_MARKER_MODE,              new UTL_GDT_PROPERTY("Marker_Mode",             GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "Marker_Mode" ) );
  RegisterProperty( RFNH_GDT_MARKER1_LOCATION,         new UTL_GDT_PROPERTY("Marker1_Location",        GDT_PROPERTY_TYPE_ENUM,       NULL,   true,   "Marker1_Location" ) );
  RegisterProperty( RFNH_GDT_MARKER2_LOCATION,         new UTL_GDT_PROPERTY("Marker2_Location",        GDT_PROPERTY_TYPE_ENUM,       NULL,   true,   "Marker2_Location" ) );
  RegisterProperty( RFNH_GDT_MARKER3_LOCATION,         new UTL_GDT_PROPERTY("Marker3_Location",        GDT_PROPERTY_TYPE_ENUM,       NULL,   true,   "Marker3_Location" ) );
  RegisterProperty( RFNH_GDT_MARKER4_LOCATION,         new UTL_GDT_PROPERTY("Marker4_Location",        GDT_PROPERTY_TYPE_ENUM,       NULL,   true,   "Marker4_Location" ) );
  RegisterProperty( RFNH_GDT_MARKER1_ENABLE,           new UTL_GDT_PROPERTY("Marker1_Enable",          GDT_PROPERTY_TYPE_ENUM,         NULL,   true,   "T1WaveformINCOFreq" ) );
  RegisterProperty( RFNH_GDT_MARKER2_ENABLE,           new UTL_GDT_PROPERTY("Marker2_Enable",          GDT_PROPERTY_TYPE_ENUM,         NULL,   true,   "T1WaveformINCOFreq" ) );
  RegisterProperty( RFNH_GDT_MARKER3_ENABLE,           new UTL_GDT_PROPERTY("Marker3_Enable",          GDT_PROPERTY_TYPE_ENUM,         NULL,   true,   "T1WaveformINCOFreq" ) );
  RegisterProperty( RFNH_GDT_MARKER4_ENABLE,           new UTL_GDT_PROPERTY("Marker4_Enable",          GDT_PROPERTY_TYPE_ENUM,         NULL,   true,   "T1WaveformINCOFreq" ) );

  // AWG Chan1  -I-
//   RegisterProperty( RFNH_GDT_T1WAVEFORMIMAXVOLTAGE,    new UTL_GDT_PROPERTY("T1WaveformIMaxVoltage",   GDT_PROPERTY_TYPE_FLOAT,     "V",   true,   "I DAC Max Voltage" ) );
//   RegisterProperty( RFNH_GDT_T1WAVEFORMIMAXVOLTAGEC,   new UTL_GDT_PROPERTY("T1WaveformIMaxVoltageC",  GDT_PROPERTY_TYPE_FLOAT,     "V",   true,   "Aux I DAC Max Voltage" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMINCOFREQ,       new UTL_GDT_PROPERTY("T1WaveformINCOFreq",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "T1WaveformINCOFreq" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMINCOFREQC,      new UTL_GDT_PROPERTY("T1WaveformINCOFreqC",     GDT_PROPERTY_TYPE_FLOAT,    "Hz",   true,   "Aux I DAC NCO Freq" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMIANAGAIN,       new UTL_GDT_PROPERTY("T1WaveformIAnaGain",      GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformIAnaGain" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMIANAGAINC,      new UTL_GDT_PROPERTY("T1WaveformIAnaGainC",     GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformIAnaGainC" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMIDIGGAIN,       new UTL_GDT_PROPERTY("T1WaveformIDigGain",      GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformIDigGain" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMIDIGGAINC,      new UTL_GDT_PROPERTY("T1WaveformIDigGainC",     GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformIDigGainC" ) );
  RegisterProperty( RFNH_GDT_T1AWGDCOFFSETI,           new UTL_GDT_PROPERTY("T1AwgDCOffsetI",          GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "T1AwgDCOffsetI" ) );
  RegisterProperty( RFNH_GDT_AWG1OUTPUTSWITCH,         new UTL_GDT_PROPERTY("AWG1OutputSwitch",        GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG1OutputSwitch" ) );

  // AWG Chan2  -Q-
//   RegisterProperty( RFNH_GDT_T1WAVEFORMQMAXVOLTAGE,    new UTL_GDT_PROPERTY("T1WaveformQMaxVoltage",   GDT_PROPERTY_TYPE_FLOAT,     "V",   true,   "Q DAC Max Voltage" ) );
//   RegisterProperty( RFNH_GDT_T1WAVEFORMQMAXVOLTAGEC,   new UTL_GDT_PROPERTY("T1WaveformQMaxVoltageC",  GDT_PROPERTY_TYPE_FLOAT,     "V",   true,   "Aux Q DAC Max Voltage" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQNCOFREQ,       new UTL_GDT_PROPERTY("T1WaveformQNCOFreq",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "T1WaveformQNCOFreq" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQNCOFREQC,      new UTL_GDT_PROPERTY("T1WaveformQNCOFreqC",     GDT_PROPERTY_TYPE_FLOAT,    "Hz",   true,   "Aux Q DAC NCO Freq" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQANAGAIN,       new UTL_GDT_PROPERTY("T1WaveformQAnaGain",      GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformQAnaGain" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQANAGAINC,      new UTL_GDT_PROPERTY("T1WaveformQAnaGainC",     GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformQAnaGainC" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQDIGGAIN,       new UTL_GDT_PROPERTY("T1WaveformQDigGain",      GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformQDigGain" ) );
  RegisterProperty( RFNH_GDT_T1WAVEFORMQDIGGAINC,      new UTL_GDT_PROPERTY("T1WaveformQDigGainC",     GDT_PROPERTY_TYPE_FLOAT,    "dB",   true,   "T1WaveformQDigGainC" ) );
  RegisterProperty( RFNH_GDT_T1AWGDCOFFSETQ,           new UTL_GDT_PROPERTY("T1AwgDCOffsetQ",          GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "Tone1AwgCMOffsetQ" ) );
  RegisterProperty( RFNH_GDT_AWG2OUTPUTSWITCH,         new UTL_GDT_PROPERTY("AWG2OutputSwitch",        GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG2OutputSwitch" ) );

  // Baseband
  RegisterProperty( RFNH_GDT_AWG1BASEBANDOUTPUT,       new UTL_GDT_PROPERTY("AWG1BasebandOutput",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG1BasebandOutput" ) );
  RegisterProperty( RFNH_GDT_AWG2BASEBANDOUTPUT,       new UTL_GDT_PROPERTY("AWG2BasebandOutput",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "AWG2BasebandOutput" ) );
  RegisterProperty( RFNH_GDT_AWG1DUTZ,                 new UTL_GDT_PROPERTY("AWG1DutZ",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "T1WaveformINCOFreq" ) );
  RegisterProperty( RFNH_GDT_AWG2DUTZ,                 new UTL_GDT_PROPERTY("AWG2DutZ",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "T1WaveformINCOFreq" ) );

  // RF Setup
  RegisterProperty( RFNH_GDT_SETUPGENMODESOURCE,       new UTL_GDT_PROPERTY("RFNH_GenMode",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH_GenMode" ) );
  // RegisterProperty( RFNH_GDT_SOURCEPATHMODE,           new UTL_GDT_PROPERTY("SourcePathMode",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "SourcePathMode" ) );
  RegisterProperty( RFNH_GDT_MODULATIONENABLE,         new UTL_GDT_PROPERTY("ModulationEnable",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "ModulationEnable" ) );


  RegisterProperty( RFNH_GDT_NHLOFREQUENCY,            new UTL_GDT_PROPERTY("NHLOFrequency",      GDT_PROPERTY_TYPE_FLOAT,     "Hz",   true,   "NH Source LO Frequency" ) );
  RegisterProperty( RFNH_GDT_AWGGENFILTER1,            new UTL_GDT_PROPERTY("AWGGenFilter1",      GDT_PROPERTY_TYPE_STRING,     NULL,   false,   "AWGGenFilter1" ) );
  RegisterProperty( RFNH_GDT_RFNH_LP_FILTER,           new UTL_GDT_PROPERTY("RFNH_LP_Filter",      GDT_PROPERTY_TYPE_STRING,     "Hz",   false,   "LP Filter" ) );
  RegisterProperty( RFNH_GDT_RFNH_ATTEN1,              new UTL_GDT_PROPERTY("RFNH_Atten1",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   false,   "RFNH_Atten1" ) );
  RegisterProperty( RFNH_GDT_RFNH_ATTEN2,              new UTL_GDT_PROPERTY("RFNH_Atten2",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   false,   "RFNH_Atten2" ) );
  RegisterProperty( RFNH_GDT_RFNHGAIN1,                new UTL_GDT_PROPERTY("RFNHGain1",      GDT_PROPERTY_TYPE_STRING,     "dB",   false,   "RFNHGain1" ) );
  RegisterProperty( RFNH_GDT_RFNHGAIN2,                new UTL_GDT_PROPERTY("RFNHGain2",      GDT_PROPERTY_TYPE_STRING,     "dB",   false,   "RFNHGain2" ) );

  RegisterProperty( RFNH_GDT_DSA3_4VAL,                new UTL_GDT_PROPERTY("DSA3_4Val",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "DSA3_4Val" ) );
  RegisterProperty( RFNH_GDT_DSA3_3VAL,                new UTL_GDT_PROPERTY("DSA3_3Val",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "DSA3_3Val" ) );
  RegisterProperty( RFNH_GDT_DSA3_2VAL,                new UTL_GDT_PROPERTY("DSA3_2Val",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "DSA3_2Val" ) );
  RegisterProperty( RFNH_GDT_DSA3_1VAL,                new UTL_GDT_PROPERTY("DSA3_1Val",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "DSA3_1Val" ) );

  RegisterProperty( RFNH_GDT_RFNH4OUTPUTNAME,          new UTL_GDT_PROPERTY("RFNH4OutputName",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH4OutputName" ) );
  RegisterProperty( RFNH_GDT_RFNH3OUTPUTNAME,          new UTL_GDT_PROPERTY("RFNH3OutputName",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH3OutputName" ) );
  RegisterProperty( RFNH_GDT_RFNH2OUTPUTNAME,          new UTL_GDT_PROPERTY("RFNH2OutputName",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH2OutputName" ) );
  RegisterProperty( RFNH_GDT_RFNH1OUTPUTNAME,          new UTL_GDT_PROPERTY("RFNH1OutputName",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH1OutputName" ) );

  RegisterProperty( RFNH_GDT_RFNH4LOADBOARDLOSS,       new UTL_GDT_PROPERTY("RFNH4LoadboardLoss",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "Dut Board Loss 4" ) );
  RegisterProperty( RFNH_GDT_RFNH3LOADBOARDLOSS,       new UTL_GDT_PROPERTY("RFNH3LoadboardLoss",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "Dut Board Loss 3" ) );
  RegisterProperty( RFNH_GDT_RFNH2LOADBOARDLOSS,       new UTL_GDT_PROPERTY("RFNH2LoadboardLoss",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "Dut Board Loss 2" ) );
  RegisterProperty( RFNH_GDT_RFNH1LOADBOARDLOSS,       new UTL_GDT_PROPERTY("RFNH1LoadboardLoss",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "Dut Board Loss 1" ) );

  RegisterProperty( RFNH_GDT_SOURCEFREQUENCY,          new UTL_GDT_PROPERTY("SourceFrequency",      GDT_PROPERTY_TYPE_FLOAT,     "Hz",   true,   "SourceFrequency" ) );

  RegisterProperty( RFNH_GDT_RFNH4OUTPUTLEVEL,         new UTL_GDT_PROPERTY("RFNH4OutputLevel",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "RFNH4OutputLevel" ) );
  RegisterProperty( RFNH_GDT_RFNH3OUTPUTLEVEL,         new UTL_GDT_PROPERTY("RFNH3OutputLevel",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "RFNH3OutputLevel" ) );
  RegisterProperty( RFNH_GDT_RFNH2OUTPUTLEVEL,         new UTL_GDT_PROPERTY("RFNH2OutputLevel",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "RFNH2OutputLevel" ) );
  RegisterProperty( RFNH_GDT_RFNH1OUTPUTLEVEL,         new UTL_GDT_PROPERTY("RFNH1OutputLevel",      GDT_PROPERTY_TYPE_FLOAT,     "dB",   true,   "RFNH1OutputLevel" ) );

  RegisterProperty( RFNH_GDT_RFNH4OUTPUTSTATE,         new UTL_GDT_PROPERTY("RFNH4OutputState",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH4OutputState" ) );
  RegisterProperty( RFNH_GDT_RFNH3OUTPUTSTATE,         new UTL_GDT_PROPERTY("RFNH3OutputState",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH3OutputState" ) );
  RegisterProperty( RFNH_GDT_RFNH2OUTPUTSTATE,         new UTL_GDT_PROPERTY("RFNH2OutputState",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH2OutputState" ) );
  RegisterProperty( RFNH_GDT_RFNH1OUTPUTSTATE,         new UTL_GDT_PROPERTY("RFNH1OutputState",      GDT_PROPERTY_TYPE_ENUM,     NULL,   true,   "RFNH1OutputState" ) );

  // Create and register an operation. Again, the ID is passed to the constructor.
	RegisterOperation( RF_GDT_OP_INITIALIZE,					new UTL_GDT_OPERATION ( "Initialize RF" ) );
	RegisterOperation( RF_GDT_OP_TERMINATE,						new UTL_GDT_OPERATION ( "Terminate This Pin" ) );

	//	tone A
	//
	RegisterOperation( RF_GDT_OP_SELECT_SEQ_WFRM_A,				new UTL_GDT_OPERATION ( "Select Waveform A" ) );
	RegisterOperation( RF_GDT_OP_PREPARE_A,						new UTL_GDT_OPERATION ( "Prepare A" ) );
	RegisterOperation( RF_GDT_OP_START_IMMEDIATE_A,				new UTL_GDT_OPERATION ( "Start AWG A" ) );
	//	RegisterOperation( RF_GDT_OP_START_SYNC_A,					new UTL_GDT_OPERATION ( "Start with Sync A" ) );
	RegisterOperation( RF_GDT_OP_STOP_AWG_A,					new UTL_GDT_OPERATION ( "Stop AWG A" ) );

	//	tone B
	//
	RegisterOperation( RF_GDT_OP_SELECT_SEQ_WFRM_B,				new UTL_GDT_OPERATION ( "Select Waveform B" ) );
	RegisterOperation( RF_GDT_OP_PREPARE_B,						new UTL_GDT_OPERATION ( "Prepare B" ) );
	RegisterOperation( RF_GDT_OP_START_IMMEDIATE_B,				new UTL_GDT_OPERATION ( "Start AWG B" ) );
	//	RegisterOperation( RF_GDT_OP_START_SYNC_B,					new UTL_GDT_OPERATION ( "Start with Sync B" ) );
	RegisterOperation( RF_GDT_OP_STOP_AWG_B,					new UTL_GDT_OPERATION ( "Stop AWG B" ) );

	//	digitizer
	//
	RegisterOperation( RF_GDT_OP_READ_POWER,					new UTL_GDT_OPERATION ( "Read Power" ) );
	RegisterOperation( RF_GDT_OP_READ_ONE_PORT_VECTOR,			new UTL_GDT_OPERATION ( "Read 1 Port Vector" ) );
	RegisterOperation( RF_GDT_OP_NOISE_TERMINATION,				new UTL_GDT_OPERATION ( "Termination" ) );
	RegisterOperation( RF_GDT_OP_NOISE_Y_FACTOR,				new UTL_GDT_OPERATION ( "Y Factor" ) );

#if 0
	RegisterOperation( RF_GDT_OP_GPIB_SEND_A,					new UTL_GDT_OPERATION ( "Send A" ) );
	RegisterOperation( RF_GDT_OP_GPIB_SEND_B,					new UTL_GDT_OPERATION ( "Send B" ) );
#endif

	InitializeSpecific();		//	defined by each physical driver GDT instrument

	return 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_GDT_Instrument::InitializeSpecific() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void UTL_RFNH_GDT_Instrument::InitializeSpecific( void )
    {	
    ResourceManager = UTL_RESOURCE_MANAGER::instance();
    
    printf("Initialize Specific value of RFNH_GDT_AWG1SAMPLEMODE is %d\n ", RFNH_GDT_AWG1SAMPLEMODE);  
    printf("Initialize Specific value of RFNH_GDT_PR_TONE1_AWG_WAVEFORM_QMODE is %d\n ", RF_GDT_PR_TONE1_AWG_WAVEFORM_QMODE);

    // register all the GDT panels for the hardware type
    //
    RegisterPanel( RFNH_NAME, 0,        new UTL_GDT_PANEL( "RF Subsystem",      "RFNH_SubSystem.xml",       "RF Sub",             GetHardwareType() ) ); 
    RegisterPanel( RFNH_NAME, 1,	new UTL_GDT_PANEL( "IF / Dig",		"RFNH_Digitizer.xml",  "RF Digitizer",  GetHardwareType() ) ); 
//     RegisterPanel( RFNH_NAME, 2,	new UTL_GDT_PANEL( "Source A", 		"RFNH_toneA.xml",         "RF Tone 1", 			GetHardwareType() ) ); 
//     RegisterPanel( RFNH_NAME, 3,	new UTL_GDT_PANEL( "Source B",		"RFNH_toneB.xml",         "RF Tone 2", 			GetHardwareType() ) ); 
//     RegisterPanel( RFNH_NAME, 4,	new UTL_GDT_PANEL( "Port Module",	"RFNH_port_module.xml",   "RF Port Module", 	GetHardwareType() ) ); 
//     RegisterPanel( RFNH_NAME, 5,	new UTL_GDT_PANEL( "IF / Dig",		"RFNH_if_digitizer.xml",  "RF IF / Digitizer",  GetHardwareType() ) ); 

    // register all possible enum values for this physical GDT instrument
    // setup mode
    const char* setup_mode[] = { "RF_SOURCE_CW", 
                                 "RF_SOURCE_2TONE", 
                                 "RF_SOURCE_MOD", 
                                 "RF_SOURCE_2TONE_MOD", 
                                 "RF_SOURCE_2TONE_CW_MOD", 
                                 "RF_SOURCE_NOISE", 
                                 "RF_SOURCE_AWG_RESERVED", 
                                 "RF_MEASURE", 
                                 "RF_MEASURE_VECTOR", 
                                 "RF_MEASURE_DIG_RESERVED" };

    LoadEnumsChar( RF_GDT_PR_SOURCE_SETUP_MODE,  6, setup_mode );
    LoadEnumsChar( RF_GDT_PR_MEASURE_SETUP_MODE, 2, setup_mode + 7 );

	// resource mode
	//
	const char* resource_mode[] = { "RF_GEN_PER_PORT", "RF_GEN_SPLIT", "RF_GEN_PER_PORT_LOCKED", "RF_GEN_SPLIT_LOCKED" };
	LoadEnumsChar( RF_GDT_PR_SOURCE_SETUP_GEN_MODE, 4, resource_mode );

#if 0
	// noise source state
	//
	const char* noise[] = { "ON", "OFF" };
	LoadEnumsChar( RF_GDT_PR_CONNECT_NOISE_SOURCE, 2, noise );
#endif

#if 0
	//	port mode
	//
	StringS1D 	portMode( 6 ) ;
	portMode[ 0 ] = "RF_MAX_ATTEN";
	portMode[ 1 ] = "RF_MIN_ATTEN";
	portMode[ 2 ] = "RF_THRU";
	portMode[ 3 ] = "RF_LOW_GAIN";
	portMode[ 4 ] = "RF_MID_GAIN";
	portMode[ 5 ] = "RF_MIN_ATTEN";
	LoadEnums( RF_GDT_PR_MEAS_PORT_MODE, portMode );
#endif

	//	RFNH4 Output
	//
	StringS1D 	RFNH4Output( 9 ) ;
	RFNH4Output[ 0 ] = "RFNH4";
	RFNH4Output[ 1 ] = "RFNHCPE401";
	RFNH4Output[ 2 ] = "RFNHCPE402";
	RFNH4Output[ 3 ] = "RFNHCPE403";
	RFNH4Output[ 4 ] = "RFNHCPE404";
	RFNH4Output[ 5 ] = "RFNHCPE405";
	RFNH4Output[ 6 ] = "RFNHCPE406";
	RFNH4Output[ 7 ] = "RFNHCPE407";
	RFNH4Output[ 8 ] = "RFNHCPE408";
	LoadEnums( RFNH_GDT_RFNH4OUTPUTNAME, RFNH4Output );

	//	RFNH3 Output
	//
	StringS1D 	RFNH3Output( 9 ) ;
	RFNH3Output[ 0 ] = "RFNH3";
	RFNH3Output[ 1 ] = "RFNHCPE301";
	RFNH3Output[ 2 ] = "RFNHCPE302";
	RFNH3Output[ 3 ] = "RFNHCPE303";
	RFNH3Output[ 4 ] = "RFNHCPE304";
	RFNH3Output[ 5 ] = "RFNHCPE305";
	RFNH3Output[ 6 ] = "RFNHCPE306";
	RFNH3Output[ 7 ] = "RFNHCPE307";
	RFNH3Output[ 8 ] = "RFNHCPE308";
	LoadEnums( RFNH_GDT_RFNH3OUTPUTNAME, RFNH3Output );

	//	RFNH2 Output
	//
	StringS1D 	RFNH2Output( 9 ) ;
	RFNH2Output[ 0 ] = "RFNH2";
	RFNH2Output[ 1 ] = "RFNHCPE201";
	RFNH2Output[ 2 ] = "RFNHCPE202";
	RFNH2Output[ 3 ] = "RFNHCPE203";
	RFNH2Output[ 4 ] = "RFNHCPE204";
	RFNH2Output[ 5 ] = "RFNHCPE205";
	RFNH2Output[ 6 ] = "RFNHCPE206";
	RFNH2Output[ 7 ] = "RFNHCPE207";
	RFNH2Output[ 8 ] = "RFNHCPE208";
	LoadEnums( RFNH_GDT_RFNH2OUTPUTNAME, RFNH2Output );

	//	RFNH1 Output
	//
	StringS1D 	RFNH1Output( 9 ) ;
	RFNH1Output[ 0 ] = "RFNH1";
	RFNH1Output[ 1 ] = "RFNHCPE101";
	RFNH1Output[ 2 ] = "RFNHCPE102";
	RFNH1Output[ 3 ] = "RFNHCPE103";
	RFNH1Output[ 4 ] = "RFNHCPE104";
	RFNH1Output[ 5 ] = "RFNHCPE105";
	RFNH1Output[ 6 ] = "RFNHCPE106";
	RFNH1Output[ 7 ] = "RFNHCPE107";
	RFNH1Output[ 8 ] = "RFNHCPE108";
	LoadEnums( RFNH_GDT_RFNH1OUTPUTNAME, RFNH1Output );


	//	path mode
	//
	StringS1D 	pathMode( 3 ) ;
	pathMode[ 0 ] = "RF_PATH_NORMAL";
	pathMode[ 1 ] = "RF_PATH_LOCKED";
	LoadEnums( RF_GDT_PR_SOURCE_PATH_MODE, pathMode );
	LoadEnums( RF_GDT_PR_MEASURE_PATH_MODE, pathMode );

	//	measure mode
	//
	StringS1D 	measureMode( 3 ) ;
	measureMode[ 0 ] = "RF_SCALAR";
	measureMode[ 1 ] = "RF_INCIDENT";
	measureMode[ 2 ] = "RF_REFLECTED";
	LoadEnums( RF_GDT_PR_MEAS_MODE, measureMode );

	//	dig mode
	//
	StringS1D 	digMode( 3 ) ;
	digMode[ 0 ] = "RF_DIG_NORMAL";
	digMode[ 1 ] = "RF_DIG_UNDER_SAMPLE";
	digMode[ 2 ] = "RF_DIG_DOWN_CONVERSION";
	LoadEnums( RF_GDT_PR_MEAS_DIG_MODE, digMode );

	//	dig precision
	//
	StringS1D 	digPrecision( 2 ) ;
	digPrecision[ 0 ] = "RF_DIG_LOW_PRECISION";
	digPrecision[ 1 ] = "RF_DIG_HIGH_PRECISION";
	LoadEnums( RF_GDT_PR_DIGITIZER_PRECISION, digPrecision );

	//	one port vector result type
	//
	StringS1D 	resultType( 6 ) ;
	resultType[ 0 ] = "RF_VECTOR_CARTESIAN";
	resultType[ 1 ] = "RF_VECTOR_LOG_POLAR";
	resultType[ 2 ] = "RF_VECTOR_POLAR";
	resultType[ 3 ] = "RF_VECTOR_VSWR";
	resultType[ 4 ] = "RF_VECTOR_RETURN_LOSS";
	resultType[ 5 ] = "RF_VECTOR_RAW";
	LoadEnums( RF_GDT_PR_ONE_PORT_RESULT_TYPE, resultType );

	//	one port vector data mode
	//
	StringS1D 	dataMode( 2 ) ;
	dataMode[ 0 ] = "RF_DATA_CALIBRATED";
	dataMode[ 1 ] = "RF_DATA_RAW";
	LoadEnum( RF_GDT_PR_ONE_PORT_DATA_MODE, 0, dataMode[ 0 ], RF_DATA_CALIBRATED );
	LoadEnum( RF_GDT_PR_ONE_PORT_DATA_MODE, 1, dataMode[ 1 ], RF_DATA_RAW 		 );

	//	measure averages mode
	//
	StringS1D 	measAveMode( 2 ) ;
	measAveMode[ 0 ] = "RF_AVERAGE_UTP";
	measAveMode[ 1 ] = "RF_AVERAGE_POWER";
	LoadEnums( RF_GDT_PR_MEAS_AVERAGE_MODE, measAveMode );

	//	measure filter
	//
	StringS1D 	measFilter( 3 ) ;
	measFilter[ 0 ] = "RF_FILTER_BAND_PASS";
	measFilter[ 1 ] = "RF_FILTER_LOW_PASS";
	measFilter[ 2 ] = "RF_FILTER_NONE";
	LoadEnums( RF_GDT_PR_MEAS_FILTER_TYPE, measFilter );

	//	frequency type
	//
	StringS1D 	frequencyType( 2 ) ;
	frequencyType[ 0 ] = "RF_IF_FREQUENCY";
	frequencyType[ 1 ] = "RF_LO_FREQUENCY";
	LoadEnums( RF_GDT_PR_DIGITIZER_SELECT_IF_OR_LO, frequencyType );

	//	modulation mode
	//
	StringS1D 	modulationMode( 3 ) ;
	modulationMode[ 0 ] = "RF_MODULATION_I";
	modulationMode[ 1 ] = "RF_MODULATION_Q";
	modulationMode[ 2 ] = "RF_MODULATION_I_Q";
	LoadEnums( RF_GDT_PR_TONE1_AWG_MODULATION_MODE, modulationMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_MODULATION_MODE, modulationMode );

	StringS1D 	awgConnectMode( 4 ) ;
	awgConnectMode[ 0 ] = "RF_MODULATION_I";
	awgConnectMode[ 1 ] = "RF_MODULATION_Q";
	awgConnectMode[ 2 ] = "RF_MODULATION_I_Q";
	awgConnectMode[ 3 ] = "DISCONNECTED";
	LoadEnums( RF_GDT_PR_TONE1_AWG_CONNECT_MODE, awgConnectMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_CONNECT_MODE, awgConnectMode );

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

	//	sampling mode
	//
	StringS1D 	samplingMode( 3 ) ;
	samplingMode[ 0 ] = "RF_SAMPLING_AUTO";
	samplingMode[ 1 ] = "RF_MINMUM_INTERPOLATION";
	samplingMode[ 2 ] = "RF_ZERO_ORDER_HOLD";
	LoadEnums( RFNH_GDT_AWG1SAMPLEMODE, samplingMode );
	LoadEnums( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_I, samplingMode );
	LoadEnums( RF_GDT_PR_TONE1_AWG_WAVEFORM_SAMPLE_MODE_Q, samplingMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_I, samplingMode );
	LoadEnums( RF_GDT_PR_TONE2_AWG_WAVEFORM_SAMPLE_MODE_Q, samplingMode );


	//	measure type
	//
	StringS1D 	measureType( 2 ) ;
	measureType[ 0 ] = "RESBW";
	measureType[ 1 ] = "USER";
	LoadEnums( RF_GDT_PR_MEAS_RESBW_USER_MODE, measureType );

	//	Output State
	//
	StringS1D 	OutputState( 4 ) ;
	OutputState[ 0 ] = "SOURCE_ON";	
	OutputState[ 1 ] = "SOURCE_OFF";
	OutputState[ 2 ] = "TERMINATED";
	OutputState[ 3 ] = "MEASURE";
	LoadEnums( RFNH_GDT_RFNH1OUTPUTSTATE, OutputState );
	LoadEnums( RFNH_GDT_RFNH2OUTPUTSTATE, OutputState );
	LoadEnums( RFNH_GDT_RFNH3OUTPUTSTATE, OutputState );
	LoadEnums( RFNH_GDT_RFNH4OUTPUTSTATE, OutputState );

	//	Generator Mode
	//
	StringS1D 	GenMode( 2 ) ;
	GenMode[ 0 ] = "Quiet Mode";	
	GenMode[ 1 ] = "Generator On";
	LoadEnums( RFNH_GDT_SETUPGENMODESOURCE, GenMode );

	//	Trigger Mode
	//
	StringS1D  TriggerMode( 12 ) ;
        TriggerMode[ 0 ] = "DSP_TRIGGER_START";
        TriggerMode[ 1 ] = "DSP_TRIGGER_STEP";
        TriggerMode[ 2 ] = "DSP_TRIGGER_STOP";
        TriggerMode[ 3 ] = "DSP_TRIGGER_GATE";
        TriggerMode[ 4 ] = "DSP_TRIGGER_NEXT";
        TriggerMode[ 5 ] = "DSP_TRIGGER_MARKER_1";
        TriggerMode[ 6 ] = "DSP_TRIGGER_MARKER_2";
	TriggerMode[ 7 ] = "DSP_TRIGGER_LOOP";
        TriggerMode[ 8 ] = "DSP_TRIGGER_ENVELOPE_DETECTOR";
        TriggerMode[ 9 ] = "DSP_TRIGGER_START_TOGETHER";
        TriggerMode[ 10 ] = "DSP_TRIGGER_AWG_START";
        TriggerMode[ 11 ] = "DSP_TRIGGER_NONE";
        LoadEnums( RFNH_GDT_AWG_COMMON_TRIGGER, TriggerMode );

	//	Sample Mode
	//
	StringS1D  SampleMode( 5 ) ;
        SampleMode[ 0 ] = "DSP_CLOCK_MODE_OFF";
        SampleMode[ 1 ] = "DSP_CLOCK_MODE_SINE";
        SampleMode[ 2 ] = "DSP_CLOCK_MODE_SQUARE";
        SampleMode[ 3 ] = "DSP_CLOCK_MODE_LOW_SAMPLE";
        SampleMode[ 4 ] = "DSP_CLOCK_MODE_EXTENDED";
        LoadEnums( RFNH_GDT_AWG1SAMPLEMODE, SampleMode );



#if 0
	//	noise measure type
	//
	StringS1D 	noiseMeasureType( 3 ) ;
	noiseMeasureType[ 0 ] = "RF_NOISE_FIGURE";
	noiseMeasureType[ 1 ] = "RF_NOISE_FACTOR";
	noiseMeasureType[ 2 ] = "RF_NOISE_GAIN";
	LoadEnums( RF_GDT_PR_NOISE_RESULT_TYPE, noiseMeasureType );
#endif

#if 0
	//	up carrier qmode
	//
	StringS1D 	upCarrierQmode( 2 ) ;
	upCarrierQmode[ 0 ] = "DSP_Q_NORMAL";
	upCarrierQmode[ 1 ] = "DSP_Q_INVERTED";
	LoadEnums( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_I, upCarrierQmode );
	LoadEnums( RF_GDT_PR_AWG_TONE1_UP_CONV_QMODE_Q, upCarrierQmode );
	LoadEnums( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_I, upCarrierQmode );
	LoadEnums( RF_GDT_PR_AWG_TONE2_UP_CONV_QMODE_Q, upCarrierQmode );

	//	decimation ratio
	//
	StringS1D 	decimationRatio( 4 ) ;
	decimationRatio[ 0 ] = "X2";
	decimationRatio[ 1 ] = "X4";
	decimationRatio[ 2 ] = "X8";
	decimationRatio[ 3 ] = "X16";
	LoadEnums( RF_GDT_PR_DIGITIZER_DECIMATION_RATIO, decimationRatio );
#endif

	//	resource (port) numbering
	//
	StringS1D 	resourceNum( 8 ) ;
	resourceNum[ 0 ] = "RFNH_1";
	resourceNum[ 1 ] = "RFNH_2";
	resourceNum[ 2 ] = "RFNH_3";
	resourceNum[ 3 ] = "RFNH_4";
	resourceNum[ 4 ] = "RFNH_5";
	resourceNum[ 5 ] = "RFNH_6";
	resourceNum[ 6 ] = "RFNH_7";
	resourceNum[ 7 ] = "RFNH_8";
	LoadEnums( RF_GDT_PR_PORTA_NUM, resourceNum );

	resourceNum[ 0 ] = "RFNH_9";
	resourceNum[ 1 ] = "RFNH_10";
	resourceNum[ 2 ] = "RFNH_11";
	resourceNum[ 3 ] = "RFNH_12";
	resourceNum[ 4 ] = "RFNH_13";
	resourceNum[ 5 ] = "RFNH_14";
	resourceNum[ 6 ] = "RFNH_15";
	resourceNum[ 7 ] = "RFNH_16";
	LoadEnums( RF_GDT_PR_PORTB_NUM, resourceNum );

	resourceNum[ 0 ] = "RFNH_17";
	resourceNum[ 1 ] = "RFNH_18";
	resourceNum[ 2 ] = "RFNH_19";
	resourceNum[ 3 ] = "RFNH_20";
	resourceNum[ 4 ] = "RFNH_21";
	resourceNum[ 5 ] = "RFNH_22";
	resourceNum[ 6 ] = "RFNH_23";
	resourceNum[ 7 ] = "RFNH_24";
	LoadEnums( RF_GDT_PR_PORTC_NUM, resourceNum );

	resourceNum[ 0 ] = "RFNH_25";
	resourceNum[ 1 ] = "RFNH_26";
	resourceNum[ 2 ] = "RFNH_27";
	resourceNum[ 3 ] = "RFNH_28";
	resourceNum[ 4 ] = "RFNH_29";
	resourceNum[ 5 ] = "RFNH_30";
	resourceNum[ 6 ] = "RFNH_31";
	resourceNum[ 7 ] = "RFNH_32";
	LoadEnums( RF_GDT_PR_PORTD_NUM, resourceNum );

	resourceNum.Resize( 33 );
	char		tempString[ 16 ];
	resourceNum[ 0 ] = "  ---";

	for ( int idx = 0; idx < 32; idx ++ )
	{
		sprintf( tempString, "RFNH_%d", idx + 1 );
		resourceNum[ idx + 1 ] = tempString;
	}
	LoadEnums( RF_GDT_PR_GEN1_PM1, resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM2, resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM3, resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM4, resourceNum );

	LoadEnums( RF_GDT_PR_GEN2_PM1, resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM2, resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM3, resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM4, resourceNum );

	LoadEnums( RF_GDT_PR_GEN3_PM1, resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM2, resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM3, resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM4, resourceNum );

	LoadEnums( RF_GDT_PR_GEN4_PM1, resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM2, resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM3, resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM4, resourceNum );
/*
	LoadEnums( RF_GDT_PR_LO_GEN_PM1, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM2, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM3, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM4, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM5, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM6, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM7, resourceNum );
	LoadEnums( RF_GDT_PR_LO_GEN_PM8, resourceNum );
*/
	//	initialize enums that are to be dynamic
	//
	StringS1D	defaultStr( 1, "     --------" );

	LoadEnums( RF_GDT_PR_SOURCE_SETUP_NAMES,	defaultStr );
	LoadEnums( RF_GDT_PR_MEASURE_SETUP_NAMES,	defaultStr );
	LoadEnums( RF_GDT_PR_TONE1_AWG_WAVEFORMS,	defaultStr );
	LoadEnums( RF_GDT_PR_TONE2_AWG_WAVEFORMS,	defaultStr );
	LoadEnums( RF_GDT_PR_TONE1_WAVELET_I_WAVEFORM_NAME, defaultStr );
	LoadEnums( RF_GDT_PR_TONE1_WAVELET_Q_WAVEFORM_NAME, defaultStr );
	LoadEnums( RF_GDT_PR_TONE2_WAVELET_I_WAVEFORM_NAME, defaultStr );
	LoadEnums( RF_GDT_PR_TONE2_WAVELET_Q_WAVEFORM_NAME, defaultStr );


}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_GDT_Instrument::GetProperties() 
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
void UTL_RFNH_GDT_Instrument::GetProperties (const PinML& pins)
    {
    // Read the data from the driver and pass it to GDT only for the 
    // properties that are valid for the current XML/HW type:
    //
    
    // Pin site loops are necessary if a GUI property needs to be modified 
    // specifically based on M1D data read from the instrument. This can be 
    // graying/ungraying out, recalculation, coloring, etc.
    //
    
    //#if 0
    printf( "\n *****     Calling RFNH GDT GetProperties() :  Pins = " );
    pins.Print();
    //#endif
    
#if 0
    static int waitHere = 1;
    while ( waitHere )
	{
        sleep( 5 );
	}
#endif

    cout.setf(ios::fixed, ios::floatfield);
    cout.setf(ios::showpoint);
    
#if 0
    // check if all properties exist
    //
    dcout << "\n*************** Number of Properties " << NUM_RF_GDT_PROPERTIES << "++++++++++++++++++++++++++++++++++++++++++" <<endl;
    for (short property_id = 0 ; property_id <  NUM_RF_GDT_PROPERTIES; property_id++)
        {
        if ( PropertyExists( property_id ) )
            {
            dcout << "PROPERTY " << property_id << " " << (EnumS<RF_GDT_PR>(property_id)).GetText() << endl;
            }
        else
            {
            dcout << "PROPERTY " << property_id << "  : ### NOT FOUND ####" << endl;
            }
        }
    
    dcout << "First NH Property is RFNH_GDT_AWG1WAVEFORMNAME [" << RFNH_GDT_AWG1WAVEFORMNAME << "] " << endl;
#endif
    
    
    // get list of available setups and current setup
    //
    StringS1D		setups		= UTL_RF::GetSetups();
    int				numSetups 	= setups.GetSize();
    int				npins 		= pins.GetNumPins();
    StringS			setup	 ( UTL_VOID );
    RFSetupModeS1D	setupMode( npins );

    if ( numSetups > 0 )
	{
        setup = UTL_RF::GetCurrentSetup(RF_SETUP_SRC); // FIX
        if ( setup != UTL_VOID ) 
            {
            for (short index = 0 ; index < npins ; index++)
                {
								int mode;
                if ( mode = RFSetupManager->SelectPin( pins[ index ], RF_SETUP_SOURCE, false ) )
                    {
                    setupMode[ index ] = RFSetupManager->GetSetupMode(mode);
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
    
    StringS1D	setupStr( npins );
    if ( setup != UTL_VOID )
	{
        for ( int pin_index = 0; pin_index < npins; pin_index++ )
            {
            bool	  foundSource = false;
            RFSetupModeS  locSetup    = setupMode[ pin_index ];
            
            setupStr[ pin_index ] = locSetup.GetText();
            int spot = setupStr[ pin_index ].Find( "::" );
            if ( spot > 0 )
                {
                setupStr[ pin_index ].Erase( 0, spot + 2 );
                }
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
    
    // #if 0
    IO.Print( IO.Stdout, "\n\t SetupMode     %s\n", 	  		setupStr           );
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
    // #endif
    
    //##################################################################################################
    //##################################################################################################
    // 
    //   RFNH Specific GDT 
    //
    //##################################################################################################
    //##################################################################################################
    UTL_PROPERTY_MANAGER *RFNHPM = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rfnh"); 
    StringS StringVal;
    FloatS  FloatVal;
    int slot;
    int chan;
    utl_IPinMLIter  piter;
    const utl_IPinML	rfnh_ipins = UTL_GetInternalPinML( pins );

    printf( "\n *****     Calling RFNH Specific Code :  \n" );

    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());    
    
    for (piter = rfnh_ipins.Begin(); !piter.End(); piter++)
        {
        int pin_index = (*piter).GetPinIndex();
        SITE site = (*piter).GetSite();
        int res = (*piter).GetResource();
        slot = (*piter).GetBoardSlot();
        chan = (*piter).GetBoardChannel();
        int instance = (*piter).GetInstance();
        char strval[255];

        if( PropertyExists( RFNH_GDT_RFNH_ATTEN1 ) )
            {
            FloatVal = 5.55;
            FloatVal = RFNHSrcDsa1->GetCache(instance);
            dcout << "ATTEN1:  " << setprecision(4) << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index <<" for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH_ATTEN1, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH_ATTEN2 ) )
            {
            FloatVal = 5.55;
            FloatVal = RFNHSrcDsa2->GetCache(instance);
            dcout << "ATTEN2:  " << setprecision(4) << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH_ATTEN2, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_DSA3_4VAL ) )
            {
            FloatVal = 5.55;
            int inst4 = ((instance / 4) * 4) + 4;
            FloatVal = RFNHRecvSrcDsa->GetCache(inst4);
            dcout << "ATTEN3_4:  " << setprecision(4) << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst4 << endl;
            SetPropertyValueFloatS( RFNH_GDT_DSA3_4VAL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_DSA3_3VAL ) )
            {
            FloatVal = 5.55;
            int inst3 = ((instance / 4) * 4) + 3;
            FloatVal = RFNHRecvSrcDsa->GetCache(inst3);
            dcout << "ATTEN3_3:  " << setprecision(4) << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst3 << endl;
            SetPropertyValueFloatS( RFNH_GDT_DSA3_3VAL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_DSA3_2VAL ) )
            {
            FloatVal = 5.55;
            int inst2 = ((instance / 4) * 4) + 2;
            FloatVal = RFNHRecvSrcDsa->GetCache(inst2);
            dcout << "ATTEN3_2:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst2 << endl;
            SetPropertyValueFloatS( RFNH_GDT_DSA3_2VAL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_DSA3_1VAL ) )
            {
            FloatVal = 5.55;
            int inst1 = ((instance / 4) * 4) + 1;
            FloatVal = RFNHRecvSrcDsa->GetCache(inst1);
            dcout << "ATTEN3_1:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst1 << endl;
            SetPropertyValueFloatS( RFNH_GDT_DSA3_1VAL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH4OUTPUTLEVEL ) )
            {
            FloatVal = 5.55;
            int inst4 = ((instance / 4) * 4) + 4;
            FloatVal = RFNHLevelTone1->GetCache(inst4);
            dcout << "OUTPUT_LEVEL_4:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst4 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH4OUTPUTLEVEL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH3OUTPUTLEVEL ) )
            {
            FloatVal = 5.55;
            int inst3 = ((instance / 4) * 4) + 3;
            FloatVal = RFNHLevelTone1->GetCache(inst3);
            dcout << "OUTPUT_LEVEL_3:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst3 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH3OUTPUTLEVEL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH2OUTPUTLEVEL ) )
            {
            FloatVal = 5.55;
            int inst2 = ((instance / 4) * 4) + 2;
            FloatVal = RFNHLevelTone1->GetCache(inst2);
            dcout << "OUTPUT_LEVEL_2:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst2 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH2OUTPUTLEVEL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH1OUTPUTLEVEL ) )
            {
            FloatVal = 5.55;
            int inst1 = ((instance / 4) * 4) + 1;
            FloatVal = RFNHLevelTone1->GetCache(inst1);
            dcout << "OUTPUT_LEVEL_1:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst1 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH1OUTPUTLEVEL, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH4OUTPUTNAME ) )
            {
            StringVal = "RFNH4";
            int inst4 = ((instance / 4) * 4) + 4;
//             StringVal = RFNHNameTone1->GetCache(inst4);
            dcout << "OUTPUT_NAME_4:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst4 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH4OUTPUTNAME, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH3OUTPUTNAME ) )
            {
            StringVal = "RFNH3";
            int inst3 = ((instance / 4) * 4) + 3;
//             StringVal = RFNHNameTone1->GetCache(inst3);
            dcout << "OUTPUT_NAME_3:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst3 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH3OUTPUTNAME, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH2OUTPUTNAME ) )
            {
            StringVal = "RFNH2";
            int inst2 = ((instance / 4) * 4) + 2;
//             StringVal = RFNHNameTone1->GetCache(inst2);
            dcout << "OUTPUT_NAME_2:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst2 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH2OUTPUTNAME, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH1OUTPUTNAME ) )
            {
            StringVal = "RFNH1";
            int inst1 = ((instance / 4) * 4) + 1;
//             StringVal = RFNHNameTone1->GetCache(inst1);
            dcout << "OUTPUT_NAME_1:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst1 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH1OUTPUTNAME, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH4OUTPUTSTATE ) )
            {
            StringVal = "SOURCE_ON";
            int inst4 = ((instance / 4) * 4) + 4;
//             StringVal = RFNHNameTone1->GetCache(inst4);
            dcout << "OUTPUT_NAME_4:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst4 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH4OUTPUTSTATE, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH3OUTPUTSTATE ) )
            {
            StringVal = "SOURCE_OFF";
            int inst3 = ((instance / 4) * 4) + 3;
//             StringVal = RFNHNameTone1->GetCache(inst3);
            dcout << "OUTPUT_NAME_3:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst3 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH3OUTPUTSTATE, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH2OUTPUTSTATE ) )
            {
            StringVal = "TERMINATED";
            int inst2 = ((instance / 4) * 4) + 2;
//             StringVal = RFNHNameTone1->GetCache(inst2);
            dcout << "OUTPUT_NAME_2:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst2 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH2OUTPUTSTATE, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH1OUTPUTSTATE ) )
            {
            StringVal = "MEASURE";
            int inst1 = ((instance / 4) * 4) + 1;
//             StringVal = RFNHNameTone1->GetCache(inst1);
            dcout << "OUTPUT_NAME_1:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst1 << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH1OUTPUTSTATE, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH4LOADBOARDLOSS ) )
            {
            FloatVal = 0.0;
            int inst4 = ((instance / 4) * 4) + 4;
            if ( systemType.compare("DMD") == 0 ) 
                FloatVal = RFNH_DATA::GetDiamondCableLoss(RFNHFrequencyTone1->GetCache(inst4));
            else // Have to be DMDx?
                FloatVal = 1.23;
            dcout << "BOARD_LOSS_4:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst4 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH4LOADBOARDLOSS, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH3LOADBOARDLOSS ) )
            {
            FloatVal = 5.55;
            int inst3 = ((instance / 4) * 4) + 3;
            if ( systemType.compare("DMD") == 0 ) 
                FloatVal = RFNH_DATA::GetDiamondCableLoss(RFNHFrequencyTone1->GetCache(inst3));
            else // Have to be DMDx?
                FloatVal = 1.23;
            dcout << "BOARD_LOSS_3:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst3 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH3LOADBOARDLOSS, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH2LOADBOARDLOSS ) )
            {
            FloatVal = 5.55;
            int inst2 = ((instance / 4) * 4) + 2;
            if ( systemType.compare("DMD") == 0 ) 
                FloatVal = RFNH_DATA::GetDiamondCableLoss(RFNHFrequencyTone1->GetCache(inst2));
            else // Have to be DMDx?
                FloatVal = 1.23;
            dcout << "BOARD_LOSS_2:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst2 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH2LOADBOARDLOSS, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH1LOADBOARDLOSS ) )
            {
            FloatVal = 5.55;
            int inst1 = ((instance / 4) * 4) + 1;
            if ( systemType.compare("DMD") == 0 ) 
                FloatVal = RFNH_DATA::GetDiamondCableLoss(RFNHFrequencyTone1->GetCache(inst1));
            else // Have to be DMDx?
                FloatVal = 1.23;
            dcout << "BOARD_LOSS_1:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << inst1 << endl;
            SetPropertyValueFloatS( RFNH_GDT_RFNH1LOADBOARDLOSS, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_SOURCEFREQUENCY ) )
            {
            FloatVal = RFNHFrequencyTone1->GetCache(instance);
            dcout << "Source Frequency:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << instance << endl;
            SetPropertyValueFloatS( RFNH_GDT_SOURCEFREQUENCY, pin_index, *isite, FloatVal );
            }
        
        if ( PropertyExists( RFNH_GDT_NHLOFREQUENCY ) )
            {
            FloatVal = RFNHFrequencyTone1->GetCache(instance);
            dcout << "LO Source Frequency:  " << FloatVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << instance << endl;
            SetPropertyValueFloatS( RFNH_GDT_NHLOFREQUENCY, pin_index, *isite, FloatVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNHGAIN1 ) )
            {
            StringVal = "Cleared";
            StringVal = SRC_IO::GetSrcPath(slot, 1);
            dcout << "GAIN1:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNHGAIN1, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNHGAIN2 ) )
            {
            StringVal = "Cleared";
            StringVal = SRC_IO::GetSrcPath(slot, 2);
            dcout << "GAIN2:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNHGAIN2, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_RFNH_LP_FILTER ) )
            {
            StringVal = "Cleared";
            StringVal = SRC_IO::GetSrcFilterMux(slot); 
            dcout << "LP FILTER:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueStringS( RFNH_GDT_RFNH_LP_FILTER, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_AWGGENFILTER1 ) )
            {
            StringVal = "Cleared";
            StringVal = SRC_IO::GetSrcBB_I_Filter(slot); 
            dcout << "BB I FILTER:  " << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueStringS( RFNH_GDT_AWGGENFILTER1, pin_index, *isite, StringVal );
            }
        
        if( PropertyExists( RFNH_GDT_AWGGENFILTER1 ) )
            {
            StringVal = "Cleared";
            StringVal = SRC_IO::GetSrcBB_Q_Filter(slot); 
            dcout << "BB Q FILTER:" << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " for slot:chan " << slot << " : " << chan << endl;
            SetPropertyValueStringS( RFNH_GDT_AWGGENFILTER1, pin_index, *isite, StringVal );
            }

        if( PropertyExists( RFNH_GDT_AWG1DUTZ ) )
            {
            FloatM1D	impVal( npins );
            impVal = 0.0;
            if (RFSetupManager->GetSetupID() != -1)  // Setup is defined
                {
                PinML awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
                if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
                    {
                    if ( awgPins.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_DUT_IMPEDANCE, awgPins, impVal );
                        }
                    }
                if (impVal == 50.0)
                    StringVal = "50 Ohm Term";
                else
                    StringVal = "Unterminated";
                dcout << "Output Impedance 1:" << impVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " AWG Pins " << awgPins << " : " << chan << endl;
                }
            else
                {
                StringVal = "No Setup";
                dcout << "Output Impedance 1  Site: " << *isite << "  Pin Index: " << pin_index <<  " : " << chan << endl;
                }
            SetPropertyValueStringS( RFNH_GDT_AWG1DUTZ, pin_index, *isite, StringVal );
            }

        if( PropertyExists( RFNH_GDT_AWG2DUTZ ) )
            {
            FloatM1D	impVal( npins );
            impVal = 0.0;
            if (RFSetupManager->GetSetupID() != -1)  // Setup is defined
                {
                PinML awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
                if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
                    {
                    if ( awgPins.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_DUT_IMPEDANCE, awgPins, impVal );
                        }
                    }
                if (impVal == 50.0)
                    StringVal = "50 Ohm Term";
                else
                    StringVal = "Unterminated";
                dcout << "Output Impedance 2:" << impVal << "  Site: " << *isite << "  Pin Index: " << pin_index << " AWG Pins " << awgPins << " : " << chan << endl;
                }
            else
                {
                StringVal = "No Setup";
                dcout << "Output Impedance 2: Site: " << *isite << "  Pin Index: " << pin_index << " : " << chan << endl;
                }
            SetPropertyValueStringS( RFNH_GDT_AWG2DUTZ, pin_index, *isite, StringVal );
            }

        if( PropertyExists( RFNH_GDT_SETUPGENMODESOURCE ) )
            {
            BoolM	 modState( false );
            modState = UTL_RF::GetModulationState( pins[ pin_index ] );
            if ( pinUsingModSrc1[ pin_index ] && modState[ *isite ])
                StringVal = "Quiet Mode";
            else
                StringVal = "Generator On";
            SetPropertyValueStringS( RFNH_GDT_SETUPGENMODESOURCE, pin_index, *isite, StringVal );
            dcout << "Generator Mode:" << StringVal << "  Site: " << *isite << "  Pin Index: " << pin_index << endl;
            }

        if( ( PropertyExists( RFNH_GDT_AWGINTERPRATIOHW ) ) && ( PropertyExists( RFNH_GDT_AWGINTERPRATIOSW ) ) )
            {
            UnsignedM1D	intrpRatio( npins );
            unsigned interpHW = 1;
            unsigned interpSW = 1;
            if ((RFSetupManager->GetSetupID() != -1) && ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) ))
                {
                PinML	awgPins = RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );
                if ((awgPins != UTL_VOID) && ( awgPins.GetNumPins() > 0 ))
                    {
                    DSPPropertyManager->GetProperty( UTL_DSP_PR_INTERPOLATION_RATIO, awgPins, intrpRatio );
                    interpHW = intrpRatio[ *isite ][0];
                    interpSW = interpHW / 16;
                    if (interpSW > 0)
                        interpHW = 16;
                    }
                if (interpHW == 0)
                    interpHW  = 1;
                if (interpSW == 0)
                    interpSW  = 1;
                }
            dcout << "Interpolation  HW:" << interpHW << "  SW:" << interpSW << "  Site: " << *isite << "  Pin Index: " << pin_index << endl;
            SetPropertyValueUnsignedM( RFNH_GDT_AWGINTERPRATIOSW, pins[pin_index], interpSW );
            SetPropertyValueUnsignedM( RFNH_GDT_AWGINTERPRATIOHW, pins[pin_index], interpHW );
            }
        }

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
            if ( setups[ setup_index ] == setup )
                {
                for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
                    {
                    SetPropertyValueStringM( RF_GDT_PR_SOURCE_SETUP_NAMES,	pins[pin_index], setup );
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
            if ( setupMode[pin_index] & RF_SETUP_SOURCE )
                {
                RFSetupModeS  srcMode = (RFSetupModeS)( setupMode[pin_index] & ~( RF_MEASURE | RF_SETUP_VECTOR ) ); 
                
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

#if 0 //KB
    //	resource mode
    //
    if( PropertyExists( RF_GDT_PR_SOURCE_SETUP_GEN_MODE ) )
	{
        SetPropertyValueStringM1D( RF_GDT_PR_SOURCE_SETUP_GEN_MODE, pins, StringS1D( npins, NOTHING_SELECTED ) );
        for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
            {				
            if ( setupMode[pin_index] & RF_SETUP_SOURCE )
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
#endif //KB
    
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
                    int					inst		= (*iterAwgPin).GetInstance();
                    if ( ResourceManager != NULL )
                        {
                        int	resourceType	= ResourceManager->GetResourceType( "AWGHSB" );
                        if ( resourceType != UTL_INVALID_RESOURCE_TYPE )
                            {
                            const char *rName	= ResourceManager->GetResourceName( resourceType, inst );
                            SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_CHANNEL_I, pin_index, *isite, rName );
                            }
                        }
                    }
                }
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE1_CHANNEL_Q ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE1_CHANNEL_Q exists\n" );
        SetPropertyValueStringM1D( RF_GDT_PR_AWG_TONE1_CHANNEL_Q, pins, StringM1D( npins, NO_PIN_SELECTED ) );
        for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
            {
            if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
                {
                PinML	awgPins		= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );
                if ( awgPins.GetNumPins() > 0 )
                    {
                    const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
                    utl_IPinMLIter		iterAwgPin	= iAwgPins.Begin();
                    int					inst		= (*iterAwgPin).GetInstance();
                    if ( ResourceManager != NULL )
                        {
                        int	resourceType	= ResourceManager->GetResourceType( "AWGHSB" );
                        if ( resourceType != UTL_INVALID_RESOURCE_TYPE )
                            {
                            const char *rName	= ResourceManager->GetResourceName( resourceType, inst );
                            SetPropertyValueStringS( RF_GDT_PR_AWG_TONE1_CHANNEL_Q, pin_index, *isite, rName );
                            }
                        }
                    }
                }
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE2_CHANNEL_I ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE2_CHANNEL_I exists\n" );
        SetPropertyValueStringM1D( RF_GDT_PR_AWG_TONE2_CHANNEL_I, pins, StringM1D( npins, NO_PIN_SELECTED ) );
        for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
            {
            if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
                {
                PinML	awgPins		= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
                if ( awgPins.GetNumPins() > 0 )
                    {
                    const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
                    utl_IPinMLIter		iterAwgPin	= iAwgPins.Begin();
                    int					inst		= (*iterAwgPin).GetInstance();
                    if ( ResourceManager != NULL )
                        {
                        int	resourceType	= ResourceManager->GetResourceType( "AWGHSB" );
                        if ( resourceType != UTL_INVALID_RESOURCE_TYPE )
                            {
                            const char *rName	= ResourceManager->GetResourceName( resourceType, inst );
                            SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_CHANNEL_I, pin_index, *isite, rName );
                            }
                        }
                    }
                }
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE2_CHANNEL_Q ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE2_CHANNEL_Q exists\n" );
        SetPropertyValueStringM1D( RF_GDT_PR_AWG_TONE2_CHANNEL_Q, pins, StringM1D( npins, NO_PIN_SELECTED ) );
        for ( int pin_index = 0 ; pin_index < npins ; pin_index++ )
            {
            if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_SOURCE, false ) )
                {
                PinML	awgPins		= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );
                if ( awgPins.GetNumPins() > 0 )
                    {
                    const utl_IPinML	iAwgPins	= UTL_GetInternalPinML( awgPins );
                    utl_IPinMLIter		iterAwgPin	= iAwgPins.Begin();
                    int					inst		= (*iterAwgPin).GetInstance();
                    if ( ResourceManager != NULL )
                        {
                        int	resourceType	= ResourceManager->GetResourceType( "AWGHSB" );
                        if ( resourceType != UTL_INVALID_RESOURCE_TYPE )
                            {
                            const char *rName	= ResourceManager->GetResourceName( resourceType, inst );
                            SetPropertyValueStringS( RF_GDT_PR_AWG_TONE2_CHANNEL_Q, pin_index, *isite, rName );
                            }
                        }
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
    
    //	return;
    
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
                PinML	currPin = RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);
                if ( currPin != UTL_VOID )
                    {
                    PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_1 );	
                    if ( awgPin.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
                        }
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
                PinML	currPin = RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);
                if ( currPin != UTL_VOID )
                    {
                    PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_1 );	
                    if ( awgPin.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
                        }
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
                PinML	currPin = RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);
                if ( currPin != UTL_VOID )
                    {
                    PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_I, RF_TONE_2 );
                    if ( awgPin.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
                        }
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
                PinML	currPin = RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);
                if ( currPin != UTL_VOID )
                    {
                    PinML	awgPin	= RFSetupManager->GetAWGPins( RF_MODULATION_Q, RF_TONE_2 );	
                    if ( awgPin.GetNumPins() > 0 )
                        {
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, (PinML)awgPin, filterFreq );
                        DSPPropertyManager->GetProperty( UTL_DSP_PR_FILTER,			  (PinML)awgPin, filterType );
                        }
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
    
    //	return;
    
    // interpolation ratio
    //
    if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I exists\n" );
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
            SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_I, pins[pin_index], intrpRatio[ 0 ] );
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q exists\n" );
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
            SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE1_INTERP_RATIO_Q, pins[pin_index], intrpRatio[ 0 ] );
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I exists\n" );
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
            SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_I, pins[pin_index], intrpRatio[ 0 ] );
            }
	}
    if( PropertyExists( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q ) )
	{
        //	printf( "\t RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q exists\n" );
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
            SetPropertyValueUnsignedM( RF_GDT_PR_AWG_TONE2_INTERP_RATIO_Q, pins[pin_index], intrpRatio[ 0 ] );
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

// #if 0  // KB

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
    
#if 0  //KB1
    // generator A level
    //
    if(( PropertyExists( RF_GDT_PR_SOURCEA_POWER_LEVEL ) ) && ( PropertyExists( UTL_RF_PR_GENERATOR_LEVEL_TONE_1 ) ))
	{
        //	printf( "\t RF_GDT_PR_SOURCEA_POWER_LEVEL exists\n" );
        
        FloatM1D	gen_level( npins ); 
        RFPropertyManager->GetProperty( UTL_RF_PR_GENERATOR_LEVEL_TONE_1, pins, gen_level );
        
        const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
        utl_IPinMLIter		i_pin = ipins.Begin();
        for (int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
            {
            RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
            SetPropertyValueFloatS( RF_GDT_PR_SOURCEA_POWER_LEVEL, pin_index, *isite, gen_level[ *isite ][ pin_index ] );
            }
	}
    
    // generator B level
    //
    if(( PropertyExists( RF_GDT_PR_SOURCEB_POWER_LEVEL ) )&& ( PropertyExists( UTL_RF_PR_GENERATOR_LEVEL_TONE_2 ) ))
	{
        //	printf( "\t RF_GDT_PR_SOURCEB_POWER_LEVEL exists\n" );
        
        FloatM1D	gen_level( npins ); 
        RFPropertyManager->GetProperty(UTL_RF_PR_GENERATOR_LEVEL_TONE_2, pins, gen_level);
        
        const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
        utl_IPinMLIter		i_pin = ipins.Begin();
        for ( int pin_index = 0; pin_index < npins; pin_index++ )
            {
            RF_PORT	port = (RF_PORT)(*i_pin).GetBoardChannel();
            SetPropertyValueFloatS( RF_GDT_PR_SOURCEB_POWER_LEVEL, 	pin_index, *isite, gen_level[ *isite ][ pin_index ] );
            }
	}
#endif  //KB1

    // generator A frequency
    //
    if( PropertyExists( RF_GDT_PR_SOURCEA_FREQUENCY ) )
        {
        //	printf( "\t RF_GDT_PR_SOURCEA_FREQUENCY exists\n" );
        
        const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
        utl_IPinMLIter		i_pin = ipins.Begin();
        for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
            {				
            RF_PORT	port 		 = (RF_PORT)(*i_pin).GetBoardChannel();
            FloatM  sourceAFreq	 = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_1 ) : 0.0;
            SetPropertyValueFloatS( RF_GDT_PR_SOURCEA_FREQUENCY, pin_index, *isite, sourceAFreq[ *isite ] );
            }
	}
    
#if 0  //KB2
    // generator B frequency
    //
    if( PropertyExists( RF_GDT_PR_SOURCEB_FREQUENCY ) )
	{
        //	printf( "\t RF_GDT_PR_SOURCEB_FREQUENCY exists\n" );
        
        const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
        utl_IPinMLIter		i_pin = ipins.Begin();
        for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
            {				
            RF_PORT	port 		= (RF_PORT)(*i_pin).GetBoardChannel();
            FloatM  sourceBFreq = pinUsingSource[ pin_index ] ? UTL_RF::GetSourceFrequency( pins[ pin_index ], RF_TONE_2 ) : 0.0;
            SetPropertyValueFloatS( RF_GDT_PR_SOURCEB_FREQUENCY, 	pin_index, *isite, sourceBFreq[ *isite ] );
            }
	}
#endif  //KB2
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
    
#if 0 //KB3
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
#endif //KB3
    //	return;
    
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
            IntS		idx = GetPropertyValueIndexS( RF_GDT_PR_TONE1_AWG_WAVEFORMS, pins[ pin_index ] );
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
                modName	= currSeqWave1[ pin_index ] + "__I2";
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
    
    //	return;
    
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
            if ( setups[ setup_index ] == setup )
                {
                for (int pin_index = 0; pin_index < npins; pin_index++)
                    {
                    SetPropertyValueStringS( RF_GDT_PR_MEASURE_SETUP_NAMES, pin_index, *isite, setup );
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
            if ( setupMode[pin_index] & RF_SETUP_MEASURE )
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
    dcout << "\t #### portModNums : " << portModNums << endl;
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
                    ConnectStateM connState = UTL_RF::GetSourceConnectState( pins[ pin_index ] );
                    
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
                    dcout << "\t ##### SITE           : " << *isite 					 	 << endl;
                    dcout << "\t ##### Port           : " << port 					 	 << endl;
                    dcout << "\t ##### portModNum     : " << portModNum 				 	 << endl;
                    dcout << "\t ##### AorB           : " << AorB 					 	 << endl;
                    dcout << "\t ##### sourceMode     : " << sourceMode 				 	 << endl;
                    dcout << "\t ##### sourcePath     : " << sourcePath 	  [ portModNum ] << endl;
                    dcout << "\t ##### sourceAPath    : " << sourceBPath	  [ portModNum ] << endl;
                    dcout << "\t ##### sourceBPath    : " << sourceBPath	  [ portModNum ] << endl;
                    dcout << "\t ##### twoPortPath    : " << twoPortPath	  [ portModNum ] << endl;
                    dcout << "\t ##### aSrcMsrPath    : " << aSrcMsrPath	  [ portModNum ] << endl;
                    dcout << "\t ##### bSrcMsrPath    : " << bSrcMsrPath	  [ portModNum ] << endl;
                    dcout << "\t ##### noisePath      : " << noisePath  	  [ portModNum ] << endl;
                    dcout << "\t ##### connState      : " << connState  	  [ *isite ] 	 << endl;
                    dcout << "\t ##### noiseConnState : " << noiseConnState[ *isite ] 	 << endl;
                    dcout << endl;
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
            bool	lowFreq = GetLOLowFrequency( port );
            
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
    if ( setup != UTL_VOID )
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
            
            if ( msrPort > 0 )
                {
                if ( msrMode == RF_PORT_RCV_MODE_INCIDENT )
                    {
                    selectPath[ portModNum ] = 2;
                    } 
                else if ( msrMode == RF_PORT_RCV_MODE_REFLECTED )
                    {
                    selectPath[ portModNum ] = 3;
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
            int		portNum 		= (( port - 1 ) % 8 ) + 1;			//	the A port for this Port Module
            int		portModNum 		= portModNums[ pin_index ] ;		//	(( port - 1 ) % 8);				//	0 to 7
            bool	gainOn			= false;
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
                RFSetupModeS	locSetupMode = setupMode[ pin_index ];
                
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
            for ( pin_index = 0; pin_index < npins; pin_index++ )
                {
                for ( int idx = 0; idx < npins; idx++ )
                    {
                    if ( port[ idx ] < 9 )
                        {
                        SetPropertyValueStringS( RF_GDT_PR_PORTA_MODE, pin_index, *isite, modeStr[ idx ] );
                        } 
                    else if ( port[ idx ] < 17 )
                        {
                        SetPropertyValueStringS( RF_GDT_PR_PORTB_MODE, pin_index, *isite, modeStr[ idx ] );
                        } 
                    else if ( port[ idx ] < 25 )
                        {
                        SetPropertyValueStringS( RF_GDT_PR_PORTC_MODE, pin_index, *isite, modeStr[ idx ] );
                        } 
                    else
                        {
                        SetPropertyValueStringS( RF_GDT_PR_PORTD_MODE, pin_index, *isite, modeStr[ idx ] );
                        }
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
                RFSetupModeS	locSetupMode = setupMode[ pin_index ];
                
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
            //	dcout << "\t #### pin_index " << pin_index << "  site " << *isite << " : " << noiseConn << endl;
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
        RF_PORT				msrPort	= RF_PORT_NONE;
        RF_PORT_RCV_MODE	msrMode = RF_PORT_RCV_MODE_ISOLATED;
        RF_PORT_GAIN		msrGain = RF_PORT_GAIN_TERMINATED;
        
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
    dcout << "\t diplexer        : " << diplexerFreq  << endl;
    dcout << "\t discriminator   : " << discriminator << endl;
    dcout << "\t if filter freq  : " << ifFilterFreq  << endl;
    dcout << "\t if filter type  : " << ifFilterType  << endl;
    dcout << "\t port mod num    : " << portModNums   << endl;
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
#if 0 // KB4
    if( PropertyExists( RF_GDT_PR_NOISE_SOURCE_FREQUENCY ) )
	{
        //	printf( "\t RF_GDT_PR_NOISE_SOURCE_FREQUENCY exists\n" );
        for (int pin_index = 0; pin_index < npins; pin_index++)
            {
            FloatM	srcFreq = UTL_RF::GetMeasureNoiseSourceFrequency( pins[ pin_index ] );
            SetPropertyValueFloatS( RF_GDT_PR_NOISE_SOURCE_FREQUENCY, pin_index, *isite, srcFreq[ *isite ] );
            }
	}
#endif //KB4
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
                PinML	digPins		= RFSetupManager->GetDIGPins();
                if ( digPins.GetNumPins() > 0 )
                    {
                    const utl_IPinML	iDigPins	= UTL_GetInternalPinML( digPins );
                    utl_IPinMLIter		iterDigPin	= iDigPins.Begin();
                    int					inst		= (*iterDigPin).GetInstance();
                    if ( ResourceManager != NULL )
                        {
                        int	resourceType	= ResourceManager->GetResourceType( "DIGHSB" );
                        if ( resourceType != UTL_INVALID_RESOURCE_TYPE )
                            {
                            const char *rName	= ResourceManager->GetResourceName( resourceType, inst );
                            SetPropertyValueStringS( RF_GDT_PR_DIGITIZER_CHANNEL, pin_index, *isite, rName );
                            }
                        }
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
            FloatM  	sampleRate	= UTL_RF::GetMeasureSampleRate( pins[ pin_index ] );
            UnsignedM	ratio		= 1;
            if ( RFSetupManager->SelectPin( pins[pin_index], RF_SETUP_MEASURE, false ) )
                {
                PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
                if ( digPins.GetNumPins() > 0 )
                    {
                    ratio = UTL_RF::GetDigitizerDecimationRatio( pins[ pin_index ] );
                    }
                }
            
            FloatM	digitalFilter( 0.0e8 );
            if ( ratio[ *isite ] > 0 )
                {
                digitalFilter = sampleRate[ *isite ] * 0.44 / ratio[ *isite ];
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
    
#if 0 //KB5
    //##############################
    //
    //		digital filter
    //
    if( PropertyExists( RF_GDT_PR_DIGITIZER_FILTER_FREQ ) )
        {
        //	printf( "\t RF_GDT_PR_DIGITIZER_FILTER_TYPE exists\n" );
        for (int pin_index = 0; pin_index < npins; pin_index++)
            {				
            FloatM  filterFreq = 0.0;
            if ( RFSetupManager->SelectPin( pins[pin_index], false ) )
                {
                PinML	digPins	= RFSetupManager->GetDIGPins();		//	just to keep from blowing up
                if ( digPins.GetNumPins() > 0 )
                    {
                    filterFreq = UTL_RF::GetDigitizerFilterFrequency( pins[ pin_index ] );
                    }
                }
            SetPropertyValueFloatS( RF_GDT_PR_DIGITIZER_FILTER_FREQ, pin_index, *isite, filterFreq[ *isite ] );
            
            DSPFilterTypeM1D	filterType( 1, DSP_FILTER_BYPASS );
            if ( RFSetupManager->SelectPin( pins[pin_index], false ) )
                {
                PinML	currPin = RFSetupManager->GetCurrentPin();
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
#endif //KB5
    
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

// #endif   //KB
    }



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_GDT_Instrument::CheckProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	This method is called for one channel at a time.
//	The purpose is to find properties which are related with the ones which 
//	are not applied yet and modify them in the GDT. This method does not
//	interact with the hardware.
//
void UTL_RFNH_GDT_Instrument::CheckProperties (const PinM& pin)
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
// UTL_RFNH_GDT_Instrument::ApplyProperties() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	This method is called for one channel at a time.
//	The purpose is apply the new values to the hardware.  This will also be 
//	used for syntax generation, hence the use of the macros.
//

// The syntax generation macros were moved to UnisonGDTSupport.h 

void UTL_RFNH_GDT_Instrument::ApplyProperties (const PinM& pin)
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
	StringS			setup( UTL_VOID );
	RFSetupModeS	setupMode;
	if ( numSetups > 0 )
	{
		setup	= UTL_RF::GetCurrentSetup(RF_SETUP_SRC); // FIX
		if ( setup != UTL_VOID )
		{
			setupMode = UTL_VOID;
			int mode;
			if ( mode = RFSetupManager->SelectPin( pin, RF_SETUP_SOURCE, false ) )
			{
				setupMode = RFSetupManager->GetSetupMode(mode);
			}
		}
	}

	const SiteIter isite = ActiveSites.Begin();			//	only one site at a time passes into ApplyProperties

	// check pins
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

	StringS		setupStr;
	if ( setup != UTL_VOID )
	{
		bool			foundSource = false;
		RFSetupModeS	setup		= setupMode;

		setupStr = setup.GetText();
		int spot = setupStr.Find( "::" );
		if ( spot > 0 )
		{
			setupStr.Erase( 0, spot + 2 );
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
		dcout << "\t ### Apply" << endl;
		dcout << "\t ### Waveforms 2 : " << waveforms << endl;
		dcout << "\t ### Sequences 2 : " << sequences << endl;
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

			dcout << endl;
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
			dcout << endl;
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
				dcout << "\t ######### SetMeasure\n" << endl;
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
					dcout << "\t ######### SetMeasureUser : filter version\n" << endl;
#endif
					UTL_GDT_SYNTAX10( UTL_RF::SetMeasureUser, pin, measMode, measLevel, measFreq, loOffset, filterType, filterFreq, diplexerFreq, measPerformance, syncMode );
					UTL_GDT_SYNTAX0( UTL_RF::Prepare );
				}
				else 
				{
#ifdef	SHOW_ACTION
					dcout << "\t ######### SetMeasureUser : occupied bandwidth version\n" << endl;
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
			dcout << "\t Source Pin : " << srcPin << endl;
			dcout << "\t Source Pin valid : " << srcPin.Valid() << endl;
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
		bool	newVal	= false;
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
			dcout << endl;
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
// UTL_RFNH_GDT_Instrument::DoOperation() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//////////////////////////////////////////////////////////////////////////////////
//
//	The purpose of this method is to perform an operation on the given pins.
//	Its naturally called for one hardware type at a time since the operation
//	buttons are only available in the diagrams and those are hardware type 
//	specific.
//
void UTL_RFNH_GDT_Instrument::DoOperation (const PinML& pins, int operation)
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
	StringS			setup( UTL_VOID );
	RFSetupModeS1D	setupMode( npins );
	if ( numSetups > 0 )
	{
		setup = UTL_RF::GetCurrentSetup(RF_SETUP_SRC); // FIX
		if ( setup != UTL_VOID )
		{
			for (short index = 0 ; index < npins ; index++)
			{
				int mode;
				if ( mode = RFSetupManager->SelectPin( pins[ index ], RF_SETUP_SOURCE, false ) )
				{
					setupMode[ index ] = RFSetupManager->GetSetupMode(mode);
				}
			}
		}
	}
	bool	CurrentSetupExists = ( setup.Length() > 0 ) ? true : false;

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
		for ( int pin_index = 0; pin_index < npins; pin_index++ )
		{
			bool			foundSource = false;
			RFSetupModeS	locSetup	= setupMode[ pin_index ];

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
	else
	{
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "No operations available without selecting a setup",
						UTL_VOID, NO_SITES, "Pins", pins, __FILE__, __LINE__ );

		return;		//	can't do anything here without a setup except Initialize or Terminate which was done above
	}

// #if 0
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
// #endif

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
					dcout << endl;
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
					dcout << endl;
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
				dcout <<  "\n\t ##### resultType : " <<  resultType << endl;
				dcout <<  "\t ##### dataMode   : " <<  dataMode   << endl;
				dcout <<  "\t ##### measLevel  : " <<  measLevel  << endl;
				dcout <<  "\t ##### maxFreq    : " <<  maxFreq    << endl;
				dcout <<  "\t ##### resBW      : " <<  resBW      << endl;
				dcout <<  "\t ##### averages   : " <<  averages   << endl;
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
				dcout <<  "\n\t ##### NOISE TERM"  <<  endl;
				dcout <<  "\t ##### srcPins  : " <<  srcPins  << endl;
				dcout <<  "\t ##### measFreq : " <<  measFreq << endl;
				dcout <<  "\t ##### dutGain  : " <<  dutGain  << endl;
				dcout <<  "\t ##### numAvg   : " <<  numAvg   << endl;
#endif

					UTL_RF::SetMeasureNoiseTermination( pins[ 0 ], measFreq, srcPins, dutGain, numAvg );
					UTL_RF::Prepare();
					UTL_RF::Wait( pins[ 0 ] );
					TIME.Wait( 20.0e-3 );
					UTL_RF::StartMeasure( pins[ 0 ] );
					UTL_RF::ReadNoise( pins[ 0 ], noiseResult, FloatM1D(3, 0.321) );

#if 0
					dcout << "\t $$$$$  Noise Termination = " << noiseResult << endl;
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
				dcout <<  "\n\t ##### NOISE Y FACTOR"  <<  endl;
				dcout <<  "\t ##### srcPins  : " <<  srcPins  << endl;
				dcout <<  "\t ##### srcFreq  : " <<  srcFreq  << endl;
				dcout <<  "\t ##### measFreq : " <<  measFreq << endl;
				dcout <<  "\t ##### dutGain  : " <<  dutGain  << endl;
				dcout <<  "\t ##### numAvg   : " <<  numAvg   << endl;
#endif
					UTL_RF::SetMeasureNoiseYFactor( pins[ 0 ], measFreq, srcFreq, srcPins, dutGain, numAvg );
					UTL_RF::Prepare();
					UTL_RF::Wait( pins[ 0 ] );
					TIME.Wait( 20.0e-3 );
					UTL_RF::StartMeasure( pins[ 0 ] );
					UTL_RF::ReadNoise( pins[ 0 ], noiseResult, FloatM1D(2, 0.3215) );

#if 0
					dcout << "\t $$$$$  Noise Y Factor = " << noiseResult << endl;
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
		case	RFNH_GDT_OP_START_AWG :
                    {

                    dcout <<  "\t ##### Got START AWG COMMAND #####" << endl;
                    break;
                    }
		case	RFNH_GDT_OP_STOP_AWG :
                    {   
                    dcout <<  "\t ##### Got STOP AWG COMMAND #####" << endl;
                    break;
                    }



	}
}



