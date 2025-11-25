//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_gdt.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-04-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"

// RF32 hardware object pointer
//
extern	RF32_HARDWARE					*RF32HW;
extern	UTL_RF32_PR_NOISE_MEASURE_SETUP	*RF32NoiseMeasureSetup;
// setup manager object pointer
extern UTL_RF_SETUP_MANAGER* RF32SM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetNoiseSourcePins() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
PinML	RF32_GDT_Instrument::GetNoiseSourcePins( void )
{	
	return	RF32NoiseMeasureSetup->m_pins;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetDSA() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
double	RF32_GDT_Instrument::GetDSA( int port, const unsigned short index ) 
{	
	RF32_PORT_MODULE	*portModule = RF32HW->GetPortModule( (RF_PORT)port );

	if ( portModule != NULL )
	{
		return	portModule->GetDSA( index );
	}

	return	0.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetLOLowFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
bool	RF32_GDT_Instrument::GetLOLowFrequency( int port )
{	
	RF32_PORT_MODULE	*portModule = RF32HW->GetPortModule( (RF_PORT)port );

	if ( portModule != NULL )
	{
		return	portModule->GetLOLowFrequency();
	}

	return	true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::IsDigitizerHighGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
bool	RF32_GDT_Instrument::IsDigitizerHighGain( int port )
{	
	RF_PORT		locPort = (RF_PORT)port;
	RF32_BRICK	*pBrick	 = RF32HW->GetBrick( RF32_BRICK_PORT( locPort ) ); 

	if ( pBrick != NULL )
	{
		return	pBrick->GetIFMatrixOutputGain( RF32_PORT_MOD_PORT( locPort ) );
	}

	return	false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetGeneratorSettings() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void	RF32_GDT_Instrument::GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level )
{	
	frequency =    0.0;
	level	  = -100.0;

	if ( RF32HW != NULL )
	{
		RF32_GEN	*pGen =	RF32HW->GetGenerator( genNum );

		if ( pGen != NULL )
		{
			frequency = pGen->Frequency(); 
			level	  = pGen->Level();
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetSource() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetSource( const RF_PORT portNum, RF_PORT &srcPort, RF_PORT_SRC_MODE &srcMode, RF_PORT_SRC_GAIN &srcGain )
{	
	srcPort = RF_PORT_NONE;
	srcMode = RF_PORT_SRC_MODE_ISOLATED;
	srcGain = RF_PORT_SRC_NOISE;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		srcPort = pPortMod->GetSrcPort();
		srcMode = pPortMod->GetSrcMode();
		srcGain = pPortMod->GetSrcGain();

#if 0
		printf( "\t$$$$ %p portNum %2d : src %2d mode %2d gain %d\n", pPortMod, portNum, modNum, srcPort, srcMode, srcGain );
#endif

	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetMeasure() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetMeasure( const RF_PORT portNum, RF_PORT &msrPort, RF_PORT_RCV_MODE &msrMode, RF_PORT_GAIN &msrGain )
{	
	msrPort = RF_PORT_NONE;
	msrMode = RF_PORT_RCV_MODE_ISOLATED;
	msrGain = RF_PORT_GAIN_TERMINATED;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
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

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetNoiseOn() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetNoiseOn( const RF_PORT portNum, bool  &noiseOn )
{	
	noiseOn = false;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		noiseOn = pPortMod->GetSrcNoise();

#if 0
		printf( "\t$$$$ %p portNum %2d : srcNoise %d\n", pPortMod, portNum, noiseOn );
#endif

	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetPortModuleDiscriminator() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetPortModuleDiscriminator( const RF_PORT portNum, RF_PORT_DISCRIMINATOR  &discriminator )
{	
	discriminator = RF_PORT_DISCRIMINATOR_3_2GHZ;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		discriminator = pPortMod->GetMsrDiscriminator();

#if 0
		printf( "\t$$$$ %p portNum %2d : discriminator %d\n", pPortMod, portNum, discriminator );
#endif

	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetPortModuleDiplexer() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetPortModuleDiplexer( const RF_PORT portNum, RF_PORT_DIPLEXER  &diplexer )
{	
	diplexer = RF_PORT_DIPLEXER_7MHZ;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		diplexer = pPortMod->GetMsrDiplexer();

#if 0
		printf( "\t$$$$ %p portNum %2d : diplexer %d\n", pPortMod, portNum, diplexer );
#endif

	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::GetIFFilter() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void 	RF32_GDT_Instrument::GetIFFilter( const RF_PORT portNum, FloatS  &ifFilter, UnsignedS &filterType )
{	
	//	use the following types :
	//		0 : bypass
	//		1 : bandpass
	//		2 : low pass
	//		3 : high pass

	ifFilter	= 1.0e6;
	filterType	= 1;

	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_16 ) )
	if ( ( portNum < RF_PORT_1 ) || ( portNum > RF_PORT_32 ) )
	{
		return;
	}

	RF32_PORT_MODULE	*pPortMod = RF32HW->GetPortModule( portNum );
	if ( pPortMod != NULL )
	{
		RF_PORT_FILTER	filter = pPortMod->GetMsrIFFilter();

		switch( filter )
		{
			case	RF_PORT_FILTER_BP_1MHZ :
				ifFilter	= 1.0e6;
				filterType	= 0;
				break;

			case	RF_PORT_FILTER_LP_25MHZ :
				ifFilter	= 25.0e6;
				filterType	= 1;
				break;

			case	RF_PORT_FILTER_LP_50MHZ :
				ifFilter	= 50.0e6;
				filterType	= 1;
				break;

			case	RF_PORT_FILTER_LP_100MHZ :
				ifFilter	= 100.0e6;
				filterType	= 1;
				break;

			case	RF_PORT_FILTER_LP_200MHZ :
				ifFilter	= 200.0e6;
				filterType	= 1;
				break;
		}
#if 0
		printf( "\t$$$$ %p portNum %2d : ifFilter %.4f  type %d\n", pPortMod, portNum, (float)ifFilter, (int)filterType );
#endif

	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GDT::InitializeSpecific() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void RF32_GDT_Instrument::InitializeSpecific( void )
{	
	// register all the GDT panels for the hardware type
	//
	RegisterPanel( RF32_NAME, RF_GDT_PANEL_SOURCE_A,		new UTL_GDT_PANEL( "Tone 1", 		"RF32_toneA.xml",         "RF Tone 1", 			GetHardwareType() ) ); 
	RegisterPanel( RF32_NAME, RF_GDT_PANEL_SOURCE_B,		new UTL_GDT_PANEL( "Tone 2",		"RF32_toneB.xml",         "RF Tone 2", 			GetHardwareType() ) ); 
	RegisterPanel( RF32_NAME, RF_GDT_PANEL_PORT_MODULE,		new UTL_GDT_PANEL( "Port Module",	"RF32_port_module.xml",   "RF Port Module", 	GetHardwareType() ) ); 
	RegisterPanel( RF32_NAME, RF_GDT_PANEL_IF_DIGITIZER,	new UTL_GDT_PANEL( "IF / Dig",		"RF32_if_digitizer.xml",  "RF IF / Digitizer",  GetHardwareType() ) ); 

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

	//	measure performance
	//
	StringS1D 	measurePerf( 2 ) ;
	measurePerf[ 0 ] = "HIGH_LINEARITY";
	measurePerf[ 1 ] = "HIGH_SNR";
	LoadEnums( RF_GDT_PR_MEAS_PERFORMANCE, measurePerf );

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
	digPrecision[ 0 ] = "RF_LOW_PRECISION";
	digPrecision[ 1 ] = "RF_HIGH_PRECISION";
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
	LoadEnums( RF_GDT_PR_DIGITIZER_AVERAGE_MODE, measAveMode );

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

	//	triggering
	//
	StringS1D 	triggerState( 2 ) ;
	triggerState[ 0 ] = "CONNECT_OFF";
	triggerState[ 1 ] = "CONNECT_ON";
    LoadEnums(RF_GDT_PR_TONE1_START_TRIGGER_I,		triggerState );
    LoadEnums(RF_GDT_PR_TONE1_START_TRIGGER_Q,		triggerState );
    LoadEnums(RF_GDT_PR_TONE1_NEXT_TRIGGER_I,		triggerState );
    LoadEnums(RF_GDT_PR_TONE1_NEXT_TRIGGER_Q,		triggerState );
    LoadEnums(RF_GDT_PR_TONE2_START_TRIGGER_I,		triggerState );
    LoadEnums(RF_GDT_PR_TONE2_START_TRIGGER_Q,		triggerState );
    LoadEnums(RF_GDT_PR_TONE2_NEXT_TRIGGER_I,		triggerState );
    LoadEnums(RF_GDT_PR_TONE2_NEXT_TRIGGER_Q,		triggerState );
    LoadEnums(RF_GDT_PR_DIGITIZER_START_TRIGGER,	triggerState );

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
	resourceNum[ 0 ] = "RF32_1";
	resourceNum[ 1 ] = "RF32_2";
	resourceNum[ 2 ] = "RF32_3";
	resourceNum[ 3 ] = "RF32_4";
	resourceNum[ 4 ] = "RF32_5";
	resourceNum[ 5 ] = "RF32_6";
	resourceNum[ 6 ] = "RF32_7";
	resourceNum[ 7 ] = "RF32_8";
	LoadEnums( RF_GDT_PR_PORTA_NUM, resourceNum );

	resourceNum[ 0 ] = "RF32_9";
	resourceNum[ 1 ] = "RF32_10";
	resourceNum[ 2 ] = "RF32_11";
	resourceNum[ 3 ] = "RF32_12";
	resourceNum[ 4 ] = "RF32_13";
	resourceNum[ 5 ] = "RF32_14";
	resourceNum[ 6 ] = "RF32_15";
	resourceNum[ 7 ] = "RF32_16";
	LoadEnums( RF_GDT_PR_PORTB_NUM, resourceNum );

	resourceNum[ 0 ] = "RF32_17";
	resourceNum[ 1 ] = "RF32_18";
	resourceNum[ 2 ] = "RF32_19";
	resourceNum[ 3 ] = "RF32_20";
	resourceNum[ 4 ] = "RF32_21";
	resourceNum[ 5 ] = "RF32_22";
	resourceNum[ 6 ] = "RF32_23";
	resourceNum[ 7 ] = "RF32_24";
	LoadEnums( RF_GDT_PR_PORTC_NUM, resourceNum );

	resourceNum[ 0 ] = "RF32_25";
	resourceNum[ 1 ] = "RF32_26";
	resourceNum[ 2 ] = "RF32_27";
	resourceNum[ 3 ] = "RF32_28";
	resourceNum[ 4 ] = "RF32_29";
	resourceNum[ 5 ] = "RF32_30";
	resourceNum[ 6 ] = "RF32_31";
	resourceNum[ 7 ] = "RF32_32";
	LoadEnums( RF_GDT_PR_PORTD_NUM, resourceNum );

	resourceNum.Resize( 33 );
	char		tempString[ 16 ];
	resourceNum[ 0 ] = "  ---";

	for ( int idx = 0; idx < 32; idx ++ )
	{
		sprintf( tempString, "RF32_%d", idx + 1 );
		resourceNum[ idx + 1 ] = tempString;
	}
	LoadEnums( RF_GDT_PR_GEN1_PM1,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM2,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM3,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN1_PM4,		resourceNum );

	LoadEnums( RF_GDT_PR_GEN2_PM1,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM2,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM3,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN2_PM4,		resourceNum );

	LoadEnums( RF_GDT_PR_GEN3_PM1,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM2,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM3,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN3_PM4,		resourceNum );
	
	LoadEnums( RF_GDT_PR_GEN4_PM1,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM2,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM3,		resourceNum );
	LoadEnums( RF_GDT_PR_GEN4_PM4,		resourceNum );

	LoadEnums( RF32_GDT_PR_LO_GEN_PM1,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM2,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM3,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM4,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM5,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM6,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM7,	resourceNum );
	LoadEnums( RF32_GDT_PR_LO_GEN_PM8,	resourceNum );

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

