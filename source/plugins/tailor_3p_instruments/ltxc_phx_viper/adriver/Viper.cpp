
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "include/Viper.h" // Assure can compile standalone

#include "include/ViperDiag.h"
#include "IDriver.h"
#include "AwgHsb/AwgHsb.h"
#include "AwgHsb/AwgHsbBoard.h"
#include "DspHs/DigHs.h"
#include "InitTester.h"
#include "StepBusIo.h"
#include "include/PHX_RF32_ADAPTER.h"
#include "include/PHX_VIPER_TOPHAT.h"
#if 0
#include "cosmlib/xml/XmlParser.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/SitelessHwResource.h"
#endif
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "tailor/config/infrastructure/TailorHwInterface.h"
#include "dev/PinSupport.h"

#include <math.h>
#include <iomanip>

#include "dev/UTLDriverManager.h"
#include "dev/UTLDriver.h"
#include "dev/UTLPropertyManager.h"
#include "dev/UTLWaveformManager.h"
#include "dev/UnisonGDTSupport.h"

using namespace LTXC;

utl_IPinML 		viperPins;
PinML 			swgHsbPins;
PinML 			swgHsbIPins;
PinML 			swgHsbQPins;
PinML 			digHsbPins;
PinML 			digHsbIPins;
PinML 			digHsbQPins;

namespace UTL
{
	enum	VIPER_GDT_PR			//	properties
	{
		VIPER_GDT_PR_SOURCE_RF_FREQ,
		VIPER_GDT_PR_SOURCE_LEVEL,
		VIPER_GDT_PR_SOURCE_I_ARRAY,
		VIPER_GDT_PR_SOURCE_Q_ARRAY,
		VIPER_GDT_PR_SOURCE_SAMPLE_RATE,
		VIPER_GDT_PR_SWG_FILTER,
		VIPER_GDT_PR_SOURCE_WAVEFORM,
		VIPER_GDT_PR_SOURCE_LOOPS,
		VIPER_GDT_PR_SOURCE_RELOAD,

		VIPER_GDT_PR_MEASURE_RF_FREQ,
		VIPER_GDT_PR_MEASURE_RANGE,
		VIPER_GDT_PR_MEASURE_SAMPLE_RATE,
		VIPER_GDT_PR_MEASURE_LO_OFFSET,
		VIPER_GDT_PR_MEASURE_NUM_SAMPLES,
		VIPER_GDT_PR_DSP_FILTER,
		VIPER_GDT_PR_MEASURE_UTP_AVG,
		VIPER_GDT_PR_MEASURE_DDC_LO_FREQ,
		VIPER_GDT_PR_MEASURE_MOD_MODE,

		VIPER_GDT_PR_REF_CLOCK_1,
		VIPER_GDT_PR_REF_CLOCK_2,
		VIPER_GDT_PR_TX_CLOCK,
		VIPER_GDT_PR_RX_CLOCK,

		VIPER_GDT_PR_CONNECTION_MODE,
		VIPER_GDT_PR_MODULATION_MODE,

		VIPER_GDT_PR_SWG_TO_TX_I,
		VIPER_GDT_PR_EXT_TO_TX_I,
		VIPER_GDT_PR_SWG_TO_DUT_I,
		VIPER_GDT_PR_DIG_TO_RX_I,
		VIPER_GDT_PR_EXT_TO_RX_I,
		VIPER_GDT_PR_DIG_TO_DUT_I,
		VIPER_GDT_PR_SWG_TO_TX_Q,
		VIPER_GDT_PR_EXT_TO_TX_Q,
		VIPER_GDT_PR_SWG_TO_DUT_Q,
		VIPER_GDT_PR_DIG_TO_RX_Q,
		VIPER_GDT_PR_EXT_TO_RX_Q,
		VIPER_GDT_PR_DIG_TO_DUT_Q,

		VIPER_GDT_PR_RF_CAL_FREQUENCY,
		VIPER_GDT_PR_IF_CAL_FREQUENCY,
		VIPER_GDT_PR_RF_CAL_FACTOR,
		VIPER_GDT_PR_IF_CAL_FACTOR,

		VIPER_GDT_PR_TX_VGA_LEVEL,
		VIPER_GDT_PR_RX_VGA_RANGE,
		VIPER_GDT_PR_SWG_I_SLOT_CHAN,
		VIPER_GDT_PR_SWG_Q_SLOT_CHAN,
		VIPER_GDT_PR_DIG_I_SLOT_CHAN,
		VIPER_GDT_PR_DIG_Q_SLOT_CHAN,

		NUM_VIPER_GDT_PROPERTIES
	};

	enum	VIPER_GDT_OP			//	operations
	{
		VIPER_GDT_OP_SET_SOURCE,
		VIPER_GDT_OP_SET_CW_SOURCE,
		VIPER_GDT_OP_START_SOURCE,
		VIPER_GDT_OP_STOP_SOURCE,
		VIPER_GDT_OP_SET_MEASURE,
		VIPER_GDT_OP_SET_CW_MEASURE,
		VIPER_GDT_OP_START_MEASURE,
		VIPER_GDT_OP_STOP_MEASURE,
		VIPER_GDT_OP_TERMINATE_CLOCKS,
		VIPER_GDT_OP_CONNECT,
		VIPER_GDT_OP_DISCONNECT,
		VIPER_GDT_OP_INITIALIZE,
		NUM_VIPER_GDT_OPERATIONS
	};

}

	typedef	std::map< int, std::map< int, double > >  SavedDouble;
	typedef	std::map< int, std::map< int, int    > >  SavedInt;
	typedef	std::map< int, std::map< int, bool   > >  SavedBool;
	typedef	std::map< int, std::map< int, VIPER_ModModeS  > >  SavedMode;

	SavedDouble 		m_SrcFreqChan;
	SavedDouble 		m_MeasFreqChan;

	SavedDouble 		m_SrcRfFreq;
	SavedDouble 		m_SrcSampleRate;
	SavedDouble 		m_SrcLevel;
	SavedDouble 		m_SrcFilter;
	SavedInt 			m_SrcLoops;
	UTL::StringS		m_Waveform[ 3 ];
	SavedBool			m_SwgReload;

	SavedDouble 		m_MeasRfFreq;
	SavedDouble 		m_MeasRange;
	SavedDouble 		m_MeasSampleRate;
	SavedDouble 		m_MeasLoOffset;
	SavedInt 			m_NumSamples;
	SavedDouble 		m_DspFilter;
	SavedInt 			m_UtpAverage;
	SavedDouble 		m_DdcLoFreq;
	SavedMode 			m_MeasModMode;

	SavedInt 			m_SwgConn;
	SavedInt 			m_SwgMod;

	SavedInt 			m_DigConn;
	SavedInt 			m_DigMod;

	SavedDouble 		m_RfCalFrequency;
	SavedDouble 		m_IfCalFrequency;

namespace
{
	extern	unsigned int	GetOutputLevelReg(int slot, int chan);
	extern	unsigned int	GetInputRangeReg (int slot, int chan);

	const	StringS	MeasureWaveform	= "myViperWave";
}

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class VIPER_GDT_Instrument
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class VIPER_GDT_Instrument : public UTL_GDT_INSTRUMENT
  {
  
    public:
  
		VIPER_GDT_Instrument( int hw_type )  
			: UTL_GDT_INSTRUMENT( "VIPER", hw_type ), 
			ResourceManager( NULL ), 
			WaveformManager( NULL ), 
			pUDM( NULL ), pAWG( NULL ), pDIG( NULL )
		{ 
		}
  
		~VIPER_GDT_Instrument()
		{
		}

		int     Initialize      ( void );

		void    GetProperties   ( const PinML& pins );
		void    CheckProperties ( const PinM&  pin );
		void    ApplyProperties ( const PinM&  pin );
		void    DoOperation     ( const PinML& pins, int operation );
 
		virtual	void 	InitializeSpecific( void );

		UTL_DRIVER	*GetAwgDriver( ) { return pAWG; }
		UTL_DRIVER	*GetDigDriver( ) { return pDIG; }

	private : 

		UTL_RESOURCE_MANAGER *ResourceManager;
		UTL_WAVEFORM_MANAGER *WaveformManager;
		UTL_DRIVER_MANAGER	 *pUDM;
		UTL_DRIVER			 *pAWG;
		UTL_DRIVER			 *pDIG;

  };
  
class VIPER_GDT_Instrument *viperGDTInstrument = NULL;

VIPER_GDT_Instrument *GetViperGDTInstrument( int hwType )
{
	return new VIPER_GDT_Instrument( hwType );
}

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_GDT_Instrument::Initialize() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
int VIPER_GDT_Instrument::Initialize( void )
{	
	ResourceManager = UTL_RESOURCE_MANAGER::instance();
	WaveformManager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
	pUDM 			= UTL_DRIVER_MANAGER::GetDriverManager();
	pAWG 			= pUDM->GetDriver( "awghsb" );
	pDIG 			= pUDM->GetDriver( "dighsb" );

#ifdef SHOW_RESOURCES
	std::cout << "\t ###### pUDM : " << pUDM << std::endl;
	std::cout << "\t        pWFM : " << WaveformManager << std::endl;
	std::cout << "\t        pAWG : " << pAWG << std::endl;
	std::cout << "\t        pDIG : " << pDIG << std::endl;
#endif

	////////////////////////////////////////////////////////////////////////////////////////////
	//
	//	NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to NOT.
	//
	//	UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
	//
	// Create and register properties by specifying an ID, name, type, 
	// units, editable flag and optional tool tip and property check flags.
	//
	////////////////////////////////////////////////////////////////////////////////////////////

	//	Ref Clock Values
	RegisterProperty( VIPER_GDT_PR_REF_CLOCK_1,			new UTL_GDT_PROPERTY( "RefClock1",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"Reference Clock 1",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_REF_CLOCK_2,			new UTL_GDT_PROPERTY( "RefClock2",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"Reference Clock 2",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_TX_CLOCK,			new UTL_GDT_PROPERTY( "TxClock",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	false,	"TX Clock",					 false  ) );
	RegisterProperty( VIPER_GDT_PR_RX_CLOCK,			new UTL_GDT_PROPERTY( "RxClock",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	false,	"RX Clock",					 false  ) );
  
	//	Source Values
	RegisterProperty( VIPER_GDT_PR_SOURCE_RF_FREQ,		new UTL_GDT_PROPERTY( "SrcRfFreq",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"RF Frequency for Source",	 true  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_LEVEL,		new UTL_GDT_PROPERTY( "SrcLevel",		GDT_PROPERTY_TYPE_FLOAT, 	"dB",	true,	"Level for Source",			 true  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_I_ARRAY,		new UTL_GDT_PROPERTY( "SrcIArray",		GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"I Data Array",				 false  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_Q_ARRAY,		new UTL_GDT_PROPERTY( "SrcQArray",		GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Q Data Array",				 false  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_SAMPLE_RATE,	new UTL_GDT_PROPERTY( "SrcSampleRate",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"Source Sample Rate",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_SWG_FILTER,			new UTL_GDT_PROPERTY( "SrcSwgFilter",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"SWG Filter",				 true  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_WAVEFORM,		new UTL_GDT_PROPERTY( "SrcWaveform",	GDT_PROPERTY_TYPE_STRING, 	NULL,	true,	"Source Waveform",			 true  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_LOOPS, 		new UTL_GDT_PROPERTY( "SrcLoops",		GDT_PROPERTY_TYPE_UINT,	 	NULL,	true,	"Number of Waveform Loops",	 true  ) );
	RegisterProperty( VIPER_GDT_PR_SOURCE_RELOAD, 		new UTL_GDT_PROPERTY( "SrcReload",		GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	true,	"Source Waveform Reload",	 true  ) );
  
	//	Measure Values
	RegisterProperty( VIPER_GDT_PR_MEASURE_RF_FREQ,		new UTL_GDT_PROPERTY( "MsrRfFreq",		GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"RF Frequency for Source",	 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_RANGE,		new UTL_GDT_PROPERTY( "MsrLevel",		GDT_PROPERTY_TYPE_FLOAT, 	"dB",	true,	"Level for Source",			 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_SAMPLE_RATE,	new UTL_GDT_PROPERTY( "MsrSampleRate",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"Measure Sample Rate",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_LO_OFFSET,	new UTL_GDT_PROPERTY( "MsrLoOffset",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"Measure LO Offset",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_NUM_SAMPLES,	new UTL_GDT_PROPERTY( "MsrNumSamples",	GDT_PROPERTY_TYPE_UINT,	 	NULL,	true,	"Number of Samples",		 true  ) );
	RegisterProperty( VIPER_GDT_PR_DSP_FILTER,			new UTL_GDT_PROPERTY( "MsrDspFilter",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"DSP Filter",				 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_UTP_AVG,		new UTL_GDT_PROPERTY( "MsrUtpAverages",	GDT_PROPERTY_TYPE_UINT,	 	NULL,	true,	"Number of UTP Averages",	 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ,	new UTL_GDT_PROPERTY( "MsrDdcLoFreq",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"DDC LO Frequency",			 true  ) );
	RegisterProperty( VIPER_GDT_PR_MEASURE_MOD_MODE,	new UTL_GDT_PROPERTY( "MsrModMode",		GDT_PROPERTY_TYPE_ENUM, 	NULL,	true,	"Measure Modulation Mode",	 true  ) );
  
	//	Connection Values
	RegisterProperty( VIPER_GDT_PR_CONNECTION_MODE,		new UTL_GDT_PROPERTY( "ConnMode",		GDT_PROPERTY_TYPE_ENUM, 	NULL,	true,	"Connection Mode",			 true  ) );
	RegisterProperty( VIPER_GDT_PR_MODULATION_MODE,		new UTL_GDT_PROPERTY( "ModMode",		GDT_PROPERTY_TYPE_ENUM, 	NULL,	true,	"Modulation Mode",			 true  ) );

	RegisterProperty( VIPER_GDT_PR_SWG_TO_TX_I,			new UTL_GDT_PROPERTY( "Relay_I_TX2AWG",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : SWG to TX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_EXT_TO_TX_I,			new UTL_GDT_PROPERTY( "Relay_I_TX2EXT",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : EXT to TX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_SWG_TO_DUT_I,		new UTL_GDT_PROPERTY( "Relay_I_AWG2DUT",GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : SWG to DUT Connection", false  ) );

	RegisterProperty( VIPER_GDT_PR_SWG_TO_TX_Q,			new UTL_GDT_PROPERTY( "Relay_Q_TX2AWG",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : SWG to TX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_EXT_TO_TX_Q,			new UTL_GDT_PROPERTY( "Relay_Q_TX2EXT",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : EXT to TX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_SWG_TO_DUT_Q,		new UTL_GDT_PROPERTY( "Relay_Q_AWG2DUT",GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : SWG to DUT Connection", false  ) );

	RegisterProperty( VIPER_GDT_PR_DIG_TO_RX_I,			new UTL_GDT_PROPERTY( "Relay_I_RX2DIG",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : DIG to RX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_EXT_TO_RX_I,			new UTL_GDT_PROPERTY( "Relay_I_RX2EXT",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : EXT to RX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_DIG_TO_DUT_I,		new UTL_GDT_PROPERTY( "Relay_I_DIG2DUT",GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"I : DIG to DUT Connection", false  ) );

	RegisterProperty( VIPER_GDT_PR_DIG_TO_RX_Q,			new UTL_GDT_PROPERTY( "Relay_Q_RX2DIG",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : DIG to RX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_EXT_TO_RX_Q,			new UTL_GDT_PROPERTY( "Relay_Q_RX2EXT",	GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : EXT to RX Connection",	 false  ) );
	RegisterProperty( VIPER_GDT_PR_DIG_TO_DUT_Q,		new UTL_GDT_PROPERTY( "Relay_Q_DIG2DUT",GDT_PROPERTY_TYPE_BOOLEAN, 	NULL,	false,	"Q : DIG to DUT Connection", false  ) );

	RegisterProperty( VIPER_GDT_PR_RF_CAL_FREQUENCY,	new UTL_GDT_PROPERTY( "RF_Frequency",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"RF Calibration Frequency" , true ) );
	RegisterProperty( VIPER_GDT_PR_IF_CAL_FREQUENCY,	new UTL_GDT_PROPERTY( "IF_Frequency",	GDT_PROPERTY_TYPE_FLOAT, 	"Hz",	true,	"IF Calibration Frequency" , true ) );
	RegisterProperty( VIPER_GDT_PR_RF_CAL_FACTOR,		new UTL_GDT_PROPERTY( "RfCalFactor",	GDT_PROPERTY_TYPE_FLOAT, 	NULL,	false,	"RF Calibration Factor" ,	 false ) );
	RegisterProperty( VIPER_GDT_PR_IF_CAL_FACTOR,		new UTL_GDT_PROPERTY( "IfCalFactor",	GDT_PROPERTY_TYPE_FLOAT, 	NULL,	false,	"IF Calibration Factor" ,	 false ) );

	RegisterProperty( VIPER_GDT_PR_TX_VGA_LEVEL,		new UTL_GDT_PROPERTY( "TX_VGA_LEVEL",	GDT_PROPERTY_TYPE_UINT, 	NULL,	false,	"TX VGA Level" ,			 false ) );
	RegisterProperty( VIPER_GDT_PR_RX_VGA_RANGE,		new UTL_GDT_PROPERTY( "RX_VGA_RANGE",	GDT_PROPERTY_TYPE_UINT, 	NULL,	false,	"RX VGA Range" ,			 false ) );

	RegisterProperty( VIPER_GDT_PR_SWG_I_SLOT_CHAN,		new UTL_GDT_PROPERTY( "SWGI_SlotChan",	GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Slot/Channel for SWG - I" , false ) );
	RegisterProperty( VIPER_GDT_PR_SWG_Q_SLOT_CHAN,		new UTL_GDT_PROPERTY( "SWGQ_SlotChan",	GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Slot/Channel for SWG - Q" , false ) );
	RegisterProperty( VIPER_GDT_PR_DIG_I_SLOT_CHAN,		new UTL_GDT_PROPERTY( "DIGI_SlotChan",	GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Slot/Channel for DIG - I" , false ) );
	RegisterProperty( VIPER_GDT_PR_DIG_Q_SLOT_CHAN,		new UTL_GDT_PROPERTY( "DIGQ_SlotChan",	GDT_PROPERTY_TYPE_STRING, 	NULL,	false,	"Slot/Channel for DIG - Q" , false ) );

	RegisterOperation( VIPER_GDT_OP_SET_SOURCE,			new UTL_GDT_OPERATION( "SetSource" 		) 	);
	RegisterOperation( VIPER_GDT_OP_SET_CW_SOURCE,		new UTL_GDT_OPERATION( "SetCWSource *" 	) 	);
	RegisterOperation( VIPER_GDT_OP_START_SOURCE,		new UTL_GDT_OPERATION( "Start Source" 	) 	);
	RegisterOperation( VIPER_GDT_OP_STOP_SOURCE,		new UTL_GDT_OPERATION( "Stop Source" 	) 	);
	RegisterOperation( VIPER_GDT_OP_SET_MEASURE,		new UTL_GDT_OPERATION( "SetMeasure" 	) 	);
	RegisterOperation( VIPER_GDT_OP_SET_CW_MEASURE,		new UTL_GDT_OPERATION( "SetCWMeasure *" ) 	);
	RegisterOperation( VIPER_GDT_OP_START_MEASURE,		new UTL_GDT_OPERATION( "Start Measure" 	) 	);
	RegisterOperation( VIPER_GDT_OP_STOP_MEASURE,		new UTL_GDT_OPERATION( "Stop Measure" 	) 	);
	RegisterOperation( VIPER_GDT_OP_TERMINATE_CLOCKS,	new UTL_GDT_OPERATION( "Terminate All Clocks" ) );
	RegisterOperation( VIPER_GDT_OP_CONNECT,			new UTL_GDT_OPERATION( "Connect" 		) 	);
	RegisterOperation( VIPER_GDT_OP_DISCONNECT,			new UTL_GDT_OPERATION( "Disconnect" 	) 	);
	RegisterOperation( VIPER_GDT_OP_INITIALIZE,			new UTL_GDT_OPERATION( "Initialize" 	) 	);

	InitializeSpecific();

	return 0;
}

void    VIPER_GDT_Instrument::GetProperties   ( const PinML& pins )
{
#if 0
	printf( "\n *****     Calling VIPER GDT GetProperties() :  Pins = " );
	pins.Print();
#endif

	static	bool	firstPass( true );

	int				npins 	= pins.GetNumPins();
	const SiteIter 	isite 	= ActiveSites.Begin();			//	only one site at a time passes into GetProperties

	// Source RF frequency
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_RF_FREQ ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_RF_FREQ exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( firstPass )
			{
				FloatM  sourceFreq	 = Viper::GetCarrierFrequency( pins[ pin_index ] );
				SetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_RF_FREQ, pin_index, *isite, sourceFreq[ *isite ] );
			}
			else
			{
				int		slot	= (*i_pin).GetBoardSlot();
				int		chan	= (*i_pin).GetBoardChannel();
				double	srcRfFreq = m_SrcRfFreq[ slot ][ chan ];
				SetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_RF_FREQ, pin_index, *isite, srcRfFreq);
			}
		}
	}

	// source level
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_LEVEL ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_LEVEL exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( firstPass )
			{
				FloatM  sourceLevel	 = Viper::GetLevel( pins[ pin_index ] );
				SetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_LEVEL, pin_index, *isite, sourceLevel[ *isite ] );
			}
			else
			{
				int		slot	= (*i_pin).GetBoardSlot();
				int		chan	= (*i_pin).GetBoardChannel();
				double	sourceLevel	= m_SrcLevel[ slot ][ chan ];
				SetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_LEVEL, pin_index, *isite, sourceLevel );
			}
		}
	}

	// Source Sample Rate
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_SAMPLE_RATE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_SAMPLE_RATE exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			double	sampleRate 	= m_SrcSampleRate[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_SAMPLE_RATE, pin_index, *isite, sampleRate );
		}
	}

	// SWG Filter
	//
	if( PropertyExists( VIPER_GDT_PR_SWG_FILTER ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SWG_FILTER exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot		= (*i_pin).GetBoardSlot();
			int		chan		= (*i_pin).GetBoardChannel();
			double	swgFilter 	= m_SrcFilter[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_SWG_FILTER, pin_index, *isite, swgFilter );
		}
	}

	// Waveform
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_WAVEFORM ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_WAVEFORM exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int			chan	 = (*i_pin).GetBoardChannel();
			StringS		waveform = m_Waveform[ chan ];
			SetPropertyValueStringS( VIPER_GDT_PR_SOURCE_WAVEFORM, pin_index, *isite, waveform );
		}
	}

	// Loops
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_LOOPS ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_LOOPS exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int	slot		= (*i_pin).GetBoardSlot();
			int	chan		= (*i_pin).GetBoardChannel();
			int	swgLoops 	= m_SrcLoops[ slot ][ chan ];
			SetPropertyValueUnsignedS( VIPER_GDT_PR_SOURCE_LOOPS, pin_index, *isite, swgLoops );
		}
	}

	// Reload
	//
	if( PropertyExists( VIPER_GDT_PR_SOURCE_RELOAD ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SOURCE_RELOAD exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int	slot	= (*i_pin).GetBoardSlot();
			int	chan	= (*i_pin).GetBoardChannel();
			int	reload 	= m_SwgReload[ slot ][ chan ];
			SetPropertyValueBoolS( VIPER_GDT_PR_SOURCE_RELOAD, pin_index, *isite, reload );
		}
	}

	// Measure RF frequency
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_RF_FREQ ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_RF_FREQ exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			double	rfFreq 	= m_MeasRfFreq[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RF_FREQ, pin_index, *isite, rfFreq );
		}
	}

	// measure range
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_RANGE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_RANGE exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( firstPass )
			{
				FloatM  measRange	 = Viper::GetRange( pins[ pin_index ] );
				SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RANGE, pin_index, *isite, measRange[ *isite ] );
			}
			else
			{
				int		slot	= (*i_pin).GetBoardSlot();
				int		chan	= (*i_pin).GetBoardChannel();
				double	measRange 	= m_MeasRange[ slot ][ chan ];
				SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RANGE, pin_index, *isite, measRange );
			}
		}
	}

	// Measure Sample Rate
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_SAMPLE_RATE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_SAMPLE_RATE exists\n" );

		UTL_DSP_WAVEFORM	*waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformManager->FindWaveform( MeasureWaveform )); 
		FloatM				sampleRate = ( waveform != NULL ) ? waveform->GetSampleRate() : 0.0; 
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_SAMPLE_RATE, pin_index, *isite, sampleRate[ *isite ] );
		}
	}

	// LO Frequency 
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_LO_OFFSET ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_LO_OFFSET exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( firstPass )
			{
				FloatM  loFreq	 = Viper::GetLoFrequency( pins[ pin_index ] );
				SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_LO_OFFSET, pin_index, *isite, loFreq[ *isite ] );
			}
			else
			{
				int		slot		= (*i_pin).GetBoardSlot();
				int		chan		= (*i_pin).GetBoardChannel();
				double	loOffset 	= m_MeasLoOffset[ slot ][ chan ];
				SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_LO_OFFSET, pin_index, *isite, loOffset );
			}
		}
	}

	// Number of Samples
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_NUM_SAMPLES ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_NUM_SAMPLES exists\n" );

		UTL_DSP_WAVEFORM	*waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformManager->FindWaveform( MeasureWaveform )); 
		UnsignedM			numSamples = ( waveform != NULL ) ? waveform->GetPoints() : 1; 
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueUnsignedS( VIPER_GDT_PR_MEASURE_NUM_SAMPLES, pin_index, *isite, numSamples[ *isite ] );
		}
	}

	// DSP Filter
	//
	if( PropertyExists( VIPER_GDT_PR_DSP_FILTER ) )
  	{
		//	printf( "\t VIPER_GDT_PR_DSP_FILTER exists\n" );

		UTL_DSP_WAVEFORM	*waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformManager->FindWaveform( MeasureWaveform )); 
		FloatM				filterFreq = ( waveform != NULL ) ? waveform->GetFilterFrequency() : 0.0; 
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueFloatS( VIPER_GDT_PR_DSP_FILTER, pin_index, *isite, filterFreq[ *isite ] );
		}
	}

	// UTP Averages
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_UTP_AVG ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_UTP_AVG exists\n" );

		UTL_DSP_WAVEFORM	*waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(WaveformManager->FindWaveform( MeasureWaveform )); 
		UnsignedM			utpAverages = ( waveform != NULL ) ? waveform->GetUTPAverages() : 1; 
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueUnsignedS( VIPER_GDT_PR_MEASURE_UTP_AVG, pin_index, *isite, utpAverages[ *isite ] );
		}
	}

	// DDC LO Freq
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_DDC_LO_FREQ exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot		= (*i_pin).GetBoardSlot();
			int		chan		= (*i_pin).GetBoardChannel();
			double	ddcLoFreq 	= m_DdcLoFreq[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ, pin_index, *isite, ddcLoFreq );
		}
	}

	// Measure Modulation Mode
	//
	if( PropertyExists( VIPER_GDT_PR_MEASURE_MOD_MODE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MEASURE_MOD_MODE exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			VIPER_ModModeS	modMode	= m_MeasModMode[ slot ][ chan ];
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_MOD_MODE (G)  : " );
			std::cout << GetPropertyValueIndexS( VIPER_GDT_PR_MEASURE_MOD_MODE, pins[ 0 ] ) << std::endl;
#endif
			SetPropertyValueIndexS( VIPER_GDT_PR_MEASURE_MOD_MODE, pin_index, *isite, modMode );
		}
	}

	// Reference Clock 1
	//
	if( PropertyExists( VIPER_GDT_PR_REF_CLOCK_1 ) )
  	{
		//	printf( "\t VIPER_GDT_PR_REF_CLOCK_1 exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			FloatM  refClock	 = Viper::GetRefClockFrequency( pins[ pin_index ], VIPER_REFCLK_1 );
			SetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_1, pin_index, *isite, refClock[ *isite ] );
		}
	}

	// Reference Clock 2
	//
	if( PropertyExists( VIPER_GDT_PR_REF_CLOCK_2 ) )
  	{
		//	printf( "\t VIPER_GDT_PR_REF_CLOCK_2 exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			FloatM  refClock	 = Viper::GetRefClockFrequency( pins[ pin_index ], VIPER_REFCLK_2 );
			SetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_2, pin_index, *isite, refClock[ *isite ] );
		}
	}

	// TX Clock
	//
	if( PropertyExists( VIPER_GDT_PR_TX_CLOCK ) )
  	{
		//	printf( "\t VIPER_GDT_PR_TX_CLOCK exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int	slot		= (*i_pin).GetBoardSlot();
			int	chan		= (*i_pin).GetBoardChannel();
			double	clock 	= m_SrcFreqChan[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_TX_CLOCK, pin_index, *isite, clock );
		}
	}

	// RX Clock
	//
	if( PropertyExists( VIPER_GDT_PR_RX_CLOCK ) )
  	{
		//	printf( "\t VIPER_GDT_PR_RX_CLOCK exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int	slot		= (*i_pin).GetBoardSlot();
			int	chan		= (*i_pin).GetBoardChannel();
			double	clock 	= m_MeasFreqChan[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_RX_CLOCK, pin_index, *isite, clock );
		}
	}

	// Connect mode
	//
	if( PropertyExists( VIPER_GDT_PR_CONNECTION_MODE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_CONNECTION_MODE exists\n" );

#if 0
		VIPER_ConnectModeM1D  txConnMode;
		VIPER_ConnectModeM1D  rxConnMode;
		Viper::GetConnectMode( pins[ 0 ], txConnMode, rxConnMode );
#endif
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( -1 == GetPropertyValueIntS( VIPER_GDT_PR_CONNECTION_MODE, pins[ 0 ] ) )
			{
				SetPropertyValueIntS( VIPER_GDT_PR_CONNECTION_MODE, pin_index, *isite, VIPER_Disconnected );
			}
		}
	}

	// Modulation mode
	//
	if( PropertyExists( VIPER_GDT_PR_MODULATION_MODE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_MODULATION_MODE exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( -1 == GetPropertyValueIntS( VIPER_GDT_PR_MODULATION_MODE, pins[ 0 ] ) )
			{
				SetPropertyValueIntS( VIPER_GDT_PR_MODULATION_MODE, pin_index, *isite, VIPER_I_Q );
			}
		}
	}

	if( PropertyExists( VIPER_GDT_PR_SWG_TO_TX_I ) && PropertyExists( VIPER_GDT_PR_EXT_TO_TX_I ) && PropertyExists( VIPER_GDT_PR_SWG_TO_DUT_I ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SWG_TO_TX_I exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			int		conn	= m_SwgConn[ slot ][ chan ];
			int		modMode	= m_SwgMod [ slot ][ chan ];
			if ( conn == VIPER_Disconnected )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_TX_I,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_TX_I,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_DUT_I, pin_index, *isite, 1 );
			}
			else if ( modMode != VIPER_Q )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_TX_I,  pin_index, *isite, (conn == VIPER_AWG_TO_TX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_TX_I,  pin_index, *isite, (conn == VIPER_EXT_TO_TX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_DUT_I, pin_index, *isite, (conn == VIPER_AWG_TO_DUT) ? 1 : 0 );
			}
		}
	}
	if( PropertyExists( VIPER_GDT_PR_SWG_TO_TX_Q ) && PropertyExists( VIPER_GDT_PR_EXT_TO_TX_Q ) && PropertyExists( VIPER_GDT_PR_SWG_TO_DUT_Q ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SWG_TO_TX_Q exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			int		conn	= m_SwgConn[ slot ][ chan ];
			int		modMode	= m_SwgMod [ slot ][ chan ];
			if ( conn == VIPER_Disconnected )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_TX_Q,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_TX_Q,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_DUT_Q, pin_index, *isite, 1 );
			}
			else if ( modMode != VIPER_I )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_TX_Q,  pin_index, *isite, (conn == VIPER_AWG_TO_TX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_TX_Q,  pin_index, *isite, (conn == VIPER_EXT_TO_TX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_SWG_TO_DUT_Q, pin_index, *isite, (conn == VIPER_AWG_TO_DUT) ? 1 : 0 );
			}
		}
	}
	if( PropertyExists( VIPER_GDT_PR_DIG_TO_RX_I ) && PropertyExists( VIPER_GDT_PR_EXT_TO_RX_I ) && PropertyExists( VIPER_GDT_PR_DIG_TO_DUT_I ) )
  	{
		//	printf( "\t VIPER_GDT_PR_DIG_TO_RX_I exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			int		conn	= m_DigConn[ slot ][ chan ];
			int		modMode	= m_DigMod [ slot ][ chan ];
			if ( conn == VIPER_Disconnected )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_RX_I,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_RX_I,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_DUT_I, pin_index, *isite, 1 );
			}
			else if ( modMode != VIPER_Q )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_RX_I,  pin_index, *isite, (conn == VIPER_DIG_TO_RX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_RX_I,  pin_index, *isite, (conn == VIPER_EXT_TO_RX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_DUT_I, pin_index, *isite, (conn == VIPER_DIG_TO_DUT) ? 1 : 0 );
			}
		}
	}
	if( PropertyExists( VIPER_GDT_PR_DIG_TO_RX_Q ) && PropertyExists( VIPER_GDT_PR_EXT_TO_RX_Q ) && PropertyExists( VIPER_GDT_PR_DIG_TO_DUT_Q ) )
  	{
		//	printf( "\t VIPER_GDT_PR_DIG_TO_RX_Q exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot	= (*i_pin).GetBoardSlot();
			int		chan	= (*i_pin).GetBoardChannel();
			int		conn	= m_DigConn[ slot ][ chan ];
			int		modMode	= m_DigMod [ slot ][ chan ];
			if ( conn == VIPER_Disconnected )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_RX_Q,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_RX_Q,  pin_index, *isite, 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_DUT_Q, pin_index, *isite, 1 );
			}
			else if ( modMode != VIPER_I )
			{
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_RX_Q,  pin_index, *isite, (conn == VIPER_DIG_TO_RX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_EXT_TO_RX_Q,  pin_index, *isite, (conn == VIPER_EXT_TO_RX)  ? 1 : 0 );
				SetPropertyValueBoolS( VIPER_GDT_PR_DIG_TO_DUT_Q, pin_index, *isite, (conn == VIPER_DIG_TO_DUT) ? 1 : 0 );
			}
		}
	}

	// RF Calibration Frequency
	//
	if( PropertyExists( VIPER_GDT_PR_RF_CAL_FREQUENCY ) )
  	{
		//	printf( "\t VIPER_GDT_PR_RF_CAL_FREQUENCY exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot		= (*i_pin).GetBoardSlot();
			int		chan		= (*i_pin).GetBoardChannel();
			double	rfCalFreq 	= m_RfCalFrequency[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FREQUENCY, pin_index, *isite, rfCalFreq );
		}
	}

	// IF Calibration Frequency
	//
	if( PropertyExists( VIPER_GDT_PR_IF_CAL_FREQUENCY ) )
  	{
		//	printf( "\t VIPER_GDT_PR_IF_CAL_FREQUENCY exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot		= (*i_pin).GetBoardSlot();
			int		chan		= (*i_pin).GetBoardChannel();
			double	ifCalFreq 	= m_IfCalFrequency[ slot ][ chan ];
			SetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FREQUENCY, pin_index, *isite, ifCalFreq );
		}
	}

	// RF Cal Factor
	//
	if( PropertyExists( VIPER_GDT_PR_RF_CAL_FACTOR ) )
  	{
		//	printf( "\t VIPER_GDT_PR_RF_CAL_FACTOR exists\n" );

		PinM	pin = pins[ 0];
		FloatM	rfFactor = Viper::ReadRFCalFactor( pin, GetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FREQUENCY, pin ) );
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FACTOR, pin_index, *isite, rfFactor[ *isite ] );
		}
	}

	// IF Cal Factor
	//
	if( PropertyExists( VIPER_GDT_PR_IF_CAL_FACTOR ) )
  	{
		//	printf( "\t VIPER_GDT_PR_IF_CAL_FACTOR exists\n" );

		PinM	pin = pins[ 0];
		FloatM	ifFactor = Viper::ReadIFCalFactor( pin, GetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FREQUENCY, pin ) );
		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			SetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FACTOR, pin_index, *isite, ifFactor[ *isite ] );
		}
	}

	// SWG - I slot/channel
	//
	if( PropertyExists( VIPER_GDT_PR_SWG_I_SLOT_CHAN ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SWG_I_SLOT_CHAN exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( *isite == SITE_1 )
				SetPropertyValueStringS( VIPER_GDT_PR_SWG_I_SLOT_CHAN, pin_index, *isite, swgHsbIPins[ 0 ].GetName() );
			if ( *isite == SITE_2 )
				SetPropertyValueStringS( VIPER_GDT_PR_SWG_I_SLOT_CHAN, pin_index, *isite, swgHsbIPins[ 1 ].GetName() );
		}
	}

	// SWG - Q slot/channel
	//
	if( PropertyExists( VIPER_GDT_PR_SWG_Q_SLOT_CHAN ) )
  	{
		//	printf( "\t VIPER_GDT_PR_SWG_Q_SLOT_CHAN exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( *isite == SITE_1 )
				SetPropertyValueStringS( VIPER_GDT_PR_SWG_Q_SLOT_CHAN, pin_index, *isite, swgHsbQPins[ 0 ].GetName() );
			if ( *isite == SITE_2 )
				SetPropertyValueStringS( VIPER_GDT_PR_SWG_Q_SLOT_CHAN, pin_index, *isite, swgHsbQPins[ 1 ].GetName() );
		}
	}

	// DIG - I slot/channel
	//
	if( PropertyExists( VIPER_GDT_PR_DIG_I_SLOT_CHAN ) )
  	{
		//	printf( "\t VIPER_GDT_PR_DIG_I_SLOT_CHAN exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( *isite == SITE_1 )
				SetPropertyValueStringS( VIPER_GDT_PR_DIG_I_SLOT_CHAN, pin_index, *isite, digHsbIPins[ 0 ].GetName() );
			if ( *isite == SITE_2 )
				SetPropertyValueStringS( VIPER_GDT_PR_DIG_I_SLOT_CHAN, pin_index, *isite, digHsbIPins[ 1 ].GetName() );
		}
	}

	// DIG - Q slot/channel
	//
	if( PropertyExists( VIPER_GDT_PR_DIG_Q_SLOT_CHAN ) )
  	{
		//	printf( "\t VIPER_GDT_PR_DIG_Q_SLOT_CHAN exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			if ( *isite == SITE_1 )
				SetPropertyValueStringS( VIPER_GDT_PR_DIG_Q_SLOT_CHAN, pin_index, *isite, digHsbQPins[ 0 ].GetName() );
			if ( *isite == SITE_2 )
				SetPropertyValueStringS( VIPER_GDT_PR_DIG_Q_SLOT_CHAN, pin_index, *isite, digHsbQPins[ 1 ].GetName() );
		}
	}

	// TX VGA Level
	//
	if( PropertyExists( VIPER_GDT_PR_TX_VGA_LEVEL ) )
  	{
		//	printf( "\t VIPER_GDT_PR_TX_VGA_LEVEL exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int			slot		= (*i_pin).GetBoardSlot();
			int			chan		= (*i_pin).GetBoardChannel();
			UnsignedS  	outputLevel = GetOutputLevelReg( slot, chan );
			SetPropertyValueUnsignedS( VIPER_GDT_PR_TX_VGA_LEVEL, pin_index, *isite, outputLevel );
		}
	}

	// RX VGA Range
	//
	if( PropertyExists( VIPER_GDT_PR_RX_VGA_RANGE ) )
  	{
		//	printf( "\t VIPER_GDT_PR_RX_VGA_RANGE exists\n" );

		const utl_IPinML	ipins = UTL_GetInternalPinML( pins );
		utl_IPinMLIter		i_pin = ipins.Begin();
		for ( int pin_index = 0; pin_index < npins; pin_index++, i_pin++ )
		{				
			int		slot		= (*i_pin).GetBoardSlot();
			int		chan		= (*i_pin).GetBoardChannel();
			UnsignedS  inputRange = GetInputRangeReg( slot, chan );
			SetPropertyValueUnsignedS( VIPER_GDT_PR_RX_VGA_RANGE, pin_index, *isite, inputRange );
		}
	}

	firstPass =  false;
}

void    VIPER_GDT_Instrument::CheckProperties ( const PinM&  pin )
{
#if 0
	printf( "\n *****     Calling VIPER GDT CheckProperties() :  Pins = " );
	pin.Print();
#endif

	const 	SiteIter 		isite 	= ActiveSites.Begin();			//	only one site at a time passes into GetProperties
	const 	utl_IPinML		ipin 	= UTL_GetInternalPinML( pin );
			utl_IPinMLIter	i_pin 	= ipin.Begin();
			int				slot	= (*i_pin).GetBoardSlot();
			int				chan	= (*i_pin).GetBoardChannel();

	if( PropertyExists( VIPER_GDT_PR_SOURCE_RF_FREQ ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_SOURCE_RF_FREQ,  pin ) )
		{
			m_SrcRfFreq[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_RF_FREQ, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_SOURCE_LEVEL ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_SOURCE_LEVEL,  pin ) )
		{
			m_SrcLevel[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_LEVEL, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_SOURCE_SAMPLE_RATE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_SOURCE_SAMPLE_RATE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_SOURCE_SAMPLE_RATE \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_SAMPLE_RATE, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_SWG_FILTER ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_SWG_FILTER,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_SWG_FILTER \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_SWG_FILTER, pin ) << std::endl;
#endif
			m_SrcFilter[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_SWG_FILTER, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_SOURCE_LOOPS ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_SOURCE_LOOPS,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_SOURCE_LOOPS \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_SOURCE_LOOPS, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_RF_FREQ ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_RF_FREQ,  pin ) )
		{
			m_MeasRfFreq[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RF_FREQ, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_RANGE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_RANGE,  pin ) )
		{
			m_MeasRange[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RANGE, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_SAMPLE_RATE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_SAMPLE_RATE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_SAMPLE_RATE \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_SAMPLE_RATE, pin ) << std::endl;
#endif
			m_MeasSampleRate[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_SAMPLE_RATE, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_LO_OFFSET ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_LO_OFFSET,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_LO_OFFSET \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_LO_OFFSET, pin ) << std::endl;
#endif
			m_MeasLoOffset[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_LO_OFFSET, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_NUM_SAMPLES ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_NUM_SAMPLES,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_NUM_SAMPLES \n" );
			std::cout << GetPropertyValueIntS( VIPER_GDT_PR_MEASURE_NUM_SAMPLES, pin ) << std::endl;
#endif
			m_NumSamples[ slot ][ chan ] = GetPropertyValueUnsignedS( VIPER_GDT_PR_MEASURE_NUM_SAMPLES, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_DSP_FILTER ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_DSP_FILTER,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_DSP_FILTER \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_DSP_FILTER, pin ) << std::endl;
#endif
			m_DspFilter[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_DSP_FILTER, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_UTP_AVG ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_UTP_AVG,  pin ) )
		{
			UnsignedS 	utpAvg 	= GetPropertyValueUnsignedS( VIPER_GDT_PR_MEASURE_UTP_AVG, pin );
			m_UtpAverage[ slot ][ chan ] = utpAvg;
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_DDC_LO_FREQ \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ, pin ) << std::endl;
#endif
			m_DdcLoFreq[ slot ][ chan ] = GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ, pin );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_MOD_MODE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_MOD_MODE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_MOD_MODE (C)  : " );
			std::cout << GetPropertyValueIndexS( VIPER_GDT_PR_MEASURE_MOD_MODE, pin ) << std::endl;
#endif
			m_MeasModMode[ slot ][ chan ] = (VIPER_ModModeS)GetPropertyValueIndexS( VIPER_GDT_PR_MEASURE_MOD_MODE, pin );
		}
	}

}

//	for now, make UTL_GDT_SYNTAX a no op until actual implementation gets done
//
#define		UTL_GDT_SYNTAX0( func ) 				func(  )
#define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
#define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )

void    VIPER_GDT_Instrument::ApplyProperties ( const PinM&  pin )
{
#if 0
	printf( "\n *****     Calling VIPER GDT ApplyProperties() :  Pins = " );
	pin.Print();
#endif

	const 	SiteIter 		isite 	= ActiveSites.Begin();			//	only one site at a time passes into GetProperties
	const 	utl_IPinML		ipin 	= UTL_GetInternalPinML( pin );
			utl_IPinMLIter	i_pin 	= ipin.Begin();
			int				slot	= (*i_pin).GetBoardSlot();
			int				chan	= (*i_pin).GetBoardChannel();

	if( PropertyExists( VIPER_GDT_PR_REF_CLOCK_1 ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_REF_CLOCK_1,  pin ) )
		{
			Viper::SetRefClock( pin, VIPER_REFCLK_1, GetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_1, pin ) );
#if 0
			printf( "\t\t VIPER_GDT_PR_REF_CLOCK_1 \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_1, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_REF_CLOCK_2 ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_REF_CLOCK_2,  pin ) )
		{
			Viper::SetRefClock( pin, VIPER_REFCLK_2, GetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_2, pin ) );
#if 0
			printf( "\t\t VIPER_GDT_PR_REF_CLOCK_2 \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_REF_CLOCK_2, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_RF_CAL_FREQUENCY ) && PropertyExists( VIPER_GDT_PR_RF_CAL_FACTOR ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_RF_CAL_FREQUENCY,  pin ) )
		{
			double	rfCalFreq = GetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FREQUENCY, pin );
			FloatM	calFactor = Viper::ReadRFCalFactor( pin, GetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FREQUENCY, pin ) );
#if 0
			printf( "\t\t VIPER_GDT_PR_RF_CAL_FREQUENCY  :: " );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_RF_CAL_FREQUENCY, pin );
			std::cout << " ::  CalFactor : " << calFactor << "\n";
#endif
			m_RfCalFrequency[ slot ][ chan ] = rfCalFreq;
			SetPropertyValueFloatM( VIPER_GDT_PR_RF_CAL_FACTOR, pin, calFactor );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_IF_CAL_FREQUENCY ) && PropertyExists( VIPER_GDT_PR_IF_CAL_FACTOR ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_IF_CAL_FREQUENCY,  pin ) )
		{
			double	ifCalFreq = GetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FREQUENCY, pin );
			FloatM	calFactor = Viper::ReadIFCalFactor( pin, GetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FREQUENCY, pin ) );
#if 0
			printf( "\t\t VIPER_GDT_PR_IF_CAL_FREQUENCY  :: " );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_IF_CAL_FREQUENCY, pin );
			std::cout << " ::  CalFactor : " << calFactor << "\n";
#endif
			m_IfCalFrequency[ slot ][ chan ] = ifCalFreq;
			SetPropertyValueFloatM( VIPER_GDT_PR_IF_CAL_FACTOR, pin, calFactor );
		}
	}

	if( PropertyExists( VIPER_GDT_PR_CONNECTION_MODE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_CONNECTION_MODE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_CONNECTION_MODE \n" );
			std::cout << GetPropertyValueIntS( VIPER_GDT_PR_CONNECTION_MODE, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MODULATION_MODE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MODULATION_MODE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MODULATION_MODE \n" );
			std::cout << GetPropertyValueIntS( VIPER_GDT_PR_MODULATION_MODE, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_RF_FREQ ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_RF_FREQ,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_RF_FREQ \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RF_FREQ, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_RANGE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_RANGE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_RANGE \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_RANGE, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_SAMPLE_RATE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_SAMPLE_RATE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_SAMPLE_RATE \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_SAMPLE_RATE, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_LO_OFFSET ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_LO_OFFSET,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_LO_OFFSET \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_LO_OFFSET, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_NUM_SAMPLES ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_NUM_SAMPLES,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_NUM_SAMPLES \n" );
			std::cout << GetPropertyValueIntS( VIPER_GDT_PR_MEASURE_NUM_SAMPLES, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_DSP_FILTER ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_DSP_FILTER,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_DSP_FILTER \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_DSP_FILTER, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_UTP_AVG ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_UTP_AVG,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_UTP_AVG \n" );
			std::cout << GetPropertyValueUnsignedS( VIPER_GDT_PR_MEASURE_UTP_AVG, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_DDC_LO_FREQ \n" );
			std::cout << GetPropertyValueFloatS( VIPER_GDT_PR_MEASURE_DDC_LO_FREQ, pin ) << std::endl;
#endif
		}
	}

	if( PropertyExists( VIPER_GDT_PR_MEASURE_MOD_MODE ) )
	{
		if ( PropertyHasNewValue ( VIPER_GDT_PR_MEASURE_MOD_MODE,  pin ) )
		{
#if 0
			printf( "\t\t VIPER_GDT_PR_MEASURE_MOD_MODE (A)  : " );
			std::cout << GetPropertyValueIndexS( VIPER_GDT_PR_MEASURE_MOD_MODE, pin ) << std::endl;
#endif
		}
	}

}

void    VIPER_GDT_Instrument::DoOperation     ( const PinML& pins, int Operation )
{
#if 0
	printf( "\n *****     Calling VIPER GDT DoOperation( %d ) :  Pins = ", Operation );
	pins.Print();
	std::cout << "\t ####  Active Sites : " << ActiveSites << std::endl;
#endif


	const	PinM			pin 	= pins[ 0 ];
	const 	utl_IPinML		ipin 	= UTL_GetInternalPinML( pin );
			utl_IPinMLIter	i_pin 	= ipin.Begin();
			int				slot	= (*i_pin).GetBoardSlot();
			int				chan	= (*i_pin).GetBoardChannel();
	switch( Operation ) 
	{
		case VIPER_GDT_OP_CONNECT : 
			{
			int	conn = GetPropertyValueIntS( VIPER_GDT_PR_CONNECTION_MODE, pin );
			int mode = GetPropertyValueIntS( VIPER_GDT_PR_MODULATION_MODE, pin );
			Viper::Connect( pin, (VIPER_ConnectModeM)conn, (VIPER_ModModeM)mode );
			break; 
			}

		case VIPER_GDT_OP_DISCONNECT : 
			Viper::Disconnect( pin );
			break; 

		case VIPER_GDT_OP_SET_CW_SOURCE : 
			{
			FloatM		rfFreq 		= m_SrcRfFreq[ slot ][ chan ];
			FloatM		srcLevel 	= m_SrcLevel [ slot ][ chan ];
			FloatM		swgFilter 	= m_SrcFilter[ slot ][ chan ];
			Viper::SetCWSource( pin, rfFreq, srcLevel, swgFilter );
			break; 
			}

		case VIPER_GDT_OP_START_SOURCE : 
			Viper::StartSource( pin );
			break; 

		case VIPER_GDT_OP_STOP_SOURCE : 
			Viper::StopSource( pin );
			break; 

		case VIPER_GDT_OP_SET_MEASURE : 
			{
			FloatM			rfFreq 		= m_MeasRfFreq		[ slot ][ chan ];
			FloatM			measRange 	= m_MeasRange 		[ slot ][ chan ];
			FloatM			sampleRate 	= m_MeasSampleRate 	[ slot ][ chan ];
			FloatM			loOffset 	= m_MeasLoOffset 	[ slot ][ chan ];
			UnsignedS		numSamples	= m_NumSamples		[ slot ][ chan ];
			FloatM			dspFilter 	= m_DspFilter 		[ slot ][ chan ];
			UnsignedS		utpAverage	= m_UtpAverage		[ slot ][ chan ];
			FloatM			ddcLoFreq 	= m_DdcLoFreq 		[ slot ][ chan ];
			VIPER_ModModeS	modMode 	= m_MeasModMode		[ slot ][ chan ];
			Viper::SetMeasure( pin, rfFreq, measRange, sampleRate, loOffset, 
					numSamples, dspFilter, utpAverage, ddcLoFreq, modMode );
			break; 
			}

		case VIPER_GDT_OP_SET_CW_MEASURE : 
			{
			FloatM		rfFreq 		= m_MeasRfFreq[ slot ][ chan ];
			FloatM		measRange 	= m_MeasRange [ slot ][ chan ];
			UnsignedS	utpAverage	= m_UtpAverage[ slot ][ chan ];
			Viper::SetCWMeasure( pin, rfFreq, measRange, utpAverage );
			break; 
			}

		case VIPER_GDT_OP_START_MEASURE : 
			Viper::StartMeasure( pin );
			break; 

		case VIPER_GDT_OP_TERMINATE_CLOCKS :
			Viper::TerminateClock( pin, VIPER_REFCLK_1 );
			Viper::TerminateClock( pin, VIPER_REFCLK_2 );
			Viper::TerminateClock( pin, VIPER_TX	    );
			Viper::TerminateClock( pin, VIPER_RX	    );
			break;

		case VIPER_GDT_OP_INITIALIZE : 
			Viper::Initialize();
			break; 
	}


}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_GDT_Instrument::InitializeSpecific() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void VIPER_GDT_Instrument::InitializeSpecific( )
{	
#if 0
	printf( "\n *****     Calling VIPER GDT InitializeSpecific()\n" );
#endif

	// register all the GDT panels for the hardware type
	//
	RegisterPanel( "viper_tailor", 0,	new UTL_GDT_PANEL( "Viper System", "Viper.xml", "VIPER", GetHardwareType() ) ); 
	
	//	one port vector result type
	//
	StringS1D 	connectionType( 7 ) ;
	connectionType[ 0 ] = "DISCONNECT";
	connectionType[ 1 ] = "AWG_TO_TX";
	connectionType[ 2 ] = "DIG_TO_RX";
	connectionType[ 3 ] = "EXT_TO_TX";
	connectionType[ 4 ] = "EXT_TO_RX";
	connectionType[ 5 ] = "AWG_TO_DUT";
	connectionType[ 6 ] = "DIG_TO_DUT";
	LoadEnums( VIPER_GDT_PR_CONNECTION_MODE, connectionType );

	//	modulation mode
	//
	StringS1D 	modulationMode( 3 ) ;
	modulationMode[ 0 ] = "MOD_I";
	modulationMode[ 1 ] = "MOD_Q";
	modulationMode[ 2 ] = "MOD_I_Q";
	LoadEnums( VIPER_GDT_PR_MODULATION_MODE,  modulationMode );
	LoadEnums( VIPER_GDT_PR_MEASURE_MOD_MODE, modulationMode );
}

//	#define	SHOW_INIT_CLOCKS
//	#define	SHOW_CLOCKS
//	#define	SHOW_DCV
//	#define	WAVEGUIDE_DEBUG
//	#define	REGISTER_IO
//	#define	WG_TO
//	#define	DDS_TO
//	#define	VCO_DEBUG
//	#define	SOURCE_DEBUG
//	#define	MEASURE_DEBUG
//	#define	LEVEL_DEBUG
//	#define SHOW_RESOURCES

namespace
{
///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
void NormalizeToRss(FloatM1D& I_Array, FloatM1D& Q_Array)
{
   FloatM peak;
   peak = MATH.Max(MATH.Sqrt((I_Array * I_Array) + (Q_Array * Q_Array)));
   I_Array = I_Array / peak;
   Q_Array = Q_Array / peak;
}
void NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array)
{
   FloatS peak;
   peak = MATH.Max(MATH.Sqrt((I_Array * I_Array) + (Q_Array * Q_Array)));
   I_Array = I_Array / peak;
   Q_Array = Q_Array / peak;

}

void QuadraturePhaseCorrection(FloatM1D& I_Array, FloatM1D& Q_Array, FloatM phasedeg)
{
   if (phasedeg != 0.0)
   {
      I_Array = I_Array - Q_Array * MATH.Sin(MATH.Rad(phasedeg));
      Q_Array = Q_Array * MATH.Cos(MATH.Rad(phasedeg));
   }
}
void QuadraturePhaseCorrection(FloatS1D& I_Array, FloatS1D& Q_Array, FloatS phasedeg)
{

   if (phasedeg != 0.0)
   {
      I_Array = I_Array - Q_Array * MATH.Sin(MATH.Rad(phasedeg));
      Q_Array = Q_Array * MATH.Cos(MATH.Rad(phasedeg));
   }
}

IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    //int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));

    int NyquistBand =  ((int)(MATH.Abs(signal_freq)/Nyquist));

    if((NyquistBand % 2) == 0)
        //aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist); 
        aliasfreq = MATH.Abs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
        //aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());
         aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-MATH.Abs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
}

void SkewIQ(const FloatM1D& I_Array, FloatM1D& Q_Array, const FloatM& sample_rate, const FloatM& skew_seconds)
{
   UnsignedS 	array_size 	= I_Array.GetSize();
   FloatM 		slope 		= skew_seconds * (sample_rate / FloatM((unsigned)array_size)) * 2.0 * MATH.Rad(FloatM(180.0));
   FloatM 		offset 		= 0.0;                          //slope;
   FloatM1D 	phase_ramp(array_size / 2);

   phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

   FloatM1D 	cos_ary = MATH.Cos(phase_ramp);
   FloatM1D 	sin_ary = MATH.Sin(phase_ramp);
   FloatM1D 	cplx_ary(array_size);

   VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
   VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

   Q_Array 			= MATH.FFT(Q_Array);
   FloatM1D dc_nyq(2);
   dc_nyq.Slice(0, 1) = FloatM1D(Q_Array.Slice(0, 1));

   Q_Array 			= MATH.ComplexMultiply(Q_Array, cplx_ary);
   Q_Array.Slice(0, 1) = dc_nyq;
   Q_Array 			= MATH.InverseFFT(Q_Array);
}
void SkewIQ(const FloatS1D& I_Array, FloatS1D& Q_Array, const FloatS& sample_rate, const FloatS& skew_seconds)
{
   UnsignedS 	array_size 	= I_Array.GetSize();
   FloatS 		slope 		= skew_seconds * (sample_rate / FloatS((unsigned)array_size)) * 2.0 * MATH.Rad(FloatS(180.0));
   FloatS 		offset 		= 0.0;                                      //slope;
   FloatS1D 	phase_ramp(array_size / 2);

   phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

   FloatS1D 	cos_ary = MATH.Cos(phase_ramp);
   FloatS1D 	sin_ary = MATH.Sin(phase_ramp);
   FloatS1D 	cplx_ary(array_size);

   VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
   VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

   Q_Array 			= MATH.FFT(Q_Array);
   FloatS1D dc_nyq(2);
   dc_nyq.Slice(0, 1) = FloatS1D(Q_Array.Slice(0, 1));

   Q_Array 			= MATH.ComplexMultiply(Q_Array, cplx_ary);
   Q_Array.Slice(0, 1) = dc_nyq;
   Q_Array 			= MATH.InverseFFT(Q_Array);
}

///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////

void	AdjustOffsets(const PinM	pins, const	FloatS	offset)
{
   FloatS1D pVal, nVal;
   LTXC::VIPERDIAG.GetCompensationDacs(pins, pVal, nVal);

   LTXC::VIPERDIAG.SetCompensationDacs(pins, pVal[0] + offset, nVal[0] - offset);
}

///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////

const	unsigned long long	twoTo18th  			= (1 << 18);
const	double				ModGainStepSize 	= 1.25;     //	dB
const	double				MaxOutputLevel 		= 20.0;     //	dB
const	double				MinOutputLevel 		= MaxOutputLevel - (16 * ModGainStepSize);
const	double				MaxInputRange 		= 20.0;     //	dB
const	double				MinInputRange 		= MaxInputRange - (16 * ModGainStepSize);

std::map<double, unsigned> 	m_NToDividerMap;                //	valid for both transmitter and receiver
std::map<double, unsigned> 	m_FreqToVcoBandMap;             //	valid for both transmitter and receiver

unsigned int convertDouble2UInt(double fval, double rangeLsb)
{
   return static_cast<unsigned int>(fval / rangeLsb + 0.5);
}

const	double	DDS_DELAY_LSB(32.767e-3 / 32767.0);

// helper to return true if there are any pins of a given hwtype in the filtered pins
bool isAnyFilteredPin(utl_IPinML const& pins)
{
   bool isAnyPin = false;
   for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
   {
      isAnyPin = true;
   }
   return isAnyPin;
}

inline double  WaitForDDS(int slot, unsigned int  statusRegister, unsigned int watchBit, double maxTimeout)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	ddsDelay[128];
   snprintf(ddsDelay, sizeof(ddsDelay), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(ddsDelay);
   reg.setResource(currRes);

   timespec		ddsStart;
   timespec		ddsEnd;
   double 			totalTime = 0.0;
   unsigned short 	ddsStatus = 0;
   clock_gettime(CLOCK_REALTIME, &ddsStart);
   while ((ddsStatus = reg.read(statusRegister)) & watchBit)
   {
      clock_gettime(CLOCK_REALTIME, &ddsEnd);
      totalTime = (ddsEnd.tv_sec - ddsStart.tv_sec) + ((ddsEnd.tv_nsec - ddsStart.tv_nsec) * 1.0e-9);
      if (totalTime > maxTimeout)
      {
#ifdef DDS_TO
         printf("\t\t  DDS Time Out : %7.4f us\n", totalTime * 1.0e6);
#endif
         break;              // timed out
      }
   }
   return totalTime;
}

inline double  WaitForDDS(Core::Register& reg, unsigned int  statusRegister, unsigned int watchBit, double maxTimeout)
{
   timespec		ddsStart;
   timespec		ddsEnd;
   double 			totalTime = 0.0;
   unsigned short 	ddsStatus = 0;
   clock_gettime(CLOCK_REALTIME, &ddsStart);
   while ((ddsStatus = reg.read(statusRegister)) & watchBit)
   {
      clock_gettime(CLOCK_REALTIME, &ddsEnd);
      totalTime = (ddsEnd.tv_sec - ddsStart.tv_sec) + ((ddsEnd.tv_nsec - ddsStart.tv_nsec) * 1.0e-9);
      if (totalTime > maxTimeout)
      {
#ifdef DDS_TO
         printf("\t\t  DDS Time Out : %7.4f us\n", totalTime * 1.0e6);
#endif
         break;              // timed out
      }
   }
   return totalTime;
}

inline double  WaitForWaveGuide(Core::Register& reg, unsigned int  statusRegister, unsigned int watchBit, double maxTimeout)
{
   timespec		waveGuideStart;
   timespec		waveGuideEnd;
   double 			totalTime = 0.0;
   unsigned short 	waveGuideStatus = 0;
   clock_gettime(CLOCK_REALTIME, &waveGuideStart);
   while ((waveGuideStatus = reg.read(statusRegister)) & watchBit)
   {
      clock_gettime(CLOCK_REALTIME, &waveGuideEnd);
      totalTime = (waveGuideEnd.tv_sec - waveGuideStart.tv_sec) + ((waveGuideEnd.tv_nsec - waveGuideStart.tv_nsec) * 1.0e-9);
      if (totalTime > maxTimeout)
      {
#ifdef WG_TO
         printf("\t\t  WaveGuide Time Out : %7.4f us <reg>\n", totalTime * 1.0e6);
#endif
         break;              // timed out
      }
   }
   return totalTime;
}

inline double  WaitForWaveGuide(int slot, unsigned int  statusRegister, unsigned int watchBit, double maxTimeout)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(waveGuide);
   reg.setResource(currRes);

   timespec		waveGuideStart;
   timespec		waveGuideEnd;
   double 			totalTime = 0.0;
   unsigned short 	waveGuideStatus = 0;
   clock_gettime(CLOCK_REALTIME, &waveGuideStart);
   while ((waveGuideStatus = reg.read(statusRegister)) & watchBit)
   {
      clock_gettime(CLOCK_REALTIME, &waveGuideEnd);
      totalTime = (waveGuideEnd.tv_sec - waveGuideStart.tv_sec) + ((waveGuideEnd.tv_nsec - waveGuideStart.tv_nsec) * 1.0e-9);
      if (totalTime > maxTimeout)
      {
#ifdef	WG_TO
         printf("\t\t  WaveGuide Time Out : %7.4f us <slot>\n", totalTime * 1.0e6);
#endif
         break;              // timed out
      }
   }
   return totalTime;
}

void	SetWaveGuideConnection(int slot, int chan, VIPER_ConnectModeS mode, VIPER_ModModeS modMode)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(waveGuide);
   reg.setResource(currRes);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	WAVEGUIDE_DEBUG
   printf("\t #### SetWaveGuideConnection : slot %d chan %d  mode %04X :: waveGuide %-20s :  ",
          slot, chan, (int)mode, waveGuide);
#endif
   unsigned short data = 0;
   switch (mode)
   {
   case VIPER_AWG_TO_TX :
   case VIPER_DIG_TO_RX :
      data = 0x00CC;
      break;
   case VIPER_EXT_TO_TX :
   case VIPER_EXT_TO_RX :
      data = 0x0033;
      break;
   case VIPER_AWG_TO_DUT :
   case VIPER_DIG_TO_DUT :
      data = 0x0000;
      break;
   default :
      return;     //	no idea what to do
   }
   switch (modMode)
   {
   case	VIPER_I :
      data &= 0x0F;
      break;
   case	VIPER_Q :
      data &= 0xF0;
      break;
   case	VIPER_I_Q :
      data &= 0xFF;
      break;
   }
   switch (mode)
   {
   case VIPER_AWG_TO_TX :
   case VIPER_EXT_TO_TX :
   case VIPER_AWG_TO_DUT :
	   {
			if ( chan == 1 )
      {
         reg.write(TX1_SW, TX1_SW_SW_WE | data);
			}
			else
      {
         reg.write(TX2_SW, TX2_SW_SW_WE | data);
      }
			m_SwgConn[ slot ][ chan ] = mode;
			m_SwgMod [ slot ][ chan ] = modMode;
			break;
	   }
	   case VIPER_DIG_TO_RX :
	   case VIPER_EXT_TO_RX :
	   case VIPER_DIG_TO_DUT :
	   {
			if ( chan == 1 )
      {
         reg.write(RX1_SW, RX1_SW_SW_WE | data);
			}
			else
      {
         reg.write(RX2_SW, RX2_SW_SW_WE | data);
      }
			m_DigConn[ slot ][ chan ] = mode;
			m_DigMod [ slot ][ chan ] = modMode;
		  	break;
	   }
   default :
      break;
   }
#ifdef	WAVEGUIDE_DEBUG
   printf(" data %04X\n", data);
   printf(" ####  SWG1 %2d : %04X  %04X\n", slot, m_SwgConn[ slot ][ 1 ], m_SwgMod[ slot ][ 2 ]);
   printf("       SWG2 %2d : %04X  %04X\n", slot, m_SwgConn[ slot ][ 1 ], m_SwgMod[ slot ][ 2 ]);
   printf("       DIG1 %2d : %04X  %04X\n", slot, m_DigConn[ slot ][ 1 ], m_DigMod[ slot ][ 2 ]);
   printf("       DIG2 %2d : %04X  %04X\n", slot, m_DigConn[ slot ][ 1 ], m_DigMod[ slot ][ 2 ]);
#endif
}

void	GetWaveGuideConnection(int slot, int chan, int& txConnection, int& rxConnection)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(waveGuide);
   reg.setResource(currRes);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   VIPER_ConnectModeM  connectMode;
#ifdef	WAVEGUIDE_DEBUG
   printf("\t #### GetWaveGuideConnection : slot %d chan %d  :: waveGuide %-20s :  ",
          slot, chan, waveGuide);
#endif
   switch (chan)
   {
   case 1 :
      {
         txConnection = reg.read(TX1_SW);
         rxConnection = reg.read(RX1_SW);
         break;
      }
   case 2 :
      {
         txConnection = reg.read(TX2_SW);
         rxConnection = reg.read(RX2_SW);
         break;
      }
   }
#ifdef	WAVEGUIDE_DEBUG
   printf(" txConnection %04X   rxConnection %04X\n", txConnection, rxConnection);
#endif
}

void	SetDDSPostDelay(int slot, const double delay)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	ddsDelay[128];
   snprintf(ddsDelay, sizeof(ddsDelay), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(ddsDelay);
   reg.setResource(currRes);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   double uSec = delay * 1.0e6;        //	seconds to microseconds
   if (uSec > 32767)
   {
      uSec = 32767;
   } else if (uSec < 0.0)
   {
      uSec = 0.0;
   }
   unsigned short 	delayBits = (unsigned short)round(uSec);
   if (delayBits > DDS_DELAY_DEL) delayBits = DDS_DELAY_DEL;

#ifdef	SHOW_CLOCKS
   printf("\t #### SetDDSPostDelay : slot %d  delay (uSec) %8.6f/delayBits %10X :: ddsDelay %-20s\n",
          slot, uSec, delayBits, ddsDelay);
#endif
   reg.write(DDS_DELAY, DDS_DELAY_DEL_WE | (delayBits & DDS_DELAY_DEL));
}

double	GetDDSPostDelay(int slot)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	ddsDelay[128];
   snprintf(ddsDelay, sizeof(ddsDelay), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currRes(ddsDelay);
   reg.setResource(currRes);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
#ifdef	SHOW_CLOCKS
   printf("\t #### GetDDSPostDelay : slot %d  :: ddsDelay %-20s ::  ", slot, ddsDelay);
#endif
   unsigned short	delayBits(0);
   delayBits = reg.read(DDS_DELAY);
   double 			delay 	  = (double)(delayBits * 1.0e-6);                   //	microseconds to seconds
#ifdef	SHOW_CLOCKS
   printf("  delayBits %8X :: delay %8.6f\n", delayBits, delay);
#endif
   return delay;
}

void	ResetWaveGuide(int slot)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   reg.write(WAVEG_CTRL, WAVEG_CTRL_TX1_RST |  WAVEG_CTRL_TX2_RST |  WAVEG_CTRL_RX1_RST |  WAVEG_CTRL_TX2_RST);              //	reset
   usleep(5);        //	only needs 110 ns so this is generous
}

static  unsigned short initXData[16] =
{ 0x0000,	0x0000,		0X00F0,		0X001F,
   0x00FE,	0x00F4,		0X00FF,		0X00FC,
   0x003F,	0x0088,		0X00F0,		0X00FF,
   0x00FF,	0x0080,		0X0074,		0X0000 };

void	InitializeXmitter(int slot, int chan)
{


   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	WAVEGUIDE_DEBUG
   printf("\t #### InitializeXmitter  : slot %d  chan %d ) :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   for (int regAddr = 0; regAddr < 15; ++regAddr)        //	register byte 15 is read-only
   {
#ifdef	WAVEGUIDE_DEBUG
      printf("  %04X", (regAddr << 8) | TX1_WAVEG_RW | initXData[regAddr]);
#endif
      double	totalTime = 0.0;
      switch (chan)
      {
      case 1 :
         reg.write(TX1_WAVEG, 	(regAddr << 8) | TX1_WAVEG_RW | initXData[regAddr]);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX1_XFER);                                      //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
         break;
      case 2 :
         reg.write(TX2_WAVEG, 	(regAddr << 8) | TX2_WAVEG_RW | initXData[regAddr]);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX2_XFER);                                      //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
         break;
      default :
         break;
      }
   }
#ifdef	WAVEGUIDE_DEBUG
   printf("\n");
#endif
}

bool	IsXmitLocked(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   unsigned short 	lockedData = 0;
   double			totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      reg.write(TX1_WAVEG,  WAVEG_REG_15);
      reg.write(WAVEG_CTRL, WAVEG_CTRL_TX1_XFER);               //	strobe it out
      totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
      lockedData = reg.read(TX1_WAVEG_RD);
      break;
   case 2 :
      reg.write(TX2_WAVEG,  WAVEG_REG_15);
      reg.write(WAVEG_CTRL, WAVEG_CTRL_TX2_XFER);               //	strobe it out
      totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
      lockedData = reg.read(TX2_WAVEG_RD);
      break;
   default :
      break;
   }
#ifdef	WAVEGUIDE_STATUS_DEBUG
   printf("\t #### IsXmitLocked : slot %d  chan %d ) :: lockedData %04X :: waveGuide %-20s\n\t", slot, chan, lockedData, waveGuide);
#endif
   lockedData &= 0xC0;
   return ((lockedData == 0x40) ? true : false);
}

static  unsigned short initRData[16] =
{ 0x0000,	0x0006,		0X0000,		0X0003,
   0x009E,	0x00FF,		0X00C7,		0X0090,
   0x00E0,	0x0000,		0X00F2,		0X00FF,
   0x005F,	0x0080,		0X0076,		0X0000 };

void	InitializeReceiver(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);
#ifdef	WAVEGUIDE_DEBUG
   printf("\t #### InitializeReceiver : slot %d  chan %d ) :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   for (int regAddr = 0; regAddr < 15; ++regAddr)        //	register byte 15 is read-only
   {
#ifdef	WAVEGUIDE_DEBUG
      printf("  %04X", (regAddr << 8) | TX1_WAVEG_RW | initXData[regAddr]);
#endif
      switch (chan)
      {
      case 1 :
         reg.write(RX1_WAVEG, 	(regAddr << 8) | RX1_WAVEG_RW | initRData[regAddr]);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);                                      //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
         break;
      case 2 :
         reg.write(RX2_WAVEG, 	(regAddr << 8) | RX2_WAVEG_RW | initRData[regAddr]);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);                                      //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-2);
         break;
      default :
         break;
      }
   }
#ifdef	WAVEGUIDE_DEBUG
   printf("\n");
#endif
}

bool	IsRcvrLocked(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   unsigned short 	lockedData = 0;
   double			totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      reg.write(RX1_WAVEG,  WAVEG_REG_15);
      reg.write(WAVEG_CTRL, WAVEG_CTRL_RX1_XFER);               //	strobe it out
      totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
      lockedData = reg.read(RX1_WAVEG_RD);
      break;
   case 2 :
      reg.write(RX2_WAVEG,  WAVEG_REG_15);
      reg.write(WAVEG_CTRL, WAVEG_CTRL_RX2_XFER);               //	strobe it out
      totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);
      lockedData = reg.read(RX2_WAVEG_RD);
      break;
   default :
      break;
   }
#ifdef	WAVEGUIDE_STATUS_DEBUG
   printf("\t #### IsRcvrLocked : slot %d  chan %d ) :: lockedData %04X :: waveGuide %-20s\n\t", slot, chan, lockedData, waveGuide);
#endif
   lockedData &= 0xC0;
   return ((lockedData == 0x40) ? true : false);
}

void	SetSourceDividerVCO(int slot, int chan, const double rfFreq, double& sourcePLLN)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   unsigned short	reg10 = 0x00F0;     //	defined for normal operation
   unsigned short	reg11 = 0x0001;     //	defined for normal operation

   unsigned short	dividerVal = 0;
   std::map<double, unsigned>::iterator 		  arrayStart = m_NToDividerMap.begin();
   std::map<double, unsigned>::reverse_iterator arrayEnd 	= m_NToDividerMap.rbegin();
   double	startPllN = (*arrayStart).first;
   double	endPllN   = (*arrayEnd).first;

   if (sourcePLLN <= startPllN)
   {
      dividerVal = m_NToDividerMap[startPllN];          //	off the lower end of the table
   } else if (sourcePLLN >= endPllN)
   {
      dividerVal = m_NToDividerMap[endPllN];            //	off the upper end of the table
   } else
   {
      std::map<double, unsigned int>::iterator beforeIt 	= m_NToDividerMap.lower_bound(sourcePLLN);
      double	val1 = ((std::pair<double, unsigned int>)(*beforeIt)).first;

      if (val1 < sourcePLLN)    //	are we above or below the PLLN value
      {
         ++beforeIt;             //	below so go up one
      } else
      {
         --beforeIt;             //	above so go down one
      }

      double	val2 = ((std::pair<double, unsigned int>)(*beforeIt)).first;
      double	diff1 = fabs(sourcePLLN - val1);
      double	diff2 = fabs(sourcePLLN - val2);
      if (diff1 < diff2)                            //	get the one that is closest
      {
         dividerVal = m_NToDividerMap[val1];
      } else
      {
         dividerVal = m_NToDividerMap[val2];
      }

#ifdef	VCO_DEBUG
      printf("\t ####   Src :: sourcePLLN %12.6g  : val1  %12.6g  val2 %12.6g  : diff1 %12.6g  diff2 %12.6g  :: divider %04X\n",
             sourcePLLN, val1, val2, diff1, diff2, dividerVal);
#endif
   }

//	#define	USE_DIVIDER_64_FOR_NOW
#ifdef	USE_DIVIDER_64_FOR_NOW
   dividerVal = 0x000F;                //	FIXED DIVIDER AT 64 FOR NOW
#endif
   reg10 |=  (dividerVal & 0x0010) ? 0x0001 : 0X000;
   reg11 |= ((dividerVal & 0x000F) << 4);

   unsigned short	bandBits = 0;
   arrayStart = m_FreqToVcoBandMap.begin();
   arrayEnd  = m_FreqToVcoBandMap.rbegin();
   double	startFreq = (*arrayStart).first;
   double	endFreq   = (*arrayEnd).first;

   if (rfFreq <= startFreq)
   {
      bandBits = m_FreqToVcoBandMap[startFreq];     //	off the lower end of the table
   } else if (rfFreq >= endFreq)
   {
      bandBits = m_FreqToVcoBandMap[endFreq];           //	off the upper end of the table
   } else
   {
      std::map<double, unsigned>::iterator beforeIt 	= m_FreqToVcoBandMap.lower_bound(rfFreq);
      double	val1 = ((std::pair<double, unsigned int>)(*beforeIt)).first;

      if (val1 < rfFreq)        //	are we above or below the frequency
      {
         ++beforeIt;             //	below so go up one
      } else
      {
         --beforeIt;             //	above so go down one
      }

      double	val2 = ((std::pair<double, unsigned int>)(*beforeIt)).first;
      double	diff1 = fabs(rfFreq - val1);
      double	diff2 = fabs(rfFreq - val2);
      if (diff1 < diff2)                            //	get the one that is closest
      {
         bandBits = m_FreqToVcoBandMap[val1];
      } else
      {
         bandBits = m_FreqToVcoBandMap[val2];
      }

#ifdef	VCO_DEBUG
      printf("\t ####   Src :: rfFreq %12.6g  : val1  %12.6g  val2 %12.6g  : diff1 %12.6g  diff2 %12.6g :: bandBits %04X\n",
             rfFreq, val1, val2, diff1, diff2, bandBits);
#endif
   }
   reg11 |= (bandBits << 1);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	VCO_DEBUG
   printf("\t #### SetSourceDividerVCO  : slot %d  chan %d  rfFreq %6.3f, srcplln %6.3f : dvdr %04X  bbits %04X : reg10 %04X  reg11 %04X  :: waveGuide %-20s\n",
          slot, chan, rfFreq, sourcePLLN, dividerVal, bandBits, reg10, reg11, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(TX1_WAVEG, 	WAVEG_REG_10 | TX1_WAVEG_RW | reg10);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);

         reg.write(TX1_WAVEG, 	WAVEG_REG_11 | TX1_WAVEG_RW | reg11);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
         break;
      }
   case 2 :
      {
         reg.write(TX2_WAVEG, 	WAVEG_REG_10 | TX2_WAVEG_RW | reg10);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);

         reg.write(TX2_WAVEG, 	WAVEG_REG_11 | TX2_WAVEG_RW | reg11);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
         break;
      }
   }
}

void	SetMeasureDividerVCO(int slot, int chan, const double rfFreq, double& MeasurePLLN)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   unsigned short	reg10 = 0x00F0;     //	defined for normal operation
   unsigned short	reg11 = 0x0001;     //	defined for normal operation

   unsigned short	dividerVal = 0;
   std::map<double, unsigned>::iterator 		  arrayStart = m_NToDividerMap.begin();
   std::map<double, unsigned>::reverse_iterator arrayEnd 	= m_NToDividerMap.rbegin();
   double	startPLLN = (*arrayStart).first;
   double	endPLLN   = (*arrayEnd).first;

   if (MeasurePLLN <= startPLLN)
   {
      dividerVal = m_NToDividerMap[startPLLN];          //	off the lower end of the table
   } else if (MeasurePLLN >= endPLLN)
   {
      dividerVal = m_NToDividerMap[endPLLN];            //	off the upper end of the table
   } else
   {
      std::map<double, unsigned>::iterator beforeIt 	= m_NToDividerMap.lower_bound(MeasurePLLN);
      double	val1 = ((std::pair<double, unsigned int>)(*beforeIt)).first;

      if (val1 < MeasurePLLN)       //	are we above or below the frequency
      {
         ++beforeIt;             //	below so go up one
      } else
      {
         --beforeIt;             //	above so go down one
      }

      double	val2 = ((std::pair<double, unsigned int>)(*beforeIt)).first;
      double	diff1 = fabs(MeasurePLLN - val1);
      double	diff2 = fabs(MeasurePLLN - val2);
      if (diff1 < diff2)                            //	get the one that is closest
      {
         dividerVal = m_NToDividerMap[val1];
      } else
      {
         dividerVal = m_NToDividerMap[val2];
      }

#ifdef	VCO_DEBUG
      printf("\t ####   Msr :: MeasurePLLN %12.6g  : val1  %12.6g  val2 %12.6g  : diff1 %12.6g  diff2 %12.6g  :: divider %04X\n",
             MeasurePLLN, val1, val2, diff1, diff2, dividerVal);
#endif
   }
//	#define	USE_DIVIDER_56_FOR_NOW
#ifdef	USE_DIVIDER_56_FOR_NOW
   dividerVal = 0x001F;                //	FIXED DIVIDER AT 56 FOR NOW
#endif
   reg10 |=  (dividerVal & 0x0010) ? 0x0001 : 0X000;
   reg11 |= ((dividerVal & 0x000F) << 4);

   unsigned short	bandBits = 0;
   arrayStart = m_FreqToVcoBandMap.begin();
   arrayEnd  = m_FreqToVcoBandMap.rbegin();
   double	startFreq = (*arrayStart).first;
   double	endFreq   = (*arrayEnd).first;

   if (rfFreq <= startFreq)
   {
      bandBits = m_FreqToVcoBandMap[startFreq];     //	off the lower end of the table
   } else if (rfFreq >= endFreq)
   {
      bandBits = m_FreqToVcoBandMap[endFreq];           //	off the upper end of the table
   } else
   {
      std::map<double, unsigned>::iterator beforeIt 	= m_FreqToVcoBandMap.lower_bound(rfFreq);
      double	val1 = ((std::pair<double, unsigned int>)(*beforeIt)).first;

      if (val1 < rfFreq)        //	are we above or below the frequency
      {
         ++beforeIt;             //	below so go up one
      } else
      {
         --beforeIt;             //	above so go down one
      }

      double	val2 = ((std::pair<double, unsigned int>)(*beforeIt)).first;
      double	diff1 = fabs(rfFreq - val1);
      double	diff2 = fabs(rfFreq - val2);
      if (diff1 < diff2)                            //	get the one that is closest
      {
         bandBits = m_FreqToVcoBandMap[val1];
      } else
      {
         bandBits = m_FreqToVcoBandMap[val2];
      }

#ifdef	VCO_DEBUG
      printf("\t ####   Msr :: rfFreq %12.6g  : val1  %12.6g  val2 %12.6g  : diff1 %12.6g  diff2 %12.6g :: bandBits %04X\n",
             rfFreq, val1, val2, diff1, diff2, bandBits);
#endif
   }
   reg11 |= (bandBits << 1);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	VCO_DEBUG
   printf("\t #### SetMeasureDividerVCO : slot %d  chan %d  rfFreq %6.3f, msrplln %6.3f : dvdr %04X  bbits %04X : reg10 %04X  reg11 %04X  :: waveGuide %-20s\n",
          slot, chan, rfFreq, MeasurePLLN, dividerVal, bandBits, reg10, reg11, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(RX1_WAVEG, 	WAVEG_REG_10 | RX1_WAVEG_RW | reg10);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);

         reg.write(RX1_WAVEG, 	WAVEG_REG_11 | RX1_WAVEG_RW | reg11);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
         break;
      }
   case 2 :
      {
         reg.write(RX2_WAVEG, 	WAVEG_REG_10 | RX2_WAVEG_RW | reg10);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);

         reg.write(RX2_WAVEG, 	WAVEG_REG_11 | RX2_WAVEG_RW | reg11);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);
         break;
      }
   }
}

void	SetOutputLevel(int slot, int chan, const double outputLevel) {  //	0 to 20 dB range
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   double	level = outputLevel;
   if (level > MaxOutputLevel)
   {
      level = MaxOutputLevel;
   } else if (level < MinOutputLevel)
   {
      level = MinOutputLevel;
   }
   unsigned short 	numBits = (MaxOutputLevel - level - 1.0e-6) / ModGainStepSize;
   if (numBits > 0xF) numBits = 0x0F;
   unsigned short levelData = (numBits << 4) | 0x000F;                             //	0x000F IF Filter alignment normal operation

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	LEVEL_DEBUG
   printf("\t #### SetOutputLevel : slot %d  chan %d  level %6.3f/levelData %10X (Max %6.3f)   :: waveGuide %-20s\n",
          slot, chan, level, levelData, MaxOutputLevel, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(TX1_WAVEG, 	WAVEG_REG_07 | TX1_WAVEG_RW | levelData);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
         break;
      }
   case 2 :
      {
         reg.write(TX2_WAVEG, 	WAVEG_REG_07 | TX2_WAVEG_RW | levelData);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_TX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
         break;
      }
   }
}

double	GetOutputLevel(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   unsigned short levelData = 0.0;
#ifdef	LEVEL_DEBUG
   printf("\t #### GetOutputLevel : slot %d  chan %d  :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(TX1_WAVEG,  WAVEG_REG_07);
         reg.write(WAVEG_CTRL, WAVEG_CTRL_TX1_XFER);               //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
         levelData = reg.read(TX1_WAVEG_RD);
         break;
      }
   case 2 :
      {
         reg.write(TX2_WAVEG,  WAVEG_REG_07);
         reg.write(WAVEG_CTRL, WAVEG_CTRL_TX2_XFER);               //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
         levelData = reg.read(TX2_WAVEG_RD);
         break;
      }
   }
   double level = MaxOutputLevel - (((levelData >> 4) & 0x000F) * ModGainStepSize);
#ifdef	LEVEL_DEBUG
   printf("\t     instr %04X : levelData %8X/%8X :: step size %6.3f :: level %6.3f\n",
          0x0700, levelData, (levelData >> 4) & 0X00F, ModGainStepSize, level);
#endif
   return level;
}

unsigned int	GetOutputLevelReg(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   unsigned short levelData = 0.0;
#ifdef	LEVEL_DEBUG
   printf("\t #### GetOutputLevelReg : slot %d  chan %d  :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(TX1_WAVEG,  WAVEG_REG_07);
         reg.write(WAVEG_CTRL, WAVEG_CTRL_TX1_XFER);               //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3);
         levelData = reg.read(TX1_WAVEG_RD);
         break;
      }
   case 2 :
      {
         reg.write(TX2_WAVEG,  WAVEG_REG_07);
         reg.write(WAVEG_CTRL, WAVEG_CTRL_TX2_XFER);               //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3);
         levelData = reg.read(TX2_WAVEG_RD);
         break;
      }
   }
   levelData >>= 4;
#ifdef	LEVEL_DEBUG
   printf("\t     instr %04X : levelData %8X\n", 0x0700, levelData );
#endif
   return levelData;
}

void	SetInputRange(int slot, int chan, const double inputRange) {    //	0 to 20 dB range
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   double	range = inputRange; //	 + 20.0;
   if (range > MaxInputRange)
   {
      range = MaxInputRange;
   } else if (range < MinInputRange)
   {
      range = MinInputRange;
   }
   unsigned short 	numBits = (MaxInputRange - range - 1.0e-6) / ModGainStepSize;
   if (numBits > 0xF) numBits = 0x0F;
   unsigned short rangeData = (numBits << 4) | 0x000F;                             //	0x000F IF Filter alignment normal operation

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
#ifdef	REGISTER_IO
   printf("\t #### SetInputRange : slot %d  chan %d  range %6.3f/rangeData %10X (Max %6.3f)   :: waveGuide %-20s\n",
          slot, chan, range, rangeData, MaxInputRange, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(RX1_WAVEG, 	WAVEG_REG_05 | RX1_WAVEG_RW | rangeData);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
         break;
      }
   case 2 :
      {
         reg.write(RX2_WAVEG, 	WAVEG_REG_05 | RX2_WAVEG_RW | rangeData);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);
         break;
      }
   }
}

double	GetInputRange(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   unsigned short rangeData = 0.0;
#ifdef	REGISTER_IO
   printf("\t #### GetInputRange : slot %d  chan %d  :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(RX1_WAVEG, 	WAVEG_REG_05);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
         rangeData = reg.read(RX1_WAVEG_RD);
         break;
      }
   case 2 :
      {
         reg.write(RX2_WAVEG, 	WAVEG_REG_05);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);
         rangeData = reg.read(RX2_WAVEG_RD);
         break;
      }
   }
   double range = MaxInputRange - (((rangeData >> 4) & 0x000F) * ModGainStepSize);
#ifdef	REGISTER_IO
   printf("\t     instr %04X : rangeData %8X/%8X :: step size %6.3f :: range %6.3f\n",
          0x0700, rangeData, (rangeData >> 4) & 0X00F, ModGainStepSize, range);
#endif
   return range;
}

unsigned int	GetInputRangeReg(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(waveGuide);
   reg.setResource(currClk);

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   unsigned short rangeData = 0.0;
#ifdef	REGISTER_IO
   printf("\t #### GetInputRangeReg : slot %d  chan %d  :: waveGuide %-20s\n", slot, chan, waveGuide);
#endif
   //
   //	NOTE : do not Reset and Initiate Xfers at the same time
   //
   double	totalTime = 0.0;
   switch (chan)
   {
   case 1 :
      {
         reg.write(RX1_WAVEG, 	WAVEG_REG_05);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX1_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER, 1.0e-3);
         rangeData = reg.read(RX1_WAVEG_RD);
         break;
      }
   case 2 :
      {
         reg.write(RX2_WAVEG, 	WAVEG_REG_05);
         reg.write(WAVEG_CTRL, 	WAVEG_CTRL_RX2_XFER);              //	strobe it out
         totalTime = WaitForWaveGuide(reg, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER, 1.0e-3);
         rangeData = reg.read(RX2_WAVEG_RD);
         break;
      }
   }
   rangeData >>= 4;
#ifdef	REGISTER_IO
   printf("\t     instr %04X : rangeData %8X\n", 0x0700, rangeData  );
#endif
   return rangeData;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//		Clocks
//
/////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
void 	InitializeAllClocks(int slot)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;

   unsigned short	ddsData10[4] = { 0x0000,  0x0000,  0x1902, 0x0099 };        //	data for DDS serial config setup
   unsigned short	ddsData11[4] = { 0x0000,  0x0000,  0x0000, 0x0090 };        //	data for Power / Reset
   unsigned short	ddsData12[4] = { 0x0000,  0x0000,  0x0006, 0x0012 };        //	data for DDS clock setup
   unsigned short	ddsData13[4] = { 0x0000,  0x0000,  0x0000, 0x0000 };        //	data for DDS DDS divider setup

   unsigned short	ddsData15[4] = { 0x0000,  0x0000,  0x0000, 0x0005 };        //	data for DDS Doubler/Driver
   unsigned short	ddsData16[4] = { 0x0000,  0x0000,  0x0000, 0x01FF };        //	data for DDS DAC calibration
   unsigned short	ddsData17[4] = { 0x0000,  0x0000,  0x0000, 0x0000 };        //	data for DDS Spur A
   unsigned short	ddsData18[4] = { 0x0000,  0x0000,  0x0000, 0x0000 };        //	data for DDS Spur B

   unsigned short	DDSRegCSR[6] =                                          //	Data3 registers
   {	RX1_DDSCSR,   RX2_DDSCSR,   TX1_DDSCSR,   TX2_DDSCSR,   CLKREF_1_DDSCSR,   CLKREF_2_DDSCSR };
   unsigned short	DDSRegData3[6] =                                        //	Data3 registers
   {	RX1_DDSDAT3,  RX2_DDSDAT3,  TX1_DDSDAT3,  TX2_DDSDAT3,  CLKREF_1_DDSDAT3,  CLKREF_2_DDSDAT3 };
   unsigned short	DDSRegData2[6] =                                        //	Data2 registers
   {	RX1_DDSDAT2,  RX2_DDSDAT2,  TX1_DDSDAT2,  TX2_DDSDAT2,  CLKREF_1_DDSDAT2,  CLKREF_2_DDSDAT2 };
   unsigned short	DDSRegData1[6] =                                        //	Data1 registers
   {	RX1_DDSDAT1,  RX2_DDSDAT1,  TX1_DDSDAT1,  TX2_DDSDAT1,  CLKREF_1_DDSDAT1,  CLKREF_2_DDSDAT1 };
   unsigned short	DDSRegData0[6] =                                        //	Data0 registers
   {	RX1_DDSDAT0,  RX2_DDSDAT0,  TX1_DDSDAT0,  TX2_DDSDAT0,  CLKREF_1_DDSDAT0,  CLKREF_2_DDSDAT0 };
   unsigned short	DDSRegInstr[6] =                                        //	Instruction registers
   {	RX1_DDSINST,  RX2_DDSINST,  TX1_DDSINST,  TX2_DDSINST,  CLKREF_1_DDSINST,  CLKREF_2_DDSINST };
   unsigned short	DDSRegSW[4] =                                           //	DDS switches registers
   {	RX1_DDSSW,    RX2_DDSSW,    TX1_DDSSW,    TX2_DDSSW  };

#ifdef	SHOW_INIT_CLOCKS
   printf("\t  ###########  InitializeAllClocks( slot %d )\n", slot);
#endif

   unsigned short 	ddsInstr  = 0;
   double 			totalTime = 0.0;
   for (int clock = 0; clock < 6; ++clock)
   {
      reg.write(DDSRegData3[clock], ddsData10[0]);                //	serial config
      reg.write(DDSRegData2[clock], ddsData10[1]);
      reg.write(DDSRegData1[clock], ddsData10[2]);
      reg.write(DDSRegData0[clock], ddsData10[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x10);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData10[0],
             DDSRegData2[clock], 	ddsData10[1],
             DDSRegData1[clock], 	ddsData10[2],
             DDSRegData0[clock], 	ddsData10[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData11[0]);                //	Power / reset
      reg.write(DDSRegData2[clock], ddsData11[1]);
      reg.write(DDSRegData1[clock], ddsData11[2]);
      reg.write(DDSRegData0[clock], ddsData11[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x11);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData11[0],
             DDSRegData2[clock], 	ddsData11[1],
             DDSRegData1[clock], 	ddsData11[2],
             DDSRegData0[clock], 	ddsData11[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData12[0]);                //	clock setup
      reg.write(DDSRegData2[clock], ddsData12[1]);
      reg.write(DDSRegData1[clock], ddsData12[2]);
      reg.write(DDSRegData0[clock], ddsData12[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x12);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData12[0],
             DDSRegData2[clock], 	ddsData12[1],
             DDSRegData1[clock], 	ddsData12[2],
             DDSRegData0[clock], 	ddsData12[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData13[0]);                //	CMOS divider
      reg.write(DDSRegData2[clock], ddsData13[1]);
      reg.write(DDSRegData1[clock], ddsData13[2]);
      reg.write(DDSRegData0[clock], ddsData13[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x13);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData13[0],
             DDSRegData2[clock], 	ddsData13[1],
             DDSRegData1[clock], 	ddsData13[2],
             DDSRegData0[clock], 	ddsData13[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData15[0]);                //	Doubler/Driver
      reg.write(DDSRegData2[clock], ddsData15[1]);
      reg.write(DDSRegData1[clock], ddsData15[2]);
      reg.write(DDSRegData0[clock], ddsData15[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x15);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData15[0],
             DDSRegData2[clock], 	ddsData15[1],
             DDSRegData1[clock], 	ddsData15[2],
             DDSRegData0[clock], 	ddsData15[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData16[0]);                //	DAC calibration
      reg.write(DDSRegData2[clock], ddsData16[1]);
      reg.write(DDSRegData1[clock], ddsData16[2]);
      reg.write(DDSRegData0[clock], ddsData16[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x16);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData16[0],
             DDSRegData2[clock], 	ddsData16[1],
             DDSRegData1[clock], 	ddsData16[2],
             DDSRegData0[clock], 	ddsData16[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData17[0]);                //	Spur A
      reg.write(DDSRegData2[clock], ddsData17[1]);
      reg.write(DDSRegData1[clock], ddsData17[2]);
      reg.write(DDSRegData0[clock], ddsData17[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x17);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData17[0],
             DDSRegData2[clock], 	ddsData17[1],
             DDSRegData1[clock], 	ddsData17[2],
             DDSRegData0[clock], 	ddsData17[3],
             DDSRegInstr[clock],	ddsInstr);
#endif

      reg.write(DDSRegData3[clock], ddsData18[0]);                //	Spur B
      reg.write(DDSRegData2[clock], ddsData18[1]);
      reg.write(DDSRegData1[clock], ddsData18[2]);
      reg.write(DDSRegData0[clock], ddsData18[3]);
      ddsInstr = (unsigned short)(CLKREF_1_DDSINST_INST_WE | 0x18);
      reg.write(DDSRegInstr[clock], ddsInstr);
      totalTime = WaitForDDS(reg, DDSRegCSR[clock], RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_INIT_CLOCKS
      printf("\t\t\t Clock %d : ddsData %04X/%04x   %04x/%04x   %04x/%04x   %04x/%04x  : instruction %04X/%04x \n\n", clock,
             DDSRegData3[clock], 	ddsData18[0],
             DDSRegData2[clock], 	ddsData18[1],
             DDSRegData1[clock], 	ddsData18[2],
             DDSRegData0[clock], 	ddsData18[3],
             DDSRegInstr[clock],	ddsInstr);
#endif
      if (clock < 4)
      {
         reg.write(DDSRegSW[clock], RX1_DDSSW_SEL_WE | RX1_DDSSW_SEL | RX1_DDSSW_CLK_WE | RX1_DDSSW_CLK); //	DDS SW register
#if 0
         usleep( 2 );
#endif
      }
   }
}

void	ClockTermination(int slot, int chan, VIPER_RefClockS refClk, bool pullDown)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   if (refClk == VIPER_TX)
   {
      snprintf(refClock, sizeof(refClock), "Slot%d.DDS_TX%d", slot, chan);
   } else
   {
      snprintf(refClock, sizeof(refClock), "Slot%d.DDS_RX%d", slot, chan);
   }
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsSwData = TX1_DDSSW_SEL_WE | TX1_DDSSW_SEL | TX1_DDSSW_CLK_WE;        //	bits same for TX or RX, chan 1 or 2
   if (!pullDown)
   {
      ddsSwData |= TX1_DDSSW_CLK;
   }
   switch (refClk)
   {
   case	VIPER_TX :
      switch (chan)
      {
      case 1 :
         reg.write(TX1_DDSSW, ddsSwData);
         break;
      case 2 :
         reg.write(TX2_DDSSW, ddsSwData);
         break;
      }
      break;
   case	VIPER_RX :
      switch (chan)
      {
      case 1 :
         reg.write(RX1_DDSSW, ddsSwData);
         break;
      case 2 :
         reg.write(RX2_DDSSW, ddsSwData);
         break;
      }
      break;
   case	VIPER_REFCLK_1 :        //	no switches
   case	VIPER_REFCLK_2 :        //	no switches
   default	:
      break;
   }
#ifdef	SHOW_CLOCKS
   printf("\t #### ClockTermination   : slot %d  chan %d refClk %d  pullDown %d :: ddsSwData %04X  :: refClock %-20s\n",
          slot, chan, (int)refClk, pullDown, ddsSwData, refClock);
#endif
}

void	SetRefFrequency(int slot, VIPER_RefClockS refClk, const double rate)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_ClkRef%d", slot, (int)refClk);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short		ddsInstr = VDDS_FREQ_TUNING_WORD;           //	Frequency Tuning Word
   unsigned short		ddsData[4];                                 //	data for Frequency Tuning Word
   unsigned long long 	tuningWord = (long long)(rate * twoTo18th);
   double 				totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### SetRefFrequency : slot %d  refClk %d  tuningWord %20lld   :: refClock %-20s\n", slot, (int)refClk, tuningWord, refClock);
#endif
   ddsData[0] =   tuningWord         & 0xFFFF;
   ddsData[1] = (tuningWord >> 16) & 0xFFFF;
   ddsData[2] = (tuningWord >> 32) & 0xFFFF;
   ddsData[3] = (tuningWord >> 48) & 0xFFFF;
   switch (refClk)
   {
   case VIPER_REFCLK_1 :
      {
         reg.write(CLKREF_1_DDSDAT0, ddsData[0]);
         reg.write(CLKREF_1_DDSDAT1, ddsData[1]);
         reg.write(CLKREF_1_DDSDAT2, ddsData[2]);
         reg.write(CLKREF_1_DDSDAT3, ddsData[3]);
         ddsInstr += CLKREF_1_DDSINST_INST_WE;                               //	write Frequency Tuning Word
         reg.write(CLKREF_1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, CLKREF_1_DDSCSR, CLKREF_1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
         printf("\t     instr %04x/%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                CLKREF_1_DDSINST, ddsInstr, tuningWord, CLKREF_1_DDSDAT3, ddsData[3], CLKREF_1_DDSDAT2, ddsData[2],
                CLKREF_1_DDSDAT1, ddsData[1], CLKREF_1_DDSDAT0, ddsData[0], rate);
#endif
#if 0
         printf ( "\t\t ddsEnd tv_sec %6u : tv_nsec %6u : ddsStart tv_sec %6u : tv_nsec %6u\n",
                 (unsigned int)(ddsEnd.tv_sec), (unsigned int)(ddsEnd.tv_nsec), (unsigned int)(ddsStart.tv_sec), (unsigned int)(ddsStart.tv_nsec) );
         printf ( "\t\t\t\t  Seconds   %8u   NanoSeconds %8u\n",
                 (unsigned int)(ddsEnd.tv_sec - ddsStart.tv_sec), (unsigned int)(ddsEnd.tv_nsec - ddsStart.tv_nsec) );
#endif
         break;
      }
   case VIPER_REFCLK_2 :
      {
         reg.write(CLKREF_2_DDSDAT0, ddsData[0]);
         reg.write(CLKREF_2_DDSDAT1, ddsData[1]);
         reg.write(CLKREF_2_DDSDAT2, ddsData[2]);
         reg.write(CLKREF_2_DDSDAT3, ddsData[3]);
         ddsInstr += CLKREF_2_DDSINST_INST_WE;                               //	write Frequency Tuning Word
         reg.write(CLKREF_2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, CLKREF_2_DDSCSR, CLKREF_2_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
         printf("\t     instr %04x:%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                CLKREF_2_DDSINST, ddsInstr, tuningWord, CLKREF_2_DDSDAT3, ddsData[3], CLKREF_2_DDSDAT2, ddsData[2],
                CLKREF_2_DDSDAT1, ddsData[1], CLKREF_2_DDSDAT0, ddsData[0], rate);
#endif
#if 0
         printf ( "\t\t ddsEnd tv_sec %6u : tv_nsec %6u : ddsStart tv_sec %6u : tv_nsec %6u\n",
                 (unsigned int)(ddsEnd.tv_sec), (unsigned int)(ddsEnd.tv_nsec), (unsigned int)(ddsStart.tv_sec), (unsigned int)(ddsStart.tv_nsec) );
         printf ( "\t\t\t\t  Seconds   %8u   NanoSeconds %8u\n",
                 (unsigned int)(ddsEnd.tv_sec - ddsStart.tv_sec), (unsigned int)(ddsEnd.tv_nsec - ddsStart.tv_nsec) );
#endif
         break;
      }
   default :
      break;
   }
}

double	GetRefFrequency(int slot, VIPER_RefClock_ENUM refClk)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_ClkRef%d", slot, (int)refClk);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsInstr = VDDS_FREQ_TUNING_WORD;   //	Frequency Tuning Word instruction
   unsigned short	ddsData[4] = { 0, 0, 0, 0, };       //	data for Frequency Tuning Word
   unsigned long long tuningWord = 0;
   double 			totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### GetRefFrequency : slot %d  refClk %d  tuningWord %20lld   :: refClock %-20s\n", slot, (int)refClk, tuningWord, refClock);
#endif
   switch (refClk)
   {
   case VIPER_REFCLK_1 :
      {
         ddsInstr += CLKREF_1_DDSINST_INST_WE | CLKREF_1_DDSINST_RW;         //	read Frequency Tuning Word
         reg.write(CLKREF_1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, CLKREF_1_DDSCSR, CLKREF_1_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(CLKREF_1_DDSDAT0);
         ddsData[1] = reg.read(CLKREF_1_DDSDAT1);
         ddsData[2] = reg.read(CLKREF_1_DDSDAT2);
         ddsData[3] = reg.read(CLKREF_1_DDSDAT3);
         break;
      }
   case VIPER_REFCLK_2 :
      {
         ddsInstr += CLKREF_2_DDSINST_INST_WE | CLKREF_2_DDSINST_RW;         //	read Frequency Tuning Word
         reg.write(CLKREF_2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, CLKREF_2_DDSCSR, CLKREF_2_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(CLKREF_2_DDSDAT0);
         ddsData[1] = reg.read(CLKREF_2_DDSDAT1);
         ddsData[2] = reg.read(CLKREF_2_DDSDAT2);
         ddsData[3] = reg.read(CLKREF_2_DDSDAT3);
         break;
      }
   default :
      break;
   }
   for (int idx = 3; idx >= 0; --idx)
   {
      tuningWord <<= 16;
      tuningWord |= ddsData[idx] & 0xFFFF;
   }
   double rate = (double)(tuningWord >> 18);
#ifdef	SHOW_CLOCKS
   printf("\t     instr %04X : tw %20llX  :: %04x/%04X/%04X/%04X  ::   rate %20lg\n\n",
          ddsInstr, tuningWord, ddsData[3], ddsData[2], ddsData[1], ddsData[0], rate);
#endif
   return rate;
}

void	SetSourceFrequency(int slot, int chan, const double rate)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsInstr = VDDS_FREQ_TUNING_WORD;       //	Frequency Tuning Word
   unsigned short	ddsData[4];                             //	data for Frequency Tuning Word
   unsigned long long tuningWord = (long long)(rate * twoTo18th);
   double 			totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### SetSourceFrequency : slot %d  chan %d  tuningWord %20lld   :: refClock %-20s\n", slot, chan, tuningWord, refClock);
#endif
   ddsData[0] =   tuningWord         & 0xFFFF;
   ddsData[1] = (tuningWord >> 16) & 0xFFFF;
   ddsData[2] = (tuningWord >> 32) & 0xFFFF;
   ddsData[3] = (tuningWord >> 48) & 0xFFFF;
   switch (chan)
   {
   case 1 :
      {
         reg.write(TX1_DDSSW, 	TX1_DDSSW_SEL_WE | TX1_DDSSW_SEL | TX1_DDSSW_CLK_WE | TX1_DDSSW_CLK); //	DDS SW register
         reg.write(TX1_DDSDAT0, ddsData[0]);
         reg.write(TX1_DDSDAT1, ddsData[1]);
         reg.write(TX1_DDSDAT2, ddsData[2]);
         reg.write(TX1_DDSDAT3, ddsData[3]);
         ddsInstr += TX1_DDSINST_INST_WE;                    //	write Frequency Tuning Word
         reg.write(TX1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, TX1_DDSCSR, TX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
			 printf("\t     instr %04x:%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                TX1_DDSINST, ddsInstr, tuningWord, TX1_DDSDAT3, ddsData[3], TX1_DDSDAT2, ddsData[2],
                TX1_DDSDAT1, ddsData[1], TX1_DDSDAT0, ddsData[0], rate);
#endif
         break;
      }
   case 2 :
      {
         reg.write(TX2_DDSSW, 	TX2_DDSSW_SEL_WE | TX2_DDSSW_SEL | TX2_DDSSW_CLK_WE | TX2_DDSSW_CLK); //	DDS SW register
         reg.write(TX2_DDSDAT0, ddsData[0]);
         reg.write(TX2_DDSDAT1, ddsData[1]);
         reg.write(TX2_DDSDAT2, ddsData[2]);
         reg.write(TX2_DDSDAT3, ddsData[3]);
         ddsInstr += TX2_DDSINST_INST_WE;                    //	write Frequency Tuning Word
         reg.write(TX2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, TX2_DDSCSR, TX2_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
			 printf("\t     instr %04x:%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                TX2_DDSINST, ddsInstr, tuningWord, TX2_DDSDAT3, ddsData[3], TX2_DDSDAT2, ddsData[2],
                TX2_DDSDAT1, ddsData[1], TX2_DDSDAT0, ddsData[0], rate);
#endif
         break;
      }
   }
	m_SrcFreqChan[ slot ][ chan ] = rate;
}

double	GetOutputRefFreq(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_TX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsInstr = VDDS_FREQ_TUNING_WORD;       //	Frequency Tuning Word instruction
   unsigned short	ddsData[4] = { 0, 0, 0, 0, };           //	data for Frequency Tuning Word
   unsigned long long tuningWord = 0;
   double 			totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### GetOutputRefFreq : slot %d  chan %d  tuningWord %20lld   :: refClock %-20s\n", slot, chan, tuningWord, refClock);
#endif
   switch (chan)
   {
   case 1 :
      {
         ddsInstr += TX1_DDSINST_INST_WE | TX1_DDSINST_RW;       //	read Frequency Tuning Word
         reg.write(TX1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, TX1_DDSCSR, TX1_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(TX1_DDSDAT0);
         ddsData[1] = reg.read(TX1_DDSDAT1);
         ddsData[2] = reg.read(TX1_DDSDAT2);
         ddsData[3] = reg.read(TX1_DDSDAT3);
         break;
      }
   case 2 :
      {
         ddsInstr += TX2_DDSINST_INST_WE | TX1_DDSINST_RW;       //	read Frequency Tuning Word
         reg.write(TX2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, TX2_DDSCSR, TX2_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(TX2_DDSDAT0);
         ddsData[1] = reg.read(TX2_DDSDAT1);
         ddsData[2] = reg.read(TX2_DDSDAT2);
         ddsData[3] = reg.read(TX2_DDSDAT3);
         break;
      }
   }
   for (int idx = 3; idx >= 0; --idx)
   {
      tuningWord <<= 16;
      tuningWord |= ddsData[idx] & 0xFFFF;
   }
   double rate = (double)(tuningWord >> 18);
#ifdef	SHOW_CLOCKS
   printf("\t     instr %04X : tw %20llX  :: %04x/%04X/%04X/%04X  ::   rate %20lg\n\n",
          ddsInstr, tuningWord, ddsData[3], ddsData[2], ddsData[1], ddsData[0], rate);
#endif
   return rate;
}

void	SetMeasureFrequency(int slot, int chan, const double rate)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsInstr = VDDS_FREQ_TUNING_WORD;       //	Frequency Tuning Word
   unsigned short	ddsData[4];                             //	data for Frequency Tuning Word
   unsigned long long tuningWord = (long long)(rate * twoTo18th);
   double 			totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### SetMeasureFrequency      : slot %d  chan %d  tuningWord %20lld   :: refClock %-20s\n", slot, chan, tuningWord, refClock);
#endif
   ddsData[0] =   tuningWord         & 0xFFFF;
   ddsData[1] = (tuningWord >> 16) & 0xFFFF;
   ddsData[2] = (tuningWord >> 32) & 0xFFFF;
   ddsData[3] = (tuningWord >> 48) & 0xFFFF;
   switch (chan)
   {
   case 1 :
      {
         reg.write(RX1_DDSSW, 	RX1_DDSSW_SEL_WE | RX1_DDSSW_SEL | RX1_DDSSW_CLK_WE | RX1_DDSSW_CLK); //	DDS SW register
         ddsInstr += RX1_DDSINST_INST_WE;                //	write Frequency Tuning Word
         reg.write(RX1_DDSDAT0, ddsData[0]);
         reg.write(RX1_DDSDAT1, ddsData[1]);
         reg.write(RX1_DDSDAT2, ddsData[2]);
         reg.write(RX1_DDSDAT3, ddsData[3]);
         reg.write(RX1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, RX1_DDSCSR, RX1_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
         printf("\t     instr %04x:%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                RX1_DDSINST, ddsInstr, tuningWord, RX1_DDSDAT3, ddsData[3], RX1_DDSDAT2, ddsData[2],
                RX1_DDSDAT1, ddsData[1], RX1_DDSDAT0, ddsData[0], rate);
#endif
         break;
         break;
      }
   case 2 :
      {
         reg.write(RX2_DDSSW, 	RX2_DDSSW_SEL_WE | RX2_DDSSW_SEL | RX2_DDSSW_CLK_WE | RX2_DDSSW_CLK); //	DDS SW register
         ddsInstr += RX2_DDSINST_INST_WE;                //	write Frequency Tuning Word
         reg.write(RX2_DDSDAT0, ddsData[0]);
         reg.write(RX2_DDSDAT1, ddsData[1]);
         reg.write(RX2_DDSDAT2, ddsData[2]);
         reg.write(RX2_DDSDAT3, ddsData[3]);
         reg.write(RX2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, RX2_DDSCSR, RX2_DDSCSR_BSYM, 2.0e-3);
#ifdef	SHOW_CLOCKS
         printf("\t     instr %04x:%04X : tw %20llX  :: %04x:%04x/%04x:%04X/%04x:%04X/%04x:%04X  ::   rate %20lg\n\n",
                RX2_DDSINST, ddsInstr, tuningWord, RX2_DDSDAT3, ddsData[3], RX2_DDSDAT2, ddsData[2],
                RX2_DDSDAT1, ddsData[1], RX2_DDSDAT0, ddsData[0], rate);
#endif
         break;
         break;
      }
   }
	m_MeasFreqChan[ slot ][ chan ] = rate;
}

double	GetLOFrequency(int slot, int chan)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_RX%d", slot, chan);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currClk(refClock);
   reg.setResource(currClk);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short	ddsInstr = VDDS_FREQ_TUNING_WORD;       //	Frequency Tuning Word instruction
   unsigned short	ddsData[4] = { 0, 0, 0, 0, };           //	data for Frequency Tuning Word
   unsigned long long tuningWord = 0;
   double 			totalTime = 0.0;
#ifdef	SHOW_CLOCKS
   printf("\t #### GetLOFrequency : slot %d  chan %d  tuningWord %20lld   :: refClock %-20s\n", slot, chan, tuningWord, refClock);
#endif
   switch (chan)
   {
   case 1 :
      {
         ddsInstr += RX1_DDSINST_INST_WE | RX1_DDSINST_RW;       //	read Frequency Tuning Word
         reg.write(RX1_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, RX1_DDSCSR, RX1_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(RX1_DDSDAT0);
         ddsData[1] = reg.read(RX1_DDSDAT1);
         ddsData[2] = reg.read(RX1_DDSDAT2);
         ddsData[3] = reg.read(RX1_DDSDAT3);
         break;
      }
   case 2 :
      {
         ddsInstr += RX2_DDSINST_INST_WE | RX2_DDSINST_RW;       //	read Frequency Tuning Word
         reg.write(RX2_DDSINST, ddsInstr);
         totalTime = WaitForDDS(reg, RX2_DDSCSR, RX2_DDSCSR_BSYM, 2.0e-3);
         ddsData[0] = reg.read(RX2_DDSDAT0);
         ddsData[1] = reg.read(RX2_DDSDAT1);
         ddsData[2] = reg.read(RX2_DDSDAT2);
         ddsData[3] = reg.read(RX2_DDSDAT3);
         break;
      }
   }
   for (int idx = 3; idx >= 0; --idx)
   {
      tuningWord <<= 16;
      tuningWord |= ddsData[idx] & 0xFFFF;
   }
   double rate = (double)(tuningWord >> 18);
#ifdef	SHOW_CLOCKS
   printf("\t     instr %04X : tw %20llX  :: %04x/%04X/%04X/%04X  ::   rate %20lg\n\n",
          ddsInstr, tuningWord, ddsData[3], ddsData[2], ddsData[1], ddsData[0], rate);
#endif
   return rate;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

void	WriteVDDSReg(int slot, unsigned int regAddr, unsigned short regData)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currResource(refClock);
   reg.setResource(currResource);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
#ifdef	REGISTER_IO
   printf("\t\t #### WriteDDSReg : slot %d  regAddr %04X  regData %04X   :: refClock %-20s\n", slot, regAddr, regData, refClock);
#endif
   reg.write(regAddr, regData);
}

unsigned short	ReadVDDSReg(int slot, unsigned int regAddr)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	refClock[128];
   snprintf(refClock, sizeof(refClock), "Slot%d.DDS_ClkRef1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currResource(refClock);
   reg.setResource(currResource);

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   unsigned short  regData = reg.read(regAddr);
#ifdef	REGISTER_IO
   printf("\t\t #### ReadVDDSReg : slot %d  regAddr %04X  regData %04X   :: refClock %-20s\n", slot, regAddr, regData, refClock);
#endif
   return regData;
}

void	WriteVTHATReg(int slot, unsigned int regAddr, unsigned short regData)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currResource(waveGuide);
   reg.setResource(currResource);
#ifdef	REGISTER_IO
   printf("\t\t #### WriteVTHATReg : slot %d  regAddr %04X  regData %04X   :: waveGuide %-20s\n", slot, regAddr, regData, waveGuide);
#endif
   reg.write(regAddr, regData);
}

unsigned short	ReadVTHATReg(int slot, unsigned int regAddr)
{
   Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
   char	waveGuide[128];
   snprintf(waveGuide, sizeof(waveGuide), "Slot%d.WaveG_RX1", slot);
   Core::Register& reg(hwc.getRegister());
   Core::Resource currResource(waveGuide);
   reg.setResource(currResource);

   unsigned short  regData = reg.read(regAddr);
#ifdef	REGISTER_IO
   printf("\t\t #### ReadVTHATReg  : slot %d  regAddr %04X  regData %04X   :: waveGuide %-20s\n", slot, regAddr, regData, waveGuide);
#endif
   return regData;
}


// returns the Tx path based on frequency and level
const int NUM_SRC_FREQ_RNGS = 2;
const int NUM_SRC_LEV_RNGS = 2;
int GetSourcePath(const double frequency, const double level, const double awgFilter)
{
   // frequency
   double frequencies[NUM_SRC_FREQ_RNGS] = { 57e9, 66e9 };
   int i_frequency;
   for (i_frequency = 0; i_frequency < NUM_SRC_FREQ_RNGS; i_frequency++) if (frequency <= frequencies[i_frequency]) break;

   // level
   double levels[NUM_SRC_LEV_RNGS] = { -10.0, 10.0 };
   int i_level;
   for (i_level = 0; i_level < NUM_SRC_LEV_RNGS; i_level++) if (level <= levels[i_level]) break;

   // path
   int paths[NUM_SRC_LEV_RNGS][NUM_SRC_FREQ_RNGS] =
   {
      //	60GHz  64GHz
      {       1,     1 }, // -20dBm 100K AWG Filter
      {       2,     2 }  // -6dBm  100k AWG Filter
   };
   int path = paths[i_level][i_frequency];

   if (awgFilter <= 50e6)
      path = path + 2; 



   // return path
   return path;
}


// returns the Rx path based on frequency and level
const int NUM_MSR_FREQ_RNGS = 3;
const int NUM_MSR_LEV_RNGS = 3;
int GetMeasurePath(const double frequency, const double level)
{
   // frequency
   double frequencies[NUM_MSR_FREQ_RNGS] = { 60e9, 62e9, 66e9 }; //last freq has to be absoloute max possible
   int i_frequency;
   for (i_frequency = 0; i_frequency < NUM_MSR_FREQ_RNGS; i_frequency++) if (frequency <= frequencies[i_frequency]) break;

   // level
   double levels[NUM_MSR_LEV_RNGS] = { -60.0, -35.0, 10.0 };
   int i_level;
   for (i_level = 0; i_level < NUM_MSR_LEV_RNGS; i_level++) if (level <= levels[i_level]) break;

   // path
   int paths[NUM_MSR_LEV_RNGS][NUM_MSR_FREQ_RNGS] =
   {
      //	60GHz  64GHz
      {       3,     3,   3 }, // -15
      {       2,     2,   2 },  //-35
      {       1,     1,   1 }  //-60
   };
   int path = paths[i_level][i_frequency];

   // return path
   return path;
}

// programs the Rx section
void SetRx(const int slot, const int chan, const int reg, const int data)
{
   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   if (chan == 1)
   {
      WriteVTHATReg(slot, RX1_WAVEG, RX1_WAVEG_RW | reg | data);
      WriteVTHATReg(slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER);
   } else if (chan == 2)
   {
      WriteVTHATReg(slot, RX2_WAVEG, RX2_WAVEG_RW | reg | data);
      WriteVTHATReg(slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER);
   }
}

// programs the Tx section
double SetTx(const int slot, const int chan, const int reg, const int data, const double time)
{
   double total_time = 0.0;
   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   if (chan == 1)
   {
      WriteVTHATReg(slot, TX1_WAVEG, TX1_WAVEG_RW | reg | data);
      WriteVTHATReg(slot, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER);
      if (time > 0.0) total_time = WaitForWaveGuide(slot, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, time);
   } else if (chan == 2)
   {
      WriteVTHATReg(slot, TX2_WAVEG, TX2_WAVEG_RW | reg | data);
      WriteVTHATReg(slot, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER);
      if (time > 0.0) total_time = WaitForWaveGuide(slot, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, time);
   }
   return total_time;
}

// programs the Tx IF attenuator
double SetTxIfAttenIndex(const int slot, const int chan, const int index)
{
   unsigned short data = (index & 0x000F) << 4;    //	bits 7:4
   data |= 0X000F;                                         //	IF filter alignment RF mixer (normal operation)
#ifdef	SHOW_DCV
   printf("\t #### SetTxIfAttenIndex       : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, data);
#endif
   return SetTx(slot, chan, WAVEG_REG_07, data, 1.03e-3);
}

// programs the Tx IF filter
void SetTxIfFilterIndex(const int slot, const int chan, const int index)
{
   unsigned short data = (index & 0x0007) << 3;    //	bits 5:3
   data &= 0X003F;                                                         //	do not allow bits 6 and 7 to be high : power downs
#ifdef	SHOW_DCV
   printf("\t #### SetTxIfFilterIndex      : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, data);
#endif
   SetTx(slot, chan, WAVEG_REG_01, data, 0.0);
}

// programs the Rx IF attenuator
void SetRxIfAttenIndex(const int slot, const int chan, const int index)
{
   unsigned short data = (index & 0x000F) << 4;    // bits 7:4
   data |= 0X000F;                                                             // IF filter alignment RF mixer (normal operation)
#ifdef	SHOW_DCV
   printf("\t #### SetRxIfAttenIndex       : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, data);
#endif
   SetRx(slot, chan, WAVEG_REG_05, data);
}

// programs the Rx IF filter
void SetRxIfFilterIndex(const int slot, const int chan, const int	index)
{
   unsigned short data = index & 0X0007; // bits 2:0
#ifdef	SHOW_DCV
   printf("\t #### SetRxIfFilterIndex      : slot %d chan %d  index %04X ) ) : regData %04X\n", slot, chan, index, data);
#endif
   SetRx(slot, chan, WAVEG_REG_08, data);
}

// programs the Rx BB filter
void SetRxBBFilterIndex(const int slot, const int chan, const int	hp_index, const int lp_index)
{
   int orderLookup[4] = { 0, 2, 1, 3 };
   unsigned short	data  = (orderLookup[hp_index] & 0x0003) << 6;  // bits 6:7	High Pass value
   data |= (orderLookup[lp_index] & 0x0003) << 4;                                  // bits 4:5 Low  Pass value
   data |= 0x0003;                                                                                               //	normal operation
#ifdef	SHOW_DCV
   printf("\t #### SetRxBBFilterIndex      : slot %d chan %d  HPindex %04X  LPindex %04X ) : regData %04X\n", slot, chan, hp_index, lp_index, data);
#endif
   SetRx(slot, chan, WAVEG_REG_03, data);
}

// programs the Rx BB coarse attenuator
void SetRxBBAttenCoarseIndex(const int slot, const int chan, const int coarse_atten_1, const int coarse_atten_2)
{
   //                   0dB		 6dB		12dB		18dB
   int atten_1[] = { 0x0000, 0x0008, 0x0004, 0x000C };
   int atten_2[] = { 0x0000, 0x0002, 0x0001, 0x0003 };
   unsigned short data = atten_2[coarse_atten_2] | atten_1[coarse_atten_1];
#ifdef	SHOW_DCV
   printf("\t #### SetRxBBAttenCoarseIndex : slot %d chan %d  coarseAtten1 %04X  coarseAtten2 %04X ) : regData %04X\n", slot, chan, coarse_atten_1, coarse_atten_2, data);
#endif
   SetRx(slot, chan, WAVEG_REG_01, data);
}

// programs the Rx BB fine attenuator
void SetRxBBAttenFineIndex(const int slot, const int chan, const int fine_atten_I, const int fine_atten_Q)
{
   int orderLookup[6] = { 0, 4, 2, 6, 1, 5 };
   unsigned short data = (orderLookup[fine_atten_I] << 5) + (orderLookup[fine_atten_Q] << 2);          //	I channel bits 5:7 / Q channel bits 2:4
#ifdef	SHOW_DCV
   printf("\t #### SetRxBBAttenFineIndex   : slot %d chan %d  fineAttenI %04X  fineAttenQ %04X ) : regData %04X\n", slot, chan, fine_atten_I, fine_atten_Q, data);
#endif
   SetRx(slot, chan, WAVEG_REG_02, data);
}
/*
    // source path settings structure
    struct SOURCE_SETTINGS
    {
        int    IFAttenuator;
        int    IFFilter;
        double AWGRange;
        double AWGFilter;
        double AWGWaveformGain;
    };
*/
// measure path settings structure
struct MEASURE_SETTINGS
{
   int IFAttenuator;
   int IFFilter;
   int BBFilterLP;
   int BBFilterHP;
   int BBAtennuatorCoarse1;
   int BBAtennuatorCoarse2;
   int BBAttenuatorFineI;
   int BBAttenuatorFineQ;
};

MEASURE_SETTINGS GetMeasureSettings(int path)
{
   // measure settings
   MEASURE_SETTINGS settings[] =
   { //   IFA   IFF BBFLP BBFHP BBAC1 BBAC2 BBAFI BBAFQ
      {     15,    0,    0,    0,    0,    0,    0,    0 }, // path 1
      {     15,    0,    0,    0,    0,    0,    0,    0 }  // path 2
   };

   // return seetings for path
   return settings[path - 1];
}

// program Tx section
void SetMeasurePath(int slot, int chan, int path)
{
   // get path settings
   MEASURE_SETTINGS settings = GetMeasureSettings(path);

   // program hardware
   SetRxIfAttenIndex(slot, chan, settings.IFAttenuator);
   SetRxIfFilterIndex(slot, chan, settings.IFFilter);
   SetRxBBFilterIndex(slot, chan, settings.BBFilterHP, settings.BBFilterLP);
   SetRxBBAttenCoarseIndex(slot, chan, settings.BBAtennuatorCoarse1, settings.BBAtennuatorCoarse2);
   SetRxBBAttenFineIndex(slot, chan, settings.BBAttenuatorFineI, settings.BBAttenuatorFineQ);
}

// program Rx section
void SetSourcePath(int slot, int chan, int path)
{
   // get path settings
   ViperDiag::SOURCE_SETTINGS settings = ViperDiag::GetSourceSettings(path);

   // program hardware
   SetTxIfAttenIndex(slot, chan, settings.IFAttenuator);
   SetTxIfFilterIndex(slot, chan, settings.IFFilter);
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

const	double	m_sourcePllN 	= 64;
const	double	m_measPllN 		= 56;

const	double	 defaultSwgRange 	= 1.25;
const	double	 defaultSwgDigRange	= 0.8;
const	double	 defaultSwgAnaRange	= 1.0;
const	double	 defaultMsrRange 	= 0.077; //0.3125;

const	double    defaultShadowIFAttenuator = 12;

double			SourcePllN = m_sourcePllN;
double			m_sourceRfFreq;
double			m_sourceRefClockFreq;

FloatM			SWGDigGain(defaultSwgDigRange);       //	changes	- +/- 1.0V max
FloatM			SWGAnaGain(defaultSwgAnaRange);       //	changes	- +1.0V max, output range/5 min
FloatM			SWGRange(defaultSwgRange);          //	changes	- ranges 156.25mV to 2.5V into 50 ohm
                                             //	        - ranges 312.5 mV to 5.0V across 50 ohm
int                     shadowIFAttenuator; 

double			MeasurePllN = m_measPllN;
double			m_measRfFreq;
double			m_measRefClockFreq;

FloatM 			DIGRange(defaultMsrRange);         //	changes	- +/- 5.0V to +/- 78mV
UnsignedS 		numMeasSamples;

FloatM			fourierFreq;
FloatM			averages;

// cache the path for 2 channels (do we need more than that?)
int measurePath[2];
// cache the digitizer filter frequency for 2 channels (do we need more than that?)
int measureDIGFilter[2];
}

Viper 		VIPER;
ViperDiag 	VIPERDIAG;

StiAwgHsb            *SwgHsbLegDriver = NULL; // Ptr to legacy driver

Viper::Viper(void)
{
   //	Pasternack divider ratio values for either transmitter or receiver
   //
   m_NToDividerMap[53] = 0x15;
   m_NToDividerMap[53.5] = 0x14;
   m_NToDividerMap[54] = 0x13;
   m_NToDividerMap[54.5] = 0x12;
   m_NToDividerMap[55] = 0x11;
   m_NToDividerMap[55.5] = 0x10;
   m_NToDividerMap[56] = 0x1F;
   m_NToDividerMap[56.5] = 0x00;
   m_NToDividerMap[57] = 0x01;
   m_NToDividerMap[57.5] = 0x02;
   m_NToDividerMap[58] = 0x03;
   m_NToDividerMap[58.5] = 0x04;
   m_NToDividerMap[59] = 0x05;
   m_NToDividerMap[59.5] = 0x06;
   m_NToDividerMap[60] = 0x07;
   m_NToDividerMap[60.5] = 0x08;
   m_NToDividerMap[61] = 0x09;
   m_NToDividerMap[61.5] = 0x0A;
   m_NToDividerMap[62] = 0x0B;
   m_NToDividerMap[62.5] = 0x0C;
   m_NToDividerMap[63] = 0x0D;
   m_NToDividerMap[63.5] = 0x0E;
   m_NToDividerMap[64] = 0x0F;

   //	Pasternack VCO band tuning bits for either transmitter or receiver
   //
   m_FreqToVcoBandMap[57e9] = 0x0;
   m_FreqToVcoBandMap[57.24e9] = 0x01;
   m_FreqToVcoBandMap[57.5e9] = 0x00;
   m_FreqToVcoBandMap[57.78e9] = 0x01;
   m_FreqToVcoBandMap[58e9] = 0x01;
   m_FreqToVcoBandMap[58.32e9] = 0x02;
   m_FreqToVcoBandMap[58.5e9] = 0x01;
   m_FreqToVcoBandMap[58.86e9] = 0x02;
   m_FreqToVcoBandMap[59e9] = 0x02;
   m_FreqToVcoBandMap[59.4e9] = 0x03;
   m_FreqToVcoBandMap[59.5e9] = 0x02;
   m_FreqToVcoBandMap[59.94e9] = 0x03;
   m_FreqToVcoBandMap[60e9] = 0x03;
   m_FreqToVcoBandMap[60.48e9] = 0x04;
   m_FreqToVcoBandMap[60.5e9] = 0x03;
   m_FreqToVcoBandMap[61.02e9] = 0x04;
   m_FreqToVcoBandMap[61.0e9] = 0x04;
   m_FreqToVcoBandMap[61.56e9] = 0x05;
   m_FreqToVcoBandMap[61.5e9] = 0x04;
   m_FreqToVcoBandMap[62.1e9] = 0x05;
   m_FreqToVcoBandMap[62e9] = 0x05;
   m_FreqToVcoBandMap[62.64e9] = 0x06;
   m_FreqToVcoBandMap[62.5e9] = 0x05;
   m_FreqToVcoBandMap[63.18e9] = 0x06;
   m_FreqToVcoBandMap[63.0e9] = 0x06;
   m_FreqToVcoBandMap[63.72e9] = 0x07;
   m_FreqToVcoBandMap[63.5e9] = 0x06;
   m_FreqToVcoBandMap[64e9] = 0x07;
   m_FreqToVcoBandMap[64.8e9] = 0x07;

}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Initialization
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void Viper::Initialize()
{
   UTL_RESOURCE_MANAGER *UtlResourceManager = UTL_RESOURCE_MANAGER::instance();

   if (viperPins.GetNumPins() < 1)
   {
      int	viperResourceType = UtlResourceManager->GetResourceType("VIPER");
      int	viperResource[8];
      memset(viperResource, 0, sizeof(viperResource));
      if (viperResourceType > -1)
      {
         int	viperResourceNum  = UtlResourceManager->GetResourceNum(viperResourceType);
         for (int idx = 0; idx < viperResourceNum; idx++)
         {
            viperResource[idx] = UtlResourceManager->GetResource(viperResourceType, idx);
         }
         viperPins = UTL_GetIPinMLFromResources(viperResource, viperResourceNum);
      } else
      {
         UTL_ReportError(UTL_ERR_RESOURCE_UNAVAILABLE, "Viper not found in tester\n");
         return;
      }
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = viperPins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      SetDDSPostDelay(slot,         		  1.0e-6);
      GetDDSPostDelay(slot);
      InitializeAllClocks(slot);
      SetRefFrequency(slot, VIPER_REFCLK_1,   0.0e6);
      SetRefFrequency(slot, VIPER_REFCLK_2,   0.0e6);
      ResetWaveGuide(slot);
      TIME.Wait(1.0e-3);
   }
   for (pinIter = viperPins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      SetSourceFrequency(slot, chan, 			100.0e6);
      SetMeasureFrequency(slot, chan, 			100.0e6);
      InitializeXmitter(slot, chan);
      InitializeReceiver(slot, chan);
      SetWaveGuideConnection(slot, chan, VIPER_AWG_TO_DUT, VIPER_I_Q);      //	TX (dis)connection
      SetWaveGuideConnection(slot, chan, VIPER_DIG_TO_DUT, VIPER_I_Q);      //	RX (dis)connection
   }

   SWGDigGain = defaultSwgDigRange;
   SWGAnaGain = defaultSwgAnaRange;
   SWGRange   = defaultSwgRange;
   DIGRange   = defaultMsrRange;
   shadowIFAttenuator = defaultShadowIFAttenuator;

   if (SwgHsbLegDriver == NULL)
   {
      static	bool	CheckForSwgHSB = true;
      if (CheckForSwgHSB)
      {
         SwgHsbLegDriver = (StiAwgHsb *)GetIDriverPointer(TH_SLOT_AWGHSB);
         if (SwgHsbLegDriver == NULL)
         {
            printf("\n\t ##### Did not find the SwgHsb legacy driver\n\n");
         }
         CheckForSwgHSB = false;
      }
   }

#if 0
   StiAwgHsbBoard*  board  = SwgHsbLegDriver->GetBoard ( 2 );
   StiAwgHsbShadow* shadow = board->GetShadowPtr();;
   unsigned int divider =  shadow->GetVcoDivider();
   printf( "\t    ##### WELL HELLLOOOOO !!!! : divider %d\n", divider );
#endif

   if (swgHsbPins.GetNumPins() < 1)
   {
      int	swghsbResource[4] = { 0, 0, 0, 0 };
      int	swghsbResourceType = UtlResourceManager->GetResourceType("SWGHSB");
      if (swghsbResourceType > -1)
      {
         UTL_RESOURCE_DESCRIPTOR *swgHsbRDPtr = UtlResourceManager->GetDescriptorByResourceType(swghsbResourceType);
         swghsbResource[0] = swgHsbRDPtr->GetResource("Slot2.AWG_1_BP");
         swghsbResource[1] = swgHsbRDPtr->GetResource("Slot2.AWG_2_BP");
         swghsbResource[2] = swgHsbRDPtr->GetResource("Slot4.AWG_1_BP");
         swghsbResource[3] = swgHsbRDPtr->GetResource("Slot4.AWG_2_BP");
         if ((swghsbResource[0] > -1) && (swghsbResource[1] > -1) && (swghsbResource[2] > -1) && (swghsbResource[3] > -1))
         {
            swgHsbPins = UTL_GetPinMLFromResources(swghsbResource, 4);
            swgHsbIPins = swgHsbPins[0] + swgHsbPins[2];
            swgHsbQPins = swgHsbPins[1] + swgHsbPins[3];
         } else if ((swghsbResource[0] > -1) && (swghsbResource[1] > -1))
         {
            swgHsbPins = UTL_GetPinMLFromResources(swghsbResource, 2);
            swgHsbIPins = swgHsbPins[0];
            swgHsbQPins = swgHsbPins[1];
         }
      }
   }
#if 0
   if ( swgHsbPins.GetNumPins() > 0 )
   {
      DSP.Initialize(swgHsbPins);             //	will happen in SetSource
   }
#endif

   if (digHsbPins.GetNumPins() < 1)
   {
      int	dighsbResource[4] = { 0, 0, 0, 0 };
      int	dighsbResourceType = UtlResourceManager->GetResourceType("DIGHSB");
      if (dighsbResourceType > -1)
      {
         UTL_RESOURCE_DESCRIPTOR *digHsbRDPtr = UtlResourceManager->GetDescriptorByResourceType(dighsbResourceType);
         dighsbResource[0] = digHsbRDPtr->GetResource("Slot3.DIG_1_BP");
         dighsbResource[1] = digHsbRDPtr->GetResource("Slot3.DIG_2_BP");
         dighsbResource[2] = digHsbRDPtr->GetResource("Slot5.DIG_1_BP");
         dighsbResource[3] = digHsbRDPtr->GetResource("Slot5.DIG_2_BP");
         if ((dighsbResource[0] > -1) && (dighsbResource[1] > -1) && (dighsbResource[2] > -1) && (dighsbResource[3] > -1))
         {
            digHsbPins = UTL_GetPinMLFromResources(dighsbResource, 4);
            digHsbIPins = digHsbPins[0] + digHsbPins[2];
            digHsbQPins = digHsbPins[1] + digHsbPins[3];
         } else if ((dighsbResource[0] > -1) && (dighsbResource[1] > -1))
         {
            digHsbPins = UTL_GetPinMLFromResources(dighsbResource, 2);
            digHsbIPins = digHsbPins[0];
            digHsbQPins = digHsbPins[1];
         }
      }
   }
#if 0
   if ( digHsbPins.GetNumPins() > 0 )
   {
      DSP.Initialize(digHsbPins);             //	will happen in SetMeasure
   }
#endif

#ifdef SHOW_RESOURCES
   std::cout << "\t ####### Viper   pin : " << viperPins   << std::endl;
   std::cout << "\t         Swghsb  pin : " << swgHsbPins  << std::endl;
   std::cout << "\t         SwgIhsb pin : " << swgHsbIPins << std::endl;
   std::cout << "\t         SwgQhsb pin : " << swgHsbQPins << std::endl;
   std::cout << "\t         Dighsb  pin : " << digHsbPins  << std::endl;
   std::cout << "\t         DigIhsb pin : " << digHsbIPins << std::endl;
   std::cout << "\t         DigQhsb pin : " << digHsbQPins << std::endl;
#endif
#if 0
   double*f = VIPERDIAG.GetCalObject()->Get((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)0, 1, 1, 1, 1, 1, 0, 0, 0, 59e9);
   if (f)
   std::cout << f[0] << std::endl;
#endif
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Reference Clock
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void Viper::SetRefClock(const PinM& pin, VIPER_RefClockM refClk, FloatM rate)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   UnsignedM  TuningWord = (UnsignedM)(twoTo18th * rate);

   utl_IPinMLIter 	 pinIter;
   utl_IREnumMIter  refClkIter(refClk, 	pinIter);
   utl_IRFloatMIter rateIter(rate, 	pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      SetRefFrequency(slot, (VIPER_RefClockS)(*refClkIter), *rateIter);
   }
}

FloatM Viper::GetRefClockFrequency(const PinM& pin, VIPER_RefClockM refClk)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	rate(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return rate;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IREnumMIter   refClkIter(refClk, 	pinIter);
   utl_IRWFloatMIter rateIter(rate, 	pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      *rateIter = GetRefFrequency(slot, (VIPER_RefClockS)(*refClkIter));
   }
   return rate;
}

void Viper::TerminateClock(const PinM& pin, VIPER_RefClockM refClk)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   utl_IPinMLIter 	 pinIter;
   utl_IREnumMIter  refClkIter(refClk, 	pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ClockTermination(slot, chan, (VIPER_RefClockS)(*refClkIter), true);

      //	only TX and RX have switch registers with pull downs, ref clocks do not
      if ((*refClkIter) == VIPER_TX)
      {
         SetSourceFrequency(slot, chan, 100.0e6);
      } else if ((*refClkIter) == VIPER_RX)
      {
         SetMeasureFrequency(slot, chan, 100.0e6);
      } else if ((*refClkIter) == VIPER_REFCLK_1)
      {
         SetRefFrequency(slot, VIPER_REFCLK_1,   0.0e6);
      } else if ((*refClkIter) == VIPER_REFCLK_2)
      {
         SetRefFrequency(slot, VIPER_REFCLK_2,   0.0e6);
      }
   }
}


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Source
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void Viper::SetSource(const PinM& 	pin,
                      const FloatM   	RF_Freq,
                      const FloatM   	Level,
                      const FloatS1D 	I_Array,
                      const FloatS1D 	Q_Array,
                      const FloatM   	sampleRate,
                      const FloatM  	SWG_Filter,
                      const BoolS    	reload,
                      const StringS  	waveName,
                      const UnsignedS loops)
{

   bool trace = true;
   IntS	pathIndex(0);
   bool quit = false;

   if (trace)  std::cout << "Viper Pin Name: " << pin << std::endl;

   FloatS awgWaveFormGain;

   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   if (trace)  std::cout << "Viper Valid Pin: " << pin << std::endl;

   UnsignedM 	Loops(loops);

   utl_IPinMLIter    pinIter = ipins.Begin();
   utl_IRFloatMIter levelIter(Level, 		pinIter);
   utl_IRFloatMIter freqIter(RF_Freq,  	pinIter);
   utl_IRFloatMIter rateIter(sampleRate, pinIter);

   utl_IRFloatMIter filterIter(SWG_Filter, pinIter);
   
   pathIndex = GetSourcePath(*freqIter, *levelIter, *filterIter);


   ViperDiag::SOURCE_SETTINGS sourceSettings;
   sourceSettings = ViperDiag::GetSourceSettings(pathIndex);



   FloatM1D iArray(I_Array);
   FloatM1D qArray(Q_Array);
   StringS WaveformName;  
   StringS WaveformNameQ;  
   StringS newWaveName;
   bool reloadWaveForm  = true;
   double gain = 0.5;



   PinML swgPinI;
   PinML swgPinQ;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      if (trace)  std::cout << "Inside Pin Loop: " << std::endl;
      int 	inst = (*pinIter).GetInstance();
      if (trace)  std::cout << "Pin Instance: " <<inst  <<std::endl;
      swgPinI += swgHsbIPins[inst];
      swgPinQ += swgHsbQPins[inst];

	 	if (trace)  std::cout << "  AWGIPin Name: " << swgPinI<< " ::  AWGQPin Name: " << swgPinQ<< std::endl;
		if (trace) std::cout << "  Source RF Freq: " <<  CONV.FloatToString(*freqIter)     << std::endl;

      //Check if waveform is already loaded
      newWaveName =  waveName + CONV.FloatToString(*freqIter);
      if (trace)  std::cout << "WaveForm Name: " << newWaveName << std::endl;
      WaveformName  = newWaveName;
      WaveformNameQ   = newWaveName + "Q";
      StringS1D waveFormNames = DSP.GetWaveformNames(swgPinI[0]);
      bool waveFormExists = waveFormNames.AnyEqual(WaveformName);
      if (trace)  std::cout << "waveFormExists: " << waveFormExists << std::endl;

      if ((waveFormExists==true)  && (reload == false)) 
         reloadWaveForm = false;
      else
          reloadWaveForm = true;

	  int	slot = (* pinIter).GetBoardSlot();
	  int	chan = (* pinIter).GetBoardChannel();
			m_SrcRfFreq	   [ slot ][ chan ] = *freqIter;
			m_SrcLevel	   [ slot ][ chan ] = *levelIter;
			m_SrcSampleRate[ slot ][ chan ] = *rateIter;
			m_SrcFilter	   [ slot ][ chan ] = *filterIter;
			m_Waveform	   [ chan ]			= waveName;
			m_SrcLoops	   [ slot ][ chan ] = loops;

#ifdef	SOURCE_DEBUG
	  printf( "\t  ####  SetSource ( sl %d, ch %d ) : %.3g, %.5f, %.3g, %.3g, %4d,  %s\n",
				slot, chan, m_SrcRfFreq[ slot ][ chan ], m_SrcLevel[ slot ][ chan ], m_SrcSampleRate[ slot ][ chan ], 
				m_SrcFilter[ slot ][ chan ], m_SrcLoops[ slot ][ chan ], ((std::string)m_Waveform[ chan ]).c_str() );
#endif
   }

   PinML   swgPins = swgPinI + swgPinQ;
#if 0
   std::cout<<"\t\t        swgPinI" << swgPinI <<std::endl;
   std::cout<<"\t\t        swgPinQ" << swgPinQ <<std::endl;
   std::cout<<"\t\t        swgPins" << swgPins <<std::endl;
#else
#endif


      if (trace) std::cout << "\t connecting Swg Pins: " << swgPins << std::endl;
      DSP.Connect(swgPins,	DSP_TO_DUT, DSP_MODE_DIFF);




   if (reloadWaveForm)
   {



      if (trace) std::cout << "\t Setting Common Mode Offset Mode: DSP_OFFSET_INTERNAL"  << std::endl;
      DSP.SetOffsetMode(swgPins,	DSP_OFFSET_INTERNAL);

      if (trace) std::cout << "\t SetCommonModeOffset: " << 1.5 / 2 << std::endl;
      DSP.SetCommonModeOffset(swgPins,	1.5 / 2);

      if (trace) std::cout << "\t DefineWaveforms." << std::endl;
      DSP.DefineWaveform(WaveformName,	swgPinI);
      DSP.DefineWaveform(WaveformNameQ,	swgPinQ);

   } //if reloadWaveForm
   if (trace) std::cout << "  Entering Pin Loop." << std::endl;
   FloatS1D	IBalanceOffset(2, 0.0);
   FloatS1D	QBalanceOffset(2, 0.0);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      //int 	slot = (*pinIter).GetBoardSlot();
      int 	chan = (*pinIter).GetBoardChannel();
      SITE 	site = (*pinIter).GetSite();
      int 	inst = (*pinIter).GetInstance();

        
        
if (trace)
      std::cout << "\t  pathIndex: " << pathIndex << "  AWGRange :  " <<  sourceSettings.AWGRange <<std::endl;

      VIPERDIAG.SetCarrierFrequency(pin, (*freqIter));

      if (reloadWaveForm)
      {
        
         VIPERDIAG.SetTxIfFilterIndex(pin, sourceSettings.IFFilter);

         if (trace)  std::cout << "\t  Getting Offset Calfactors.Chan " <<  chan << "  pathIndex: " << pathIndex << "  freq: " << (double)(*freqIter)<<  std::endl;
         double  *OffsetCalFactors = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_SRC_DC_OFFSET, int(chan), pathIndex, 0, 0, 0, 0, 0, 0, (double)(*freqIter));
         IBalanceOffset[inst] = OffsetCalFactors ? OffsetCalFactors[0] : 0.0;
         QBalanceOffset[inst] = OffsetCalFactors ? OffsetCalFactors[1] : 0.0;
         if (trace)  std::cout << "\t  OffsetCalFactors. IBalanceOffset: " << IBalanceOffset << "  QBalanceOffset: " << QBalanceOffset << std::endl;


         FloatS1D iArray2(I_Array);
         FloatS1D qArray2(Q_Array);
         NormalizeToRss(iArray2, qArray2);
         if (trace) std::cout << "\t  Max Value I Array After Correction: " << MATH.Max(qArray2) <<  std::endl;

         
         double  *IQImbalance  = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, int(chan), pathIndex, 0, 0, 0, 0, 0,0, (double)(*freqIter));
          //     FloatS	IQGainImbalance = IQImbalance ? IQImbalance[0] : 0.0;
          //     FloatS	IQQuadrature  	= IQImbalance ? IQImbalance[1] : 0.0;
          //     FloatS	IQSkew 		= IQImbalance ? IQImbalance[2] : 0.0;
               //if (trace) std::cout << "\t  CalFactors IQGainImbalance: " << IQGainImbalance << "  IQQuadrature: " << IQQuadrature << "  IQSkew: " << IQSkew << std::endl;


               if (!IQImbalance) 
               {
                  quit = true;
                  continue;
               }

ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();

FloatS1D toneArray(calSettings.MaxTones + 1);
FloatS1D gainArray(calSettings.MaxTones + 1);
FloatS1D phaseArray(calSettings.MaxTones +1);

int numTones =0;
int calAWGToneIndex =0;
toneArray = 0;
gainArray = 0;
phaseArray =0;

               toneArray[0] = 0;
               gainArray[0] = IQImbalance[1];
               phaseArray[0] = MATH.Rad(IQImbalance[2]);
               int index = 0;
               for (int n = 1; n < calSettings.MaxTones+1; ++n)
               {
			  //std::cout<< "\t  Set Source IQ Cal Factors "<<IQImbalance[index] <<std::endl;

                  if (IQImbalance[index] == -1)
                  {
                     numTones = n;
                     n = calSettings.MaxTones; //Kill the Loop
                     continue;
                  }
                  
                  toneArray[n] = IQImbalance[index];
                  ++index;
                  gainArray[n] = IQImbalance[index];
                  ++index;
                  phaseArray[n] =MATH.Rad(IQImbalance[index]); 
                  ++index;

                  //TODO Remove this when RF Gain is applied in ApplyModcalFactors
                  if (toneArray[n] == calSettings.CalAWGTone) 
                  {
				 if (trace)  std::cout<<"\t  Found Cal Tone."  << std::endl;
                    calAWGToneIndex = n;
                  }
               }

               toneArray.Resize(numTones);
               gainArray.Resize(numTones);
               phaseArray.Resize(numTones);

awgWaveFormGain = sourceSettings.AWGWaveformGain;

double *calFactors = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(chan),  pathIndex, 0, 0, 0, 0, 0, 0, *freqIter);
FloatS1D  rfGainArray;
rfGainArray.Resize(numTones);
for ( int n = 0; n<  numTones; ++n) 
{
   rfGainArray[n] = calFactors[n];
		  // std::cout<<"\t  RF Gain calfactor: "  << rfGainArray[n]  << std::endl;

}

if (calFactors)
{
   gain = calFactors[calAWGToneIndex];
   rfGainArray = rfGainArray/calFactors[calAWGToneIndex];  //Create a relative Gain array.
		  // std::cout<<"\t  RF Gain Relative calfactor : "  << gain  << std::endl;
}
else continue;

   //interpolate the complete phase array
UnsignedS numAwgSamples = I_Array.GetSize();
   FloatS1D tempRFGainArray;
   FloatS1D relRFainArray(numAwgSamples);

   relRFainArray[0] = 1;

      IntS start=1;
      IntS tone1BinNumber;
      IntS tone2BinNumber;
   for (IntS x=0;x < rfGainArray.GetSize() - 1; ++x ) 
   {

      tone1BinNumber = BinNumberReal(toneArray[x],*rateIter,numAwgSamples );
      tone2BinNumber = BinNumberReal(toneArray[x+1],*rateIter,numAwgSamples );

      tempRFGainArray = MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(rfGainArray[x]),FloatS(rfGainArray[x+1]));

      //put these values in the correct segment of rfGainArray 
      VP.Pick(tempRFGainArray,0,1,relRFainArray  ,start,2,tempRFGainArray.GetSize()); 
      VP.Pick(tempRFGainArray,0,1,relRFainArray  ,start+1,2,tempRFGainArray.GetSize()); 

      start= start + tempRFGainArray.GetSize() * 2;
   }//for x

 /*  
   FloatS RBW = *rateIter/numAwgSamples;
   for (int n =0; n<relRFainArray.GetSize(); n=n+2)
   {
      std::cout<< "\t  Freq: " << n*RBW/2 <<"  Calfactor: "  << relRFainArray[n]<<std::endl;
   }
*/


//Apply the source RF Gain calfactors
    FloatS1D iArrayTemp = MATH.FFT(iArray2);
    FloatS1D qArrayTemp = MATH.FFT(qArray2);


    iArrayTemp = iArrayTemp * relRFainArray;
    qArrayTemp = qArrayTemp * relRFainArray;


    iArray2 = MATH.InverseFFT(iArrayTemp);
    qArray2 = MATH.InverseFFT(qArrayTemp);

               if (trace) 
                  for (int n = 0; n < numTones;  ++n)
                  {
                     std::cout<<"\t  RF Source Gain: " <<  calFactors[n]    <<"  Set Source. Tone: " << toneArray[n] << "  Gain:  " <<    gainArray[n]  << "  Phase" <<phaseArray[n]<<std::endl;
                  }

             FloatS1D retArray;
             retArray=  VIPERDIAG.ApplyModCalFactors(iArray2, qArray2,toneArray, phaseArray,gainArray,  *rateIter );
             iArray2 = retArray;

         FloatS maxValI = MATH.Max(iArray2);
         FloatS maxValQ = MATH.Max(qArray2);
         FloatS minValI = MATH.Min(iArray2);
         FloatS minValQ = MATH.Min(qArray2);
         FloatS maxVal;
         FloatS minVal;

         if (maxValI > maxValQ)
            maxVal = maxValI;
         else 
            maxVal = maxValQ;

         if (minValI < minValQ)
            minVal = minValI;
         else 
            minVal = minValQ;


         if (maxVal < MATH.Abs(minVal)) 
               maxVal = MATH.Abs(minVal);

         if (maxVal >= 1)
         {
            if (trace) 
               std::cout << "\t  Adjusting I Array Max Val: " << maxVal <<  std::endl;
            iArray2 = iArray2 / (maxVal + 0.00001);
            qArray2 = qArray2 / (maxVal + 0.00001);
         }
  // std::cout << "I Array Max Val: " <<  MATH.Max(iArray2) << "\tQ Array Max Val: " <<  MATH.Max(qArray2) << std::endl;

         iArray[site] = iArray2;
         qArray[site] = qArray2;

         if (trace) std::cout << "\t  Set I Awg Sample rate: " << *rateIter <<  std::endl;
         DSP.SetSampleRate(WaveformName,	*rateIter);

         if (trace) std::cout << "\t  Set I Filter : " << sourceSettings.AWGFilter <<  std::endl;
         DSP.SetFilter(WaveformName,	DSP_FILTER_LOW_PASS, sourceSettings.AWGFilter);

         if (trace) std::cout << "\t  Set I Range : " << sourceSettings.AWGRange <<  std::endl;
         DSP.SetRange(WaveformName,	sourceSettings.AWGRange);

         if (trace) std::cout << "\t  Set I Loop Count : " << Loops <<  std::endl;
         DSP.SetLoopCount(WaveformName,	Loops);
         if (iArray != UTL_VOID) 
         {
            if (trace) 
               std::cout << "\t  I LoadNormalizedWaveform. Max I Value:" << MATH.Max(iArray) << "\tMax q Value: " << MATH.Max(qArray) <<   std::endl;
            DSP.LoadNormalizedWaveform(WaveformName,	iArray ,true);
         }

		if (trace) std::cout << "\t  Set Analog Gain: " << SWGAnaGain <<  std::endl;
DSP.SetGain(swgPinI, 	SWGAnaGain, 	DSP_ANALOG_GAIN);
} //If reloadWaveForm


if (quit) continue;



//std::cout<<"\t  RF Source CalFactor:" << gain   << std::endl;


//Apply cal factor to Level
FloatS dspGain = gain * MATH.Pow((FloatS)10, (FloatS)(*levelIter) / 20);  

if (trace) 
	std::cout << "\t  RF Cal Factor. Freq: " << *freqIter << "\tGain: "<< gain   << "\tLevel: " << *levelIter << std::endl;

//Apply WaveForm gain to Path Cal Level
awgWaveFormGain *= dspGain;
if (trace) 
	std::cout<<"\t  Setsource WaveFormGain: "  << awgWaveFormGain <<std::endl;
if (awgWaveFormGain > 1)
{
   awgWaveFormGain = 1;
   if (trace) 
   std::cout << "\t  WaveForm Gain too Large. Setting to 1." << std::endl;
}


if (reloadWaveForm)
{
   if (trace) std::cout << "\t  Select Waveform I. " <<  std::endl;
   DSP.Select(WaveformName,	swgPinI);



   //Q WaveForm
   if (trace) std::cout << "\t  Set Q Awg Sample rate: " << *rateIter <<  std::endl;
   DSP.SetSampleRate(WaveformNameQ,	*rateIter);

   if (trace) std::cout << "\t  Set Q Filter : " << sourceSettings.AWGFilter <<  std::endl;
   DSP.SetFilter(WaveformNameQ,	DSP_FILTER_LOW_PASS, sourceSettings.AWGFilter);

   if (trace) std::cout << "\t  Set Q Range : " << sourceSettings.AWGRange  <<  std::endl;
   DSP.SetRange(WaveformNameQ,	sourceSettings.AWGRange);

   DSP.SetLoopCount(WaveformNameQ,	Loops);
   if (qArray != UTL_VOID)
   {
      if (trace) 
         std::cout << "\t  I LoadNormalizedWaveform. Max Q Value:" << MATH.Max(qArray) <<  std::endl;
      DSP.LoadNormalizedWaveform(WaveformNameQ,	qArray,true);
   }

   if (trace) std::cout << "\t  Set Analog Gain Q: " << SWGAnaGain <<  std::endl;
   DSP.SetGain(swgPinQ, 	SWGAnaGain, 	        DSP_ANALOG_GAIN);

} //if reloadWaveForm



if (reloadWaveForm)
{
   if (trace) std::cout << "\t  Select Waveform Q. " <<  std::endl;
   DSP.Select(WaveformNameQ,	swgPinQ);
}

         //dont overload tx when changing levels cause path change
         if (shadowIFAttenuator >=  sourceSettings.IFAttenuator    )
         {
            //Set Dig Gain first

            shadowIFAttenuator = sourceSettings.IFAttenuator;

            if (trace) 
               std::cout << "\t  Viper SetSource. Set Digital Gain I: " << awgWaveFormGain <<  std::endl;
            DSP.SetGain(swgPinI, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);
            if (trace) 
               std::cout << "\t  Viper SetSource. Set Digital Gain Q: " << awgWaveFormGain <<  std::endl;
            DSP.SetGain(swgPinQ, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);

            if (reloadWaveForm)
            {
               if (trace)  std::cout << "\t  Setting Transmit Module: " << pin << std::endl;
               if (trace)  std::cout << "\t  Setting VGA Gain: " << sourceSettings.IFAttenuator << std::endl;
               VIPERDIAG.SetTxIfAttenIndex(pin, sourceSettings.IFAttenuator);
            }
         }

         else
         {
          //else set VGA gain first
            shadowIFAttenuator = sourceSettings.IFAttenuator;
            if (reloadWaveForm)
            {
               if (trace)  std::cout << "\t  Setting Transmit Module: " << pin << std::endl;
               if (trace)  std::cout << "\t  Setting VGA Gain: " << sourceSettings.IFAttenuator << std::endl;
               VIPERDIAG.SetTxIfAttenIndex(pin, sourceSettings.IFAttenuator);
            }
            if (trace) std::cout << "\t  Viper SetSource. Set Digital Gain I: " << awgWaveFormGain <<  std::endl;
            DSP.SetGain(swgPinI, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);
            if (trace) std::cout << "\t  Set Digital Gain Q: " << awgWaveFormGain <<  std::endl;
            DSP.SetGain(swgPinQ, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);
         }

} //For pinIter
   
   if (trace) std::cout << "  Prepare." << std::endl;
   DSP.Prepare();
   TIME.Wait(0.001);

//if (reloadWaveForm && !quit)
{


   //if (trace) 
      //std::cout << "Adjust Offsets. IOffset: " << IBalanceOffset << "\tQOffset: " << QBalanceOffset <<    std::endl;
   FloatS1D pdaci, ndaci;
   FloatS1D pdacq, ndacq;

   if (trace) std::cout << "  Pin Loop" << std::endl;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();

      utl_IPinML internal_pin = UTL_GetInternalPinML(swgPinI[inst]);
      utl_IPinMLIter      piterInternal;
      piterInternal = internal_pin.Begin();

      int       slot = (*piterInternal).GetBoardSlot();
      int 	chan = (*piterInternal).GetBoardChannel();

      float compDacValueP,compDacValueN;
      VIPERDIAG.GetCompDacCalFactors (slot, chan, sourceSettings.AWGRange ,compDacValueP, compDacValueN);
      //std::cout<<"AwgHsb I CompDac Calfactors from AWG Driver. compDacValueP: " << compDacValueP << ".\tcompDacValueN: " << compDacValueN << std::endl;

      pdaci = compDacValueP + IBalanceOffset;
      ndaci = compDacValueN - IBalanceOffset;


FloatS limitVoltage = 1.9;

      //Protect the Transmitter
      if ( pdaci > limitVoltage)
      {
         pdaci = limitVoltage;
         std::cout<< "ERROR Comp Dac I P Overrange Setting to " << limitVoltage <<std::endl;
      }
      if ( ndaci < -limitVoltage)
      {
         ndaci = -limitVoltage;
         std::cout<< "ERROR Comp Dac I N Overrange Setting to " <<   -limitVoltage <<std::endl;
      }

      


      internal_pin = UTL_GetInternalPinML(swgPinQ[inst]);
      piterInternal = internal_pin.Begin();
      chan =(*piterInternal).GetBoardChannel();
      VIPERDIAG.GetCompDacCalFactors (slot, chan, sourceSettings.AWGRange ,compDacValueP, compDacValueN);
      //std::cout<<"AwgHsb Q CompDac Calfactors from AWG Driver. compDacValueP: " << compDacValueP << ".\tcompDacValueN: " << compDacValueN << std::endl;


      pdacq = compDacValueP + QBalanceOffset;
      ndacq = compDacValueN - QBalanceOffset;

      if ( pdacq > limitVoltage)
      {
         pdacq = limitVoltage;
         std::cout<< "ERROR Comp Dac Q P Overrange Setting to  "<< limitVoltage <<std::endl;
      }
      if ( ndacq < -limitVoltage)
      {
         ndacq = -limitVoltage;
         std::cout<< "ERROR Comp Dac Q N Overrange Setting to " << -limitVoltage <<std::endl;
      }





      //std::cout<< "pdaci Level: " << pdaci <<"\tndaci Level: "<<ndaci  << "\tpdacq Level: " << pdacq  <<"\tqdaci Level: "<<ndacq  << std::endl;

    
    VIPERDIAG.SetCompensationDacs(swgPinI, pdaci[0], ndaci[0]);
    VIPERDIAG.SetCompensationDacs(swgPinQ, pdacq[0], ndacq[0]);




 

   } //For pin iter

} //IF reloadWaveForm


} //Set Source





void Viper::SetCWSource(const PinM& 	pin, const FloatM   RF_Freq, const FloatM   Level ,const FloatM  SWG_Filter)
{

StringS waveName = "CWWaveName";

ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();

  FloatS1D  I_Array = MATH.SineFrequency(FloatS (calSettings.CalAwgSampleRate),UnsignedS (calSettings.CalAwgNumSamples), 1.0, FloatS(calSettings.CalAWGTone));
  FloatS1D  Q_Array = MATH.SineFrequency(FloatS (calSettings.CalAwgSampleRate),UnsignedS (calSettings.CalAwgNumSamples), 1.0, FloatS(calSettings.CalAWGTone), MATH.Rad(-90.0));

      SetSource(pin,
                      RF_Freq - calSettings.CalAWGTone,
                      Level,
                      I_Array,
                      Q_Array,
                      calSettings.CalAwgSampleRate,
                      SWG_Filter,
                      true,
                      waveName,
                      0);

   utl_IPinMLIter    pinIter;
   utl_IPinML 		ipins(UTL_GetInternalPinML(pin));
   utl_IRFloatMIter freqIter(RF_Freq,  		pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	slot 	= (*pinIter).GetBoardSlot();
      int 	chan 	= (*pinIter).GetBoardChannel();
	  m_SrcRfFreq[ slot ][ chan ] = *freqIter;
   }

}//SetCWSource


// set source (josh version)
//void Viper::SetSource(const PinM& 		pin,
//											const FloatM   	RF_Freq,
//											const FloatM   	Level,
//											const FloatS1D 	I_Array,
//											const FloatS1D 	Q_Array,
//											const FloatM   	sampleRate,
//											const FloatM  	SWG_Filter,
//											const BoolS    	reload,
//											const StringS  	waveName,
//											const UnsignedS loops)
//{
//	utl_IPinML ipins(UTL_GetInternalPinML(pin));
//	ipins.DisableInvalidPins();
//	if (isAnyFilteredPin(ipins))
//	{
//		FloatS awgWaveFormGain;
//		UnsignedM 	Loops(loops);
//		FloatM1D iArray(I_Array);
//		FloatM1D qArray(Q_Array);
//		StringS WaveformName  = waveName;
//		StringS WaveformNameQ   = waveName + "Q";
//		DSP.Connect(swgHsbPins,	DSP_TO_DUT, DSP_MODE_DIFF);
//		DSP.SetOffsetMode(swgHsbPins,	DSP_OFFSET_INTERNAL);
//		DSP.SetCommonModeOffset(swgHsbPins,	1.5 / 2);
//		DSP.DefineWaveform(WaveformName,	swgHsbIPins);
//		DSP.DefineWaveform(WaveformNameQ,	swgHsbQPins);
//		utl_IPinMLIter 	 pinIter;
//		utl_IRFloatMIter levelIter(Level, 		pinIter);
//		utl_IRFloatMIter freqIter(RF_Freq,  	pinIter);
//		utl_IRFloatMIter rateIter(sampleRate, pinIter);
//		utl_IRFloatMIter filterIter(SWG_Filter, pinIter);
//		for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
//		{
//			int slot = (*pinIter).GetBoardSlot();
//			int chan = (*pinIter).GetBoardChannel();
//			SITE site = (*pinIter).GetSite();
//			VIPERDIAG.SetCarrierFrequency(pin,(*freqIter));
//			int path = GetSourcePath(*freqIter, *levelIter);
//			SetSourcePath(slot, chan, path);
//			double  *OffsetCalFactors = GetCalObject()->Get(VIPER_COEFFICIENT_SRC_DC_OFFSET, chan, path, 0, 0, 0, 0, 0, 0, *freqIter);
//			FloatS	IBalanceOffset = OffsetCalFactors ? OffsetCalFactors[0] : 0.0;
//			FloatS	QBalanceOffset = OffsetCalFactors ? OffsetCalFactors[1] : 0.0;
//			double  *IQImbalance = GetCalObject()->Get(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, chan, path, 0, 0, 0, 0, 0, 0, *freqIter);
//			FloatS	IQGainImbalance = IQImbalance ? IQImbalance[0] : 0.0;
//			FloatS	IQQuadrature  	= IQImbalance ? IQImbalance[1] : 0.0;
//			FloatS	IQSkew 		= IQImbalance ? IQImbalance[2] : 0.0;
//			FloatS1D iArray2(I_Array);
//			FloatS1D qArray2(Q_Array);																																						 19
//			CalibrateWaveform(iArray2, qArray2, *rateIter, (double)IQGainImbalance, (double)IQQuadrature, (double)IQSkew, (double)IBalanceOffset, (double)QBalanceOffset);
//			iArray[site] = iArray2;
//			qArray[site] = qArray2;
//			DSP.SetSampleRate(WaveformName,	*rateIter);
//			DSP.SetFilter(WaveformName,	DSP_FILTER_LOW_PASS, awgFilterPathsArray[pathIndex]);
//			DSP.SetRange(WaveformName,	awgRangePathsArray[pathIndex]);
//			//     DSP.SetLoopCount(WaveformName,	Loops);
//			if (reload && (iArray != UTL_VOID))
//				DSP.LoadNormalizedWaveform(WaveformName,	iArray);
//			DSP.SetGain(swgHsbIPins, 	SWGAnaGain, 	DSP_ANALOG_GAIN);
//			awgWaveFormGain = awgWaveFormGainPathsArray[pathIndex];
//			double slope = 0.5;
//			double intercept = 0.0;
//			double *calFactors = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_SRC_RF, int(chan),  pathIndex + 1, 0, 0, 0, 0, 0, 0, *freqIter);
//			if (calFactors)
//			{
//				slope = calFactors[0];
//				intercept = calFactors[1];
//			}
//			FloatS dspGain = slope * MATH.Pow((FloatS)10, (FloatS)(*levelIter) / 20);  //intercept causes curve in response. Do Not use
//			awgWaveFormGain *= dspGain;
//			DSP.SetGain(swgHsbIPins, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);
//			DSP.Select(WaveformName,	swgHsbIPins);
//			DSP.SetSampleRate(WaveformNameQ,	*rateIter);
//			DSP.SetFilter(WaveformNameQ,	DSP_FILTER_LOW_PASS, awgFilterPathsArray[pathIndex]);
//			DSP.SetRange(WaveformNameQ,	awgRangePathsArray[pathIndex]);
//			if (reload && (qArray != UTL_VOID))
//				DSP.LoadNormalizedWaveform(WaveformNameQ,	qArray);
//			DSP.SetGain(swgHsbQPins, 	SWGAnaGain, 	        DSP_ANALOG_GAIN);
//			DSP.SetGain(swgHsbQPins, 	awgWaveFormGain, 	DSP_DIGITAL_GAIN);
//			DSP.Select(WaveformNameQ,	swgHsbQPins);
//			FloatS1D pdaci, ndaci;
//			FloatS1D pdacq, ndacq;
//			VIPERDIAG.GetCompensationDacs(swgHsbIPins, pdaci, ndaci);
//			VIPERDIAG.GetCompensationDacs(swgHsbQPins, pdacq, ndacq);
//			VIPERDIAG.SetCompensationDacs(swgHsbIPins, pdaci[0]+IBalanceOffset, ndaci[0]-IBalanceOffset);
//			VIPERDIAG.SetCompensationDacs(swgHsbQPins, pdacq[0]+QBalanceOffset, ndacq[0]-QBalanceOffset);
//		}
//	}
//	DSP.SetStaticDCOutputOnStop( swgHsbPins, 0.0 );
//	DSP.Prepare();
//	TIME.Wait(0.001);
//}
void Viper::StartSource(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   PinML swgPinI;
   PinML swgPinQ;
   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();
      swgPinI += swgHsbIPins[inst];
      swgPinQ += swgHsbQPins[inst];
   }
   PinML   swgPins = swgPinI + swgPinQ;

   DSP.Start(swgPins);
   //TIME.Wait(0.001);
   //TIME.Wait(0.001);
}

void Viper::StopSource(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   PinML swgPinI;
   PinML swgPinQ;
   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();
      swgPinI += swgHsbIPins[inst];
      swgPinQ += swgHsbQPins[inst];
   }
   PinML   swgPins = swgPinI + swgPinQ;

   DSP.Stop(swgPins);
  // TIME.Wait(0.001);
  // TIME.Wait(0.001);
}

FloatM Viper::GetCarrierFrequency(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	rate(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return rate;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRWFloatMIter rateIter(rate, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *rateIter = GetOutputRefFreq(slot, chan);
      *rateIter *= 224.0 * 2;
   }
   return rate;
}

FloatM Viper::GetLevel(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	level(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return level;
   }

   utl_IPinMLIter 	  pinIter;
   utl_IRWFloatMIter levelIter(level, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *levelIter = GetOutputLevel(slot, chan);
   }
   return level;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Measure
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void Viper::SetMeasure(const PinM& 		 pin,
                       const FloatM 	  	 RF_Freq,
                       const FloatM 	  	 range,
                       const FloatM 	  	 sampleRate,
                       const FloatM 	  	 loOffset,
                       const UnsignedS 	 numSamples,
                       const FloatM 	  	 dspFilter,
                       const UnsignedS		 averages,
                       const FloatM    	 ddcLoFreq,
                       const VIPER_ModModeS modMode)
{

   int pathIndex;
   bool trace = false;

   int rxIFAttenPaths[3] =       { 15, 12, 9 };
   int rxIFFilterPaths[3] =       { 0, 0, 0 };
   int rxBBLPFilterPaths[3] =    { 0, 0, 0 };
   int rxBBHPFilterPaths[3] =    { 0, 0, 0 };
   int rxBBAttenCoarsePaths1[3] = { 3, 3, 3 };
   int rxBBAttenCoarsePaths2[3] = { 3, 3, 3 };
   int rxBBAttenFinePaths[3] =   { 5, 5, 5 };

/*
//SelectPath based on range
if (range > -35) 
   pathIndex = 0;
else if (range > -60) 
   pathIndex = 1;
else
   pathIndex = 2;???
*/

   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   PinML swgPinI;
   PinML swgPinQ;
   PinML digPinI;
   PinML digPinQ;
   utl_IPinMLIter 	 pinIter;
   utl_IRFloatMIter rangeIter(range, 		pinIter);
   utl_IRFloatMIter freqIter(RF_Freq,  	pinIter);
   utl_IRFloatMIter loOffsetIter(loOffset,  	pinIter);
   utl_IRFloatMIter ddcLoFreqIter(ddcLoFreq,pinIter);
   utl_IRFloatMIter rateIter(sampleRate, pinIter);
   utl_IRFloatMIter filterIter(dspFilter, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 			slot 				= (*pinIter).GetBoardSlot();
      int 			chan 				= (*pinIter).GetBoardChannel();
      int 	inst 				= (*pinIter).GetInstance();

      double			loFrequency 		= *freqIter - *loOffsetIter;
      m_measRefClockFreq  = ((loFrequency / 7) / MeasurePllN) * 2.0;
      m_measRfFreq 		= (MeasurePllN * loFrequency * 3.0) + (MeasurePllN * loFrequency) / 2.0;
      SetMeasureFrequency(slot, chan, m_measRefClockFreq / 2);
      SetMeasureDividerVCO(slot, chan, *freqIter, MeasurePllN);

      int path =  GetMeasurePath(RF_Freq[SITE_1], range[SITE_1]);

      //returned Path  is 1 based, pathIndex is zero based. Changed to Zero based
      pathIndex = path - 1;

      //std::cout<< "PathIndex: "<<   pathIndex << std::endl;

      // TO BE ENABLED WHEN NEW MODEL TESTED
      // determine, program and cache path based on frequency and level
      //int path = GetMeasurePath(*freqIter, *rangeIter);
      //SetMeasurePath(slot, chan, path);
      measurePath[chan - 1] = path;
      measureDIGFilter[chan - 1] = (*filterIter <= 22e6 ? 1 : (*filterIter <= 28e6 ? 2 : ((*filterIter <= 40e6 ? 3 : 4))));

      if (trace) std::cout << "  rxIFAttenPaths[pathIndex]: " << rxIFAttenPaths[pathIndex]<<std::endl;
      VIPERDIAG.SetRxIfAttenIndex(pin, rxIFAttenPaths[pathIndex]);

      if (trace) std::cout << "  rxIFFilterPaths[pathIndex]: " << rxIFFilterPaths[pathIndex]<<std::endl;
      VIPERDIAG.SetRxIfFilterIndex(pin, rxIFFilterPaths[pathIndex]);

      if (trace) std::cout << "  rxBBHPFilterPaths[pathIndex]: " << rxBBHPFilterPaths[pathIndex]<<std::endl;
      VIPERDIAG.SetRxBBFilterIndex(pin, rxBBHPFilterPaths[pathIndex], rxBBLPFilterPaths[pathIndex]);

      if (trace) std::cout << "  rxBBAttenCoarsePaths1[pathIndex]: " << rxBBAttenCoarsePaths1[pathIndex]<<std::endl;
      VIPERDIAG.SetRxBBAttenCoarseIndex(pin, rxBBAttenCoarsePaths1[pathIndex], rxBBAttenCoarsePaths2[pathIndex]);

      if (trace) std::cout << "  rxBBAttenFinePaths[pathIndex]: " <<rxBBAttenFinePaths[pathIndex]<<std::endl;
      VIPERDIAG.SetRxBBAttenFineIndex(pin, rxBBAttenFinePaths[pathIndex], rxBBAttenFinePaths[pathIndex]);

#ifdef	MEASURE_DEBUG
      printf( "\t\t #### SetMeasure :: slot %3d, chan %3d, inst %4d : freq %.3g  range %.2f\n",
             slot, chan, inst, *freqIter, *rangeIter );
#endif

      swgPinI += swgHsbIPins[inst];
      swgPinQ += swgHsbQPins[inst];
      digPinI += digHsbIPins[inst];
      digPinQ += digHsbQPins[inst];

	  m_MeasRfFreq	  [ slot ][ chan ] = *freqIter;
	  m_MeasRange	  [ slot ][ chan ] = *rangeIter;
	  m_MeasSampleRate[ slot ][ chan ] = *rateIter;
	  m_MeasLoOffset  [ slot ][ chan ] = *loOffsetIter;
	  m_DspFilter	  [ slot ][ chan ] = *filterIter;
	  m_NumSamples	  [ slot ][ chan ] = numSamples;
	  m_UtpAverage	  [ slot ][ chan ] = averages;
	  m_DdcLoFreq	  [ slot ][ chan ] = *ddcLoFreqIter;
	  m_MeasModMode   [ slot ][ chan ] = modMode;

#ifdef	MEASURE_DEBUG
	  printf( "\t  ####  SetMeasure : %.3g, %.5f, %.3g, %.3g, %.3g, %3d, %3d, %.3g, %2d\n",
				m_MeasRfFreq[ slot ][ 1 ], m_MeasRange[ slot ][ 1 ], 
				m_MeasSampleRate[ slot ][ 1 ], m_MeasLoOffset[ slot ][ 1 ], 
				m_DspFilter[ slot ][ 1 ], m_NumSamples[ slot ][ 1 ], m_UtpAverage[ slot ][ 1 ], 
				m_DdcLoFreq[ slot ][ 1 ], m_MeasModMode[ slot ][ 1 ]);
	  printf( "\t        SetMeasure : %.3g, %.5f, %.3g, %.3g, %.3g, %3d, %3d, %.3g, %2d\n",
				m_MeasRfFreq[ slot ][ 2 ], m_MeasRange[ slot ][ 2 ], 
				m_MeasSampleRate[ slot ][ 2 ], m_MeasLoOffset[ slot ][ 2 ], 
				m_DspFilter[ slot ][ 2 ], m_NumSamples[ slot ][ 2 ], m_UtpAverage[ slot ][ 2 ], 
				m_DdcLoFreq[ slot ][ 2 ], m_MeasModMode[ slot ][ 2 ]);
#endif

   }
   fourierFreq 	= sampleRate / numSamples;
   numMeasSamples 	= numSamples;
   PinML   swgPins = swgPinI + swgPinQ;
   PinML   digPins = digPinI + digPinQ;
#if 0
   std::cout<<"\t\t        swgPinI" << swgPinI <<std::endl;
   std::cout<<"\t\t        swgPinQ" << swgPinQ <<std::endl;
   std::cout<<"\t\t        swgPins" << swgPins <<std::endl;
   std::cout<<"\t\t        digPinI" << digPinI <<std::endl;
   std::cout<<"\t\t        digPinQ" << digPinQ <<std::endl;
   std::cout<<"\t\t        digPins" << digPins <<std::endl;
#endif

#if 0
   DSP.Initialize(digHsbPins);
#endif

   if (ddcLoFreq != 0.0)
   {
      DSP.DefineComplexWaveform(MeasureWaveform, digHsbPins);
   } else
   {
      DSP.DefineWaveform(MeasureWaveform, digHsbPins);
   }
   DSP.SetUTPAveraging(MeasureWaveform, 	averages);
   DSP.SetPoints(MeasureWaveform, 	numSamples);
   DSP.Connect(digPins, 		DSP_TO_DUT, DSP_MODE_DIFF);
   DSP.SetOffsetMode(digPins, 		DSP_OFFSET_GROUND);

   if (trace) std::cout << "  DSP.SetRange" << DIGRange << std::endl;
   DSP.SetRange(MeasureWaveform, 	DIGRange);
   DSP.SetSampleRate(MeasureWaveform, 	sampleRate);


   if (trace) std::cout << "  DSP.SetFilter" << dspFilter << std::endl;
   DSP.SetFilter(MeasureWaveform, 	DSP_FILTER_LOW_PASS, dspFilter);
   if (ddcLoFreq != 0.0)
   {
      DSP.EnableDownconversionMode(digPins, ddcLoFreq, 0);
   } else
   {
      DSP.DisableDownconversionMode(digPins);
   }

   //	read DACS so they can be restored after Prepare()
   FloatS1D pdaci, ndaci;
   FloatS1D pdacq, ndacq;
   VIPERDIAG.GetCompensationDacs(swgPinI, pdaci, ndaci);
   VIPERDIAG.GetCompensationDacs(swgPinQ, pdacq, ndacq);

#if 0
   std::cout<<"\t  swgPinI" << swgPinI <<std::endl;
   std::cout<<"\t  swgPinQ" << swgPinQ <<std::endl;
   std::cout<< "\t pdaci Before: " << pdaci << "\t ndaci: " << ndaci << std::endl;
   std::cout<< "\t pdacq Before: " << pdacq << "\t ndacq: " << ndacq << std::endl;
#else
#endif

   DSP.Select(MeasureWaveform, digPins);
   DSP.Prepare();

   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {

	  int 	inst = (*pinIter).GetInstance();

	  VIPERDIAG.SetCompensationDacs(swgPinI[inst], pdaci[0], ndaci[0]);
      VIPERDIAG.SetCompensationDacs(swgPinQ[inst], pdacq[0], ndacq[0]);
#if 0
      std::cout<<"\t  swgPinI" << swgPinI[inst] <<std::endl;
      std::cout<<"\t  swgPinQ" << swgPinQ[inst] <<std::endl;
      std::cout<< "\t pdaci After: " << pdaci[inst] << "\t ndaci: " << ndaci[inst] << std::endl;
      std::cout<< "\t pdacq After: " << pdacq[inst] << "\t ndacq: " << ndacq[inst] << std::endl;
#else
#endif
   }

}

void Viper::SetCWMeasure(const PinM&  pin,const FloatM RF_Freq,const FloatM range, const UnsignedS numberUTP)
{
ViperDiag::Cal_SETTINGS calSettings =  VIPERDIAG.GetCalSettings();

FloatM rfFreq = RF_Freq - calSettings.CalAWGTone;

Viper::SetMeasure(pin,
                       rfFreq,
                       range,
                       calSettings.CalDigSampleRate,
                       0,/*LoOffset*/
                       calSettings.CalDigNumSamples,
                       40e6,
                       numberUTP,
                       0);

   utl_IPinMLIter    pinIter;
   utl_IPinML 		ipins(UTL_GetInternalPinML(pin));
   utl_IRFloatMIter freqIter(RF_Freq,  		pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	slot 	= (*pinIter).GetBoardSlot();
      int 	chan 	= (*pinIter).GetBoardChannel();
	  m_MeasRfFreq[ slot ][ chan ] = *freqIter;
   }

}//SetMeasureCW


void Viper::StartMeasure(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   PinML digPinI;
   PinML digPinQ;
   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();
      digPinI += digHsbIPins[inst];
      digPinQ += digHsbQPins[inst];
   }
   PinML   digPins = digPinI + digPinQ;

   DSP.Start(digPins);

   TIME.Wait(0.001);
}

BoolM Viper::Wait(const PinM& pin)
{
   TIME.Wait((FloatS)(((1 / fourierFreq) * averages * 1.5)[SITE_1]));

   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return false;
   }

   PinML digPinI;
   PinML digPinQ;
   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();
      digPinI += digHsbIPins[inst];
      digPinQ += digHsbQPins[inst];
   }
   PinML   digPins = digPinI + digPinQ;
#if 0
   std::cout<<"\t\t        digPinI" << digPinI <<std::endl;
   std::cout<<"\t\t        digPinQ" << digPinQ <<std::endl;
   std::cout<<"\t\t        digPins" << digPins <<std::endl;
#else
#endif

   return DSP.Wait(digPins)[0];
}

void Viper::SetTimeout(const FloatS timeout)
{
   DSP.SetTimeout(timeout);
}

void Viper::ReadTimeDomain(const PinM& pin, FloatM1D& data, const FloatM1D& simData)
{
   //FloatM1D locData(numMeasSamples);

   FloatM1D locData;

   locData  = data;

   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      //data = locData;
      return;
   }

   utl_IPinMLIter 	 pinIter;
   Sites	SaveSites = ActiveSites;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	inst = (*pinIter).GetInstance();
      SITE 	site = (*pinIter).GetSite();
      RunTime.SetActiveSites(site);
      //std::cout<<"\t\t        digHsbIPins    " << digHsbIPins[inst] <<std::endl;
      DSP.ReadWaveform(MeasureWaveform, digHsbIPins[inst], locData, simData * (int)site);     //	we read I only, not Q
                                                                                              //std::cout << "\t  ########## locData = " << locData << std::endl;
      RunTime.SetActiveSites(SaveSites);
   }
   //std::cout << "\t             numMeasSamples = " << numMeasSamples << std::endl;
   data = locData;
}

FloatM Viper::GetLoFrequency(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	rate(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return rate;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRWFloatMIter rateIter(rate, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *rateIter = GetLOFrequency(slot, chan);
      *rateIter *= 196.0 * 2;
   }
   return rate;
}

FloatM Viper::GetRange(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	range(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return range;
   }

   utl_IPinMLIter 	  pinIter;
   utl_IRWFloatMIter rangeIter(range, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *rangeIter = GetInputRange(slot, chan);
   }
   return range;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Connect
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void Viper::Connect(const PinM& pin,  const VIPER_ConnectModeM& mode, const VIPER_ModModeM& modMode)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IREnumMIter  modModeIter(modMode,	pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int		slot = (*pinIter).GetBoardSlot();
      int		chan = (*pinIter).GetBoardChannel();
      SITE	site = (*pinIter).GetSite();
      SetWaveGuideConnection(slot, chan, mode[site], (VIPER_ModModeS)(*modModeIter));
#ifdef	WAVEGUIDE_DEBUG
      int	txConn = 0;
      int	rxConn = 0;
      GetWaveGuideConnection(slot, chan, txConn, rxConn);
#endif
   }
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Disconnect
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void Viper::Disconnect(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int		slot = (*pinIter).GetBoardSlot();
      int		chan = (*pinIter).GetBoardChannel();
      SetWaveGuideConnection(slot, chan, VIPER_AWG_TO_DUT, VIPER_I_Q);      //	TX (dis)connection
      SetWaveGuideConnection(slot, chan, VIPER_DIG_TO_DUT, VIPER_I_Q);      //	RX (dis)connection
#ifdef	WAVEGUIDE_DEBUG
      int	txConn = 0;
      int	rxConn = 0;
      GetWaveGuideConnection(slot, chan, txConn, rxConn);
#endif
   }
}

void Viper::GetConnectMode(const PinM& pin, VIPER_ConnectModeM1D& txConnect, VIPER_ConnectModeM1D& rxConnect)
{
   VIPER_ConnectModeM1D TXConn(2, VIPER_AWG_TO_DUT);     //	same as disconnected
   VIPER_ConnectModeM1D RXConn(2, VIPER_DIG_TO_DUT);     //	same as disconnected

   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int		slot 	= (*pinIter).GetBoardSlot();
      int		chan 	= (*pinIter).GetBoardChannel();
      SITE	site 	= (*pinIter).GetSite();
      int		txConn 	= 0;
      int		rxConn 	= 0;
      GetWaveGuideConnection(slot, chan, txConn, rxConn);
      TXConn[site][0] = (VIPER_ConnectMode_ENUM)((txConn >> 4) & 0x0F);               //	TX I side
	  if ( TXConn[site][0] == 0x0C )
	  {
		  TXConn[site][0] = VIPER_AWG_TO_TX;
	  }
	  else if ( TXConn[site][0] == 0x03 )
	  {
		  TXConn[site][0] = VIPER_EXT_TO_TX;
	  }
      TXConn[site][1] = (VIPER_ConnectMode_ENUM)((txConn) & 0x0F);               //	TX Q side
	  if ( TXConn[site][1] == 0x0C )
	  {
		  TXConn[site][1] = VIPER_AWG_TO_TX;
	  }
	  else if ( TXConn[site][1] == 0x03 )
	  {
		  TXConn[site][1] = VIPER_EXT_TO_TX;
	  }
      RXConn[site][0] = (VIPER_ConnectMode_ENUM)((rxConn >> 4) & 0x0F);               //	RX I side
	  if ( RXConn[site][0] == 0x0C )
	  {
		  RXConn[site][0] = VIPER_DIG_TO_RX;
	  }
	  else if ( RXConn[site][0] == 0x03 )
	  {
		  RXConn[site][0] = VIPER_EXT_TO_RX;
	  }
      RXConn[site][1] = (VIPER_ConnectMode_ENUM)((rxConn) & 0x0F);               //	RX Q side
	  if ( RXConn[site][1] == 0x0C )
	  {
		  RXConn[site][1] = VIPER_DIG_TO_RX;
	  }
	  else if ( RXConn[site][1] == 0x03 )
	  {
		  RXConn[site][1] = VIPER_EXT_TO_RX;
	  }
   }
   txConnect = TXConn;
   rxConnect = RXConn;
}

FloatM Viper::ReadRFCalFactor(const PinM& pin, const FloatM& frequency)
{
   FloatM factor(1.0);
   utl_IPinML ipin(UTL_GetInternalPinML(pin));
   ipin.DisableInvalidPins();
   if (isAnyFilteredPin(ipin))
   {
      utl_IPinMLIter i_ipin;
      utl_IRFloatMIter i_frequency(frequency, i_ipin);
      utl_IRWFloatMIter i_factor(factor, i_ipin);
      for (i_ipin = ipin.Begin(); !i_ipin.End(); ++i_ipin)
      {
         int chan = (*i_ipin).GetBoardChannel();
         double *p_factor = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_MSR_RF, chan, measurePath[chan - 1], 0, 0, 0, 0, 0, 0, *i_frequency);
		   //std::cout<<"  Measure Path: "  << measurePath[chan - 1]  <<std::endl;
         if (p_factor) 
			 *i_factor = p_factor[0];
      }
   }
   return factor;
}

FloatM Viper::ReadIFCalFactor(const PinM& pin, const FloatM& frequency)
{
   FloatM factor(1.0);
   utl_IPinML ipin(UTL_GetInternalPinML(pin));
   ipin.DisableInvalidPins();
   if (isAnyFilteredPin(ipin))
   {
      utl_IPinMLIter i_ipin;
      utl_IRFloatMIter i_frequency(frequency, i_ipin);
      utl_IRWFloatMIter i_factor(factor, i_ipin);
      for (i_ipin = ipin.Begin(); !i_ipin.End(); ++i_ipin)
      {
         int chan = (*i_ipin).GetBoardChannel();
         //std::cout<<"  in ipin loop. Measure Path: "<< measurePath[chan-1] << "\tDig Filter Index: "  <<  measureDIGFilter[chan-1] <<"\tFreq: "<< *i_frequency<<std::endl;
         double *p_factor = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_MSR_IF, chan, measurePath[chan - 1], measureDIGFilter[chan - 1], 0, 0, 0, 0, 0, *i_frequency);
         if (p_factor) 
			 *i_factor = p_factor[0];
      }
   }
   return factor;
}

/*
FloatM1D Viper::ReadRFModCalFactor(const PinM& pin, const FloatM& frequency)
{
   FloatM factor(1.0);
   utl_IPinML ipin(UTL_GetInternalPinML(pin));
   ipin.DisableInvalidPins();
   if (isAnyFilteredPin(ipin))
   {
      utl_IPinMLIter i_ipin;
      utl_IRFloatMIter i_frequency(frequency, i_ipin);
      utl_IRWFloatM1DIter i_factor(factor, i_ipin);
      for (i_ipin = ipin.Begin(); !i_ipin.End(); ++i_ipin)
      {
         int chan = (*i_ipin).GetBoardChannel();
         double *p_factor = ViperDiag::GetCalFactor(VIPER_COEFFICIENT_SRC_IQ_IMBALANCE, chan, measurePath[chan - 1], 0, 0, 0, 0, 0, 0, *i_frequency);
   //std::cout<<"Measure Path: "  << measurePath[chan - 1]  <<std::endl;
         if (p_factor) 

            for (int n = 0; n < calSettings.MaxTones)
            {
               if (IQImbalance[index] == -1)
               {                  
                  n = calSettings.MaxTones; //Kill the Loop
                  continue;
               }
               i_factor[n] = p_factor[n];
            }
      }
   }
   return factor;
}
*/

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////		Viper Diag Driver
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////

void ViperDiag::ShowWaveguideConnections(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int		slot 	= (*pinIter).GetBoardSlot();
      int		chan 	= (*pinIter).GetBoardChannel();
      int		txConn 	= 0;
      int		rxConn 	= 0;
      GetWaveGuideConnection(slot, chan, txConn, rxConn);
#if 0
      printf( "\t #### ShowWaveguideConnections : slot %d ::  TX%d %04X   RX%d %04X\n",
             slot, chan, txConn, chan, rxConn );
#endif
   }
}


PinML	ViperDiag::GetSrcDspPinI(void)
{
   return	swgHsbIPins;
}

PinML	ViperDiag::GetSrcDspPinQ(void)
{
   return	swgHsbQPins;
}

PinML	ViperDiag::GetMsrDspPinI(void)
{
   return	digHsbIPins;
}

PinML	ViperDiag::GetMsrDspPinQ(void)
{
   return	digHsbQPins;
}

////////////////////////////////////////////////////////////////////////////
/////		DDS Post Write Delay
////////////////////////////////////////////////////////////////////////////
/////
void ViperDiag::SetDDSDelay(const PinM& pin, FloatM delay)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRFloatMIter delayIter(delay, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      SetDDSPostDelay(slot, *delayIter);
   }
}

FloatM ViperDiag::GetDDSDelay(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   FloatM	delay(-1.0);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return delay;
   }

   utl_IPinMLIter 	  pinIter;
   utl_IRWFloatMIter delayIter(delay, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      *delayIter = GetDDSPostDelay(slot);
   }
   return delay;
}

void ViperDiag::SetSource(const PinM& pin, const FloatM RF_Freq, const FloatM Level)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRFloatMIter freqIter(RF_Freq,  	pinIter);
   utl_IRFloatMIter levelIter(Level, 		pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 			slot = (*pinIter).GetBoardSlot();
      int 			chan = (*pinIter).GetBoardChannel();
      m_sourceRefClockFreq = (((*freqIter) / 7) / m_sourcePllN) * 2.0;
      m_sourceRfFreq 		 = (m_sourcePllN * (*freqIter) * 3.0) + (m_sourcePllN * (*freqIter)) / 2.0;
      SetSourceFrequency(slot, chan, m_sourceRefClockFreq / 2);
      SetSourceDividerVCO(slot, chan, *freqIter, SourcePllN);
      SetOutputLevel(slot, chan, *levelIter);
   }
}

void ViperDiag::SetMeasure(const PinM& pin, const FloatM RF_Freq, const FloatM loOffset, const FloatM level)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRFloatMIter freqIter(RF_Freq,  	pinIter);
   utl_IRFloatMIter loOffsetIter(loOffset,  	pinIter);
   utl_IRFloatMIter levelIter(level, 		pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 			slot = (*pinIter).GetBoardSlot();
      int 			chan = (*pinIter).GetBoardChannel();
      double			loFrequency = *freqIter - *loOffsetIter;
      m_measRefClockFreq  = ((loFrequency / 7) / MeasurePllN) * 2.0;
      m_measRfFreq 		= (MeasurePllN * loFrequency * 3.0) + (MeasurePllN * loFrequency) / 2.0;
      SetMeasureFrequency(slot, chan, m_measRefClockFreq / 2);
      SetMeasureDividerVCO(slot, chan, *freqIter, MeasurePllN);

      // TO BE REMOVED WHEN NEW MODEL TESTED
      SetInputRange(slot, chan, *levelIter);

      // TO BE ENABLED WHEN NEW MODEL TESTED
      // determine, program and cache path based on frequency and level
      //int path = GetMeasurePath(*freqIter, *levelIter);
      //SetMeasurePath(slot, chan, GetMeasurePath(*freqIter, *levelIter));
      //measurePath[chan-1] = path;
   }
}

void ViperDiag::SetCarrierFrequency(const PinM& pin, const double RfFreq)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   double rfFreq = (((RfFreq) / 7) / SourcePllN) * 2.0;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 			slot = (*pinIter).GetBoardSlot();
      int 			chan = (*pinIter).GetBoardChannel();
      SetSourceFrequency(slot, chan, rfFreq / 2);
      SetSourceDividerVCO(slot, chan, RfFreq, SourcePllN);
   }
}

void ViperDiag::SetTxRefFrequency(const PinM& pin, const double refFreq)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      SetSourceFrequency(slot, chan, refFreq);
   }
}

BoolM ViperDiag::IsSourceLocked(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   BoolM	locked(false);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return locked;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRWBoolMIter lockIter(locked, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *lockIter = IsXmitLocked(slot, chan);
   }
   return locked;
}

void ViperDiag::SetLOFrequency(const PinM& pin, const double LOFreq)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   const double loFreq = (((LOFreq) / 7) / MeasurePllN) * 2.0;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 			slot = (*pinIter).GetBoardSlot();
      int 			chan = (*pinIter).GetBoardChannel();
      SetMeasureFrequency(slot, chan, loFreq / 2);
      SetMeasureDividerVCO(slot, chan, LOFreq, MeasurePllN);
      //printf("SetLOFreq: %f\n",loFreq);
   }
}

void ViperDiag::SetRxRefFrequency(const PinM& pin, const double refFreq)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      SetMeasureFrequency(slot, chan, refFreq);

      // printf("SetrxRefFreq: %f\n",refFreq);
   }
}

BoolM ViperDiag::IsMeasureLocked(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   BoolM	locked(false);
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return locked;
   }

   utl_IPinMLIter 	 pinIter;
   utl_IRWBoolMIter lockIter(locked, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      *lockIter = IsRcvrLocked(slot, chan);
   }
   return locked;
}

void ViperDiag::SetTxIfAttenIndex(const PinM& pin, const int index)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      double totalTime = 0.0;
      totalTime = ::SetTxIfAttenIndex(slot, chan, index);
// TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//		unsigned short	regData  = (index & 0x000F) << 4;	//	bits 7:4
//						regData |= 0X000F;					//	IF filter alignment RF mixer (normal operation)
//#ifdef	SHOW_DCV
//		printf( "\t #### SetTxIfAttenIndex       : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, regData );
//#endif
//		double 	totalTime = 0.0;
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, TX1_WAVEG,  TX1_WAVEG_RW | WAVEG_REG_07 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER );
//				totalTime = WaitForWaveGuide( slot, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER, 1.0e-3 );
//				break;
//			case 2:
//				WriteVTHATReg( slot, TX2_WAVEG,  TX2_WAVEG_RW | WAVEG_REG_07 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER );
//				totalTime = WaitForWaveGuide( slot, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER, 1.0e-3 );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetTxIfFilterIndex(const PinM& pin, const int index)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   switch (index)
   {
   case BB_HP_800MHz :         //	  800 MHz
   case BB_HP_900MHz :         //	  900 MHz
   case BB_HP_1p0GHZ :         //	1.000 GHz
   case BB_HP_1p1GHZ :         //	1.100 GHz
   case BB_HP_1p2GHZ :         //	1.200 GHz
      break;
   default :           // invalid so out of here
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetTxIfFilterIndex(slot, chan, index);
// TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//		unsigned short	regData  = (index & 0x0007) << 3;	//	bits 5:3
//						regData &= 0X003F;					//	do not allow bits 6 and 7 to be high : power downs
//#ifdef	SHOW_DCV
//		printf( "\t #### SetTxIfFilterIndex      : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, TX1_WAVEG,  TX1_WAVEG_RW | WAVEG_REG_01 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_TX1_XFER );
//				break;
//			case 2:
//				WriteVTHATReg( slot, TX2_WAVEG,  TX2_WAVEG_RW | WAVEG_REG_01 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_TX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetRxIfAttenIndex(const PinM& pin, const int index)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetRxIfAttenIndex(slot, chan, index);
// TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//		unsigned short	regData  = (index & 0x000F) << 4;	//	bits 7:4
//						regData |= 0X000F;					//	IF filter alignment RF mixer (normal operation)
//#ifdef	SHOW_DCV
//		printf( "\t #### SetRxIfAttenIndex       : slot %d chan %d  index %04X ) : regData %04X\n", slot, chan, index, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, RX1_WAVEG,  RX1_WAVEG_RW | WAVEG_REG_05 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER );
//				break;
//			case 2:
//				WriteVTHATReg( slot, RX2_WAVEG,  RX2_WAVEG_RW | WAVEG_REG_05 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetRxIfFilterIndex(const PinM& pin, const int index)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   switch (index)
   {
   case BB_HP_800MHz :         //	  800 MHz
   case BB_HP_900MHz :         //	  900 MHz
   case BB_HP_1p0GHZ :         //	1.000 GHz
   case BB_HP_1p1GHZ :         //	1.100 GHz
   case BB_HP_1p2GHZ :         //	1.200 GHz
      break;
   default :           // invalid so out of here
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetRxIfFilterIndex(slot, chan, index);
// TO BE REMOVED WHEN TESTED
//		//	VGA and Q IF Filter are in the same register so may need to resort to read-modify-write
//		//
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//		unsigned short	regData( 0 );
//		regData |= index & 0X0007;			//	bits 2:0
//#ifdef	SHOW_DCV
//		printf( "\t #### SetRxIfFilterIndex      : slot %d chan %d  index %04X ) ) : regData %04X\n", slot, chan, index, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, RX1_WAVEG,  RX1_WAVEG_RW | WAVEG_REG_08 | regData );		//	then update
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER );
//				break;
//
//			case 2:
//				WriteVTHATReg( slot, RX2_WAVEG,  RX2_WAVEG_RW | WAVEG_REG_08 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetRxBBFilterIndex(const PinM& pin, const int HPindex, const int LPindex)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   switch (HPindex)
   {
   case BB_HP_30KHZ  :         //	   30 kHz
   case BB_HP_300KHZ :         //	  300 kHz
   case BB_HP_1p5MHZ :         //	1.500 MHz
      break;
   default :           // invalid so out of here
      return;
   }

   switch (LPindex)
   {
   case BB_LP_1p4GHZ :         //	1.400 GHz
   case BB_LP_500MHZ :         //	  500 MHz
   case BB_LP_300MHZ :         //	  300 MHz
   case BB_LP_200MHZ :         //	  200 MHz
      break;
   default :           // invalid so out of here
      return;
   }

// TO BE REMOVED WHEN TESTED
//	int orderLookup[4] = { 0,2,1,3};

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetRxBBFilterIndex(slot, chan, HPindex, LPindex);
// TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//		unsigned short	regData  = (orderLookup[HPindex] & 0x0003) << 6;	//	bits 6:7			//	High Pass value
//						regData |= (orderLookup[LPindex] & 0x0003) << 4;	//	bits 4:5			//	Low  Pass value
//						regData |= 0x0003;											//	normal operation
//#ifdef	SHOW_DCV
//		printf( "\t #### SetRxBBFilterIndex      : slot %d chan %d  HPindex %04X  LPindex %04X ) : regData %04X\n", slot, chan, HPindex, LPindex, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, RX1_WAVEG,  RX1_WAVEG_RW | WAVEG_REG_03 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER );
//				break;
//			case 2:
//				WriteVTHATReg( slot, RX2_WAVEG,  RX2_WAVEG_RW | WAVEG_REG_03 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetRxBBAttenCoarseIndex(const PinM& pin, const int coarseAtten1, const int coarseAtten2)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   // TO BE REMOVED WHEN TESTED
   //unsigned short	regData( 0 );
   switch (coarseAtten2)
   {
   case BB_COARSE_0DB  : // bits in reverse order
                         // TO BE REMOVED WHEN TESTED
                         //regData = 0x0000;
                         //break;
   case BB_COARSE_6DB  :
      // TO BE REMOVED WHEN TESTED
      //regData = 0x0002;
      //break;
   case BB_COARSE_12DB :
      // TO BE REMOVED WHEN TESTED
      //regData = 0x0001;
      //break;
   case BB_COARSE_18DB :
      // TO BE REMOVED WHEN TESTED
      //regData = 0x0003;
      break;
   default :           // invalid so out of here
      return;
   }
   switch (coarseAtten1) // bits in reverse order shifted left 2 bits
   {
   case BB_COARSE_0DB  :
      // TO BE REMOVED WHEN TESTED
      //regData |= 0x0000;
      //break;
   case BB_COARSE_6DB  :
      // TO BE REMOVED WHEN TESTED
      //regData |= 0x0008;
      //break;
   case BB_COARSE_12DB :
      // TO BE REMOVED WHEN TESTED
      //regData |= 0x0004;
      //break;
   case BB_COARSE_18DB :
      // TO BE REMOVED WHEN TESTED
      //regData |= 0x000C;
      break;
   default :           // invalid so out of here
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetRxBBAttenCoarseIndex(slot, chan, coarseAtten1, coarseAtten2);
// TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//#ifdef	SHOW_DCV
//		printf( "\t #### SetRxBBAttenCoarseIndex : slot %d chan %d  coarseAtten1 %04X  coarseAtten2 %04X ) : regData %04X\n", slot, chan, coarseAtten1, coarseAtten2, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, RX1_WAVEG,  RX1_WAVEG_RW | WAVEG_REG_01 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER );
//				break;
//			case 2:
//				WriteVTHATReg( slot, RX2_WAVEG,  RX2_WAVEG_RW | WAVEG_REG_01 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetRxBBAttenFineIndex(const PinM& pin, const int fineAttenI, const int fineAttenQ)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   //unsigned short	regData( 0 );
   if ((fineAttenI < 0) || (fineAttenI > 5))
   {
      return;         //	not valid so leave
   }
   if ((fineAttenQ < 0) || (fineAttenQ > 5))
   {
      return;         //	not valid so leave
   }
// TO BE REMOVED WHEN TESTED
//    int orderLookup[6] = {0,4,2,6,1,5};
//	regData = (orderLookup[fineAttenI] << 5) + (orderLookup[fineAttenQ] << 2);			//	I channel bits 5:7 / Q channel bits 2:4

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int slot = (*pinIter).GetBoardSlot();
      int chan = (*pinIter).GetBoardChannel();
      ::SetRxBBAttenFineIndex(slot, chan, fineAttenI, fineAttenQ);
      // TO BE REMOVED WHEN TESTED
//		using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
//#ifdef	SHOW_DCV
//		printf( "\t #### SetRxBBAttenFineIndex   : slot %d chan %d  fineAttenI %04X  fineAttenQ %04X ) : regData %04X\n", slot, chan, fineAttenI, fineAttenQ, regData );
//#endif
//		switch( chan )
//		{
//			case 1 :
//				WriteVTHATReg( slot, RX1_WAVEG,  RX1_WAVEG_RW | WAVEG_REG_02 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX1_XFER );
//				break;
//			case 2:
//				WriteVTHATReg( slot, RX2_WAVEG,  RX2_WAVEG_RW | WAVEG_REG_02 | regData );
//				WriteVTHATReg( slot, WAVEG_CTRL, WAVEG_CTRL_RX2_XFER );
//				break;
//			default :
//				break;
//		}
   }
}

void ViperDiag::SetCompensationDacs(const PinML& pin, const double pDacValue, const double nDacValue)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   if (SwgHsbLegDriver != NULL)
   {
      utl_IPinMLIter 	 pinIter;
      for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
      {
         int 			slot = (*pinIter).GetBoardSlot();
         int 			chan = (*pinIter).GetBoardChannel();
#ifdef	SHOW_DCV
         printf("\t  #### SetCompensationDacs : slot %d  chan %d  : pDac %6.4f  nDac %6.4f\n",
                slot, chan, pDacValue, nDacValue);
#endif
         SwgHsbLegDriver->SetCompensationDAC(slot, chan, AWGHSB_COMPDAC_P, pDacValue);
         SwgHsbLegDriver->SetCompensationDAC(slot, chan, AWGHSB_COMPDAC_N, nDacValue);
      }
   } else
   {
      printf("\t ####  SwgHSB legacy driver was not found\n");
   }
}

void ViperDiag::GetCompensationDacs(const PinML& pin, FloatS1D& pDacValue, FloatS1D& nDacValue)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   pDacValue.Resize(pin.GetNumPins());
   nDacValue.Resize(pin.GetNumPins());
   if (SwgHsbLegDriver != NULL)
   {
      utl_IPinMLIter 	 pinIter;
      utl_IRWFloatS1DIter pDacIter(pDacValue, 	pinIter);
      utl_IRWFloatS1DIter nDacIter(nDacValue, 	pinIter);
      for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
      {
         int 	slot = (*pinIter).GetBoardSlot();
         int 	chan = (*pinIter).GetBoardChannel();
         float	dacValue = 0.0;
         SwgHsbLegDriver->GetCompensationDAC(slot, chan, AWGHSB_COMPDAC_P, dacValue);
         *pDacIter = dacValue;
         SwgHsbLegDriver->GetCompensationDAC(slot, chan, AWGHSB_COMPDAC_N, dacValue);
         *nDacIter = dacValue;
#ifdef	SHOW_DCV
         printf("\t  #### GetCompensationDacs : slot %d  chan %d  : pDac %6.4f  nDac %6.4f\n",
                slot, chan, *pDacIter, *nDacIter);
#endif
      }
   } else
   {
      printf("\t ####  SwgHSB legacy driver was not found\n");
   }
}




void ViperDiag::GetCompDacCalFactors (const int slot,const int chan, const double range, float &compDacValueP, float &compDacValueN)
{
   SwgHsbLegDriver->GetCompDacCalFactors (slot, chan, range,  compDacValueP,  compDacValueN);
}








void ViperDiag::SetSWGRange(const PinM& pin, const FloatM swgRange)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   SWGRange = swgRange;
}

FloatM ViperDiag::GetSWGRange(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return (FloatM)0.0;
   }
   return SWGRange;
}

void ViperDiag::SetSWGAnalogGain(const PinM& pin, const FloatM swgAnalogGain)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   SWGAnaGain = swgAnalogGain;
}

FloatM ViperDiag::GetSWGAnalogGain(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return (FloatM)0.0;
   }
   return SWGAnaGain;
}

void ViperDiag::SetSWGDigitalGain(const PinM& pin, const FloatM swgDigitalGain)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   SWGDigGain = swgDigitalGain;
}

FloatM ViperDiag::GetSWGDigitalGain(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return (FloatM)0.0;
   }
   return SWGDigGain;
}

void ViperDiag::SetDIGRange(const PinM& pin, const FloatM digRange)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }
   DIGRange = digRange;
}

FloatM ViperDiag::GetDIGRange(const PinM& pin)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return (FloatM)0.0;
   }
   return DIGRange;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////	Register access
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
void	ViperDiag::WriteRegVDDS(PinM pin, VIPER_DDS_ENUM regAddr, unsigned short regData)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      WriteVDDSReg((*pinIter).GetBoardSlot(), regAddr, regData);
   }
}

UnsignedM	ViperDiag::ReadRegVDDS(PinM pin, VIPER_DDS_ENUM regAddr)
{
   UnsignedM		myData;
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return myData;
   }

   utl_IPinMLIter 	pinIter;
   utl_IRWUnsignedMIter dataIter(myData, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      (*dataIter) = ReadVDDSReg((*pinIter).GetBoardSlot(), regAddr);
   }
   return	myData;
}

void	ViperDiag::WriteRegVTHAT(PinM pin, VIPER_WAVEG_ENUM regAddr, unsigned short regData)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   utl_IPinMLIter 	 pinIter;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      WriteVTHATReg((*pinIter).GetBoardSlot(), regAddr, regData);
   }
}

UnsignedM	ViperDiag::ReadRegVTHAT(PinM pin, VIPER_WAVEG_ENUM regAddr)
{
   UnsignedM		myData;
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return myData;
   }

   utl_IPinMLIter 	pinIter;
   utl_IRWUnsignedMIter dataIter(myData, pinIter);
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      (*dataIter) = ReadVTHATReg((*pinIter).GetBoardSlot(), regAddr);
   }
   return	myData;
}

void	ViperDiag::DumpVDDSRegisters(PinM pin, bool txRegs)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   using namespace PHX_RF32_ADAPTER::SPIBUS::VDDS;
   utl_IPinMLIter 	pinIter;
   unsigned short 	regData[4] = { 0, 0, 0, 0 };;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	slot = (*pinIter).GetBoardSlot();
      int 	chan = (*pinIter).GetBoardChannel();
      int		instrReg 	= 0;
      int		csrReg 		= 0;
      int		readReg0 	= 0;
      int		readReg1 	= 0;
      int		readReg2 	= 0;
      int		readReg3 	= 0;

      if (txRegs)
      {
         if (chan != 1)
         {
            instrReg = TX2_DDSINST;
            csrReg	 = TX2_DDSCSR;
            readReg0 = TX2_DDSDAT0;
            readReg1 = TX2_DDSDAT1;
            readReg2 = TX2_DDSDAT2;
            readReg3 = TX2_DDSDAT3;
         } else
         {
            instrReg = TX1_DDSINST;
            csrReg	 = TX1_DDSCSR;
            readReg0 = TX1_DDSDAT0;
            readReg1 = TX1_DDSDAT1;
            readReg2 = TX1_DDSDAT2;
            readReg3 = TX1_DDSDAT3;
         }
      } else
      {
         if (chan != 1)
         {
            instrReg = RX2_DDSINST;
            csrReg	 = RX2_DDSCSR;
            readReg0 = RX2_DDSDAT0;
            readReg1 = RX2_DDSDAT1;
            readReg2 = RX2_DDSDAT2;
            readReg3 = RX2_DDSDAT3;
         } else
         {
            instrReg = RX1_DDSINST;
            csrReg	 = RX1_DDSCSR;
            readReg0 = RX1_DDSDAT0;
            readReg1 = RX1_DDSDAT1;
            readReg2 = RX1_DDSDAT2;
            readReg3 = RX1_DDSDAT3;
         }
      }
      double	totalTime = 0.0;

      for (int  instr = 0x010; instr < 0x019; ++instr)
      {
         printf("\t  VDDS  %-20s%d : ", txRegs ? "TX" : "RX", chan);
         WriteVDDSReg((*pinIter).GetBoardSlot(), instrReg, instr | RX1_DDSINST_INST_WE | RX1_DDSINST_RW);
         TIME.Wait(10e-6);
         totalTime = WaitForDDS(slot, csrReg, RX1_DDSCSR_BSYM, 1.0e-3);
         regData[0] = ReadVDDSReg((*pinIter).GetBoardSlot(), readReg0);
         regData[1] = ReadVDDSReg((*pinIter).GetBoardSlot(), readReg1);
         regData[2] = ReadVDDSReg((*pinIter).GetBoardSlot(), readReg2);
         regData[3] = ReadVDDSReg((*pinIter).GetBoardSlot(), readReg3);
         TIME.Wait(10e-6);
         printf("  : instr %03X  : %04X  %04X  %04X  %04X\n", instr, regData[3], regData[2], regData[1], regData[0]);
      }
      printf("\n");
   }
}

void	ViperDiag::DumpVTHATRegisters(PinM pin, bool txRegs)
{
   utl_IPinML ipins(UTL_GetInternalPinML(pin));
   ipins.DisableInvalidPins();
   if (!isAnyFilteredPin(ipins)) // no valid pins
   {
      return;
   }

   using namespace PHX_VIPER_TOPHAT::SPIBUS::VTHAT;
   utl_IPinMLIter 	pinIter;
   unsigned short 	regData;
   for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
   {
      int 	slot = (*pinIter).GetBoardSlot();
      int 	chan = (*pinIter).GetBoardChannel();
      int		writeReg 	= 0;
      int		readReg 	= 0;
      int		ctrlBit 	= 0;

      if (txRegs)
      {
         if (chan != 1)
         {
            writeReg = TX2_WAVEG;
            readReg	 = TX2_WAVEG_RD;
            ctrlBit	 = WAVEG_CTRL_TX2_XFER;
         } else
         {
            writeReg = TX1_WAVEG;
            readReg	 = TX1_WAVEG_RD;
            ctrlBit	 = WAVEG_CTRL_TX1_XFER;
         }
      } else
      {
         if (chan != 1)
         {
            writeReg = RX2_WAVEG;
            readReg	 = RX2_WAVEG_RD;
            ctrlBit	 = WAVEG_CTRL_RX2_XFER;
         } else
         {
            writeReg = RX1_WAVEG;
            readReg	 = RX1_WAVEG_RD;
            ctrlBit	 = WAVEG_CTRL_RX1_XFER;
         }
      }
      double	totalTime = 0.0;

      for (int  byte = 0; byte < 16; ++byte)
      {
         if ((byte % 4) == 0)
         {
            printf("\t  VTHAT  %-20s%d ", txRegs ? "TX" : "RX", chan);
         }
         WriteVTHATReg((*pinIter).GetBoardSlot(), writeReg,	byte << 8);
         TIME.Wait(10e-6);
         WriteVTHATReg((*pinIter).GetBoardSlot(), WAVEG_CTRL, ctrlBit);
         totalTime = WaitForWaveGuide(slot, WAVEG_CTRL, ctrlBit, 1.0e-3);
         regData = ReadVTHATReg((*pinIter).GetBoardSlot(), readReg);
         TIME.Wait(10e-6);
         printf("  :: Byte%02d : %04X", byte, regData);
         if ((byte % 4) == 3)
         {
            printf("\n");
         }
      }
      printf("\n");
   }
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
/////	Calibration support
/////
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////
VIPER_CAL_OBJECT* ViperDiag::GetCalObject()
{
   VIPER_CAL_OBJECT *ViperCalObj = (VIPER_CAL_OBJECT *)UTL_CAL_OBJECTS_LIST::GetCalObject("VIPER");
   if (!ViperCalObj)
   {
      ViperCalObj = new VIPER_CAL_OBJECT();
      UTL_CAL_OBJECTS_LIST::RegisterCalObject("VIPER", ViperCalObj);
   }
   return ViperCalObj;
}

double* ViperDiag::GetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency)
{
   VIPER_CAL_OBJECT *obj = GetCalObject();
   if (obj) return obj->Get((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)mode, k1, k2, k3, k4, k5, k6, k7, k8, frequency);
   return NULL;
}



// returns the source path settings
ViperDiag::SOURCE_SETTINGS ViperDiag::GetSourceSettings(int path)
{

//std::cout <<"Get Source Settings. Path: "<< path <<std::endl;
   // measure settings
   SOURCE_SETTINGS settings[] =
   {  // IFA   IFF   AWGR   AWGF  AWGWG
      {   8,   0, 0.6250, 100e6,   0.1}, // path 1
      {   12,  0, 1.250, 100e6,   0.2},  // path 2
      {   8,   0, 0.6250, 50e6,    0.1}, // path 3
      {   12,  0, 1.250, 50e6,    0.2}  // path 4

   };
   // return seetings for path
   return settings[path - 1];
}


ViperDiag::Cal_SETTINGS ViperDiag::GetCalSettings()
{
Cal_SETTINGS calSettings;

   calSettings.CalFF =  10e3;
   calSettings.CalDigSampleRate = 102.4e6;
   calSettings.CalDigNumSamples  = MATH.Round(calSettings.CalDigSampleRate / calSettings.CalFF); 
   calSettings.CalAwgSampleRate = calSettings.CalDigSampleRate * 2;
   calSettings.CalAwgNumSamples  = calSettings.CalDigNumSamples * 2;
   calSettings.CalNumberOfAverages = 256;
   calSettings.CalTxLoOffset = 1e6;
   calSettings.CalAWGTone = 20e6;
   calSettings.MaxTones = 100;

   return calSettings;
}




FloatS1D  ViperDiag::ApplyModCalFactors(FloatS1D iArray,FloatS1D qArray, FloatS1D calToneArray, FloatS1D calPhaseArray,FloatS1D calGainArray, FloatS sampleRate )
{

   FloatS1D inIArray;
   inIArray = iArray;

   UnsignedS tone1BinNumber;
   UnsignedS tone2BinNumber;
   FloatS1D tempPhaseArray;
   FloatS1D tempGainArray;
   IntS numAwgSamples = iArray.GetSize();
   FloatS1D phaseArray(numAwgSamples/2);
   FloatS1D gainArray(numAwgSamples/2);

   phaseArray = 0;
   gainArray = 1;


   //interpolate the complete phase array
   IntS start=1;
   for (IntS x=0;x < calToneArray.GetSize() - 1; ++x ) 
   {
      //find terminating value
      if (calToneArray[x+1] <= 0) continue;


      tone1BinNumber = BinNumberReal(calToneArray[x],sampleRate,numAwgSamples );
      tone2BinNumber = BinNumberReal(calToneArray[x+1],sampleRate,numAwgSamples );


      //std::cout<<"Tone 1: " <<  calToneArray[x]  <<"\tTone1 Bin: "<<tone1BinNumber <<"\tTone 2: " << calToneArray[x+1]   <<"\tTone2 Bin: "<<tone2BinNumber<<std::endl;
      



      tempPhaseArray = MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(calPhaseArray[x]),FloatS(calPhaseArray[x+1]));
      tempGainArray  = MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(calGainArray[x]),FloatS(calGainArray[x+1]));

      //put these values in the correct segment of phaseArray 
      VP.Pick(tempPhaseArray,0,1,phaseArray,start,1,tempPhaseArray.GetSize()); 
      VP.Pick(tempGainArray,0,1,gainArray  ,start,1,tempGainArray.GetSize()); 
      start= start + tempGainArray.GetSize();
   }//for x

/*
   int numtones = 9;
   double toneArray[9] = {5e6,10e6,15e6,20e6,25e6,30e6,35e6,40e6,45e6};

   for (int n =0; n < numtones; ++n) 
   {
      IntS Bin  =  BinNumberReal(FloatS(toneArray[n]), sampleRate,numAwgSamples);
      std::cout<<"Tone Bin Number: "<<  Bin  <<std::endl;
      std::cout<<"Apply mod Cal factors.Tone: "<<toneArray[n] << "\tGain: " <<gainArray[Bin] << "\tPhase: " <<  phaseArray[Bin]   <<std::endl;
   }
*/


    FloatS1D cosArray = MATH.Cos(phaseArray);
    FloatS1D sinArray = MATH.Sin(phaseArray);

    //Apply the gain.
    cosArray = gainArray * cosArray;
    sinArray = gainArray * sinArray;
/*
    for (int x = 0; x < cosArray.GetSize(); ++x) 
    {
       std::cout<<"index: " << x   <<".\tMag of cal factors: " << MATH.Sqrt(cosArray[x]*cosArray[x] + sinArray[x]*sinArray[x] ) <<std::endl;
       std::cout<<"index: " << x <<".\tPhase of cal factors: " << sinArray[x] / cosArray[x] << std::endl;
    }
*/









    FloatS1D cplxArray(numAwgSamples);

    VP.Pick(cosArray, 0, 1, cplxArray, 0, 2, numAwgSamples/2);
    VP.Pick(sinArray, 0, 1, cplxArray, 1, 2, numAwgSamples/2);






    iArray = MATH.FFT(iArray);
      //  std::cout<< "iArray[0] Before Apply Mod Calfactors: " << iArray[0]   <<std::endl;
FloatS1D iArrayTemp;
iArrayTemp = iArray;

    FloatS1D dcNyquist(2);
    dcNyquist.Slice(0,1) = FloatS1D(iArray.Slice(0, 1));

    iArray = MATH.ComplexMultiply(iArray, cplxArray);
    iArray.Slice(0,1) = dcNyquist;

/*
    for (int x = 2; x < iArray.GetSize()-1; x=x+2) 
    {    
       std::cout<<"Bin: "<<  x <<"\tBefore Correction Mag: " << MATH.Sqrt(iArrayTemp[x]*iArrayTemp[x] + iArrayTemp[x+1]*iArrayTemp[x+1])  <<"\tAfter Correction Mag: " << MATH.Sqrt(iArray[x]*iArray[x] + iArray[x+1]*iArray[x+1])  << std::endl;
       std::cout<<"Before Correction Phase: " << iArrayTemp[x]/iArrayTemp[x+1]  <<"\tAfter Correction Phase: " <<iArray[x]/iArray[x+1]  <<  "Phase Diff: " << iArrayTemp[x]/iArrayTemp[x+1] - iArray[x]/iArray[x+1]   <<std::endl;
    }
*/


    //std::cout<<"Before Correction Phase: " << iArrayTemp[tone2BinNumber*2]/iArrayTemp[tone2BinNumber*2 +1]  <<"\tAfter Correction Phase: " <<iArray[tone2BinNumber*2 ]/iArray[tone2BinNumber*2 +1]  <<  "Phase Diff: " << iArrayTemp[tone2BinNumber*2 ]/iArrayTemp[tone2BinNumber*2 +1] - iArray[tone2BinNumber*2 ]/iArray[tone2BinNumber*2 +1]   <<std::endl;

    //std::cout<< "iArray[0] After Apply Mod Calfactors: " << iArray[0]   <<std::endl;


    iArray = MATH.InverseFFT(iArray);




/*
    for (int y = 0; y < iArray.GetSize(); ++y)
    {    
       std::cout <<"in Apply mod   "  << inIArray[y] << "\t"   << iArray[y]   << std::endl;

    }
*/
return(iArray);



}


