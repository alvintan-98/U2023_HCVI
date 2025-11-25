

///////////////////////////////////////////////////////
//
//      FX1-PPMU DRIVER
//
///////////////////////////////////////////////////////



#undef min
#undef max

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "fx1_ppmu.h"
#include "dev/UTLLevelsDriverSupport.h"


static	FX1_PPMU_DRIVER			*FX1_PPMUDriver = NULL;
static	UTL_PROPERTY_MANAGER	*fx1PpmuPM		= NULL;
static	UTL_DELAY_MANAGER		*DelayManager	= UTL_DELAY_MANAGER::GetDelayManager();

int FX1_PPMU_DRIVER::HWTypeFX1 = 0;

extern	bool BasicVarArrayToAid(const BasicVar &, ev_ArrayId &, const ev_SiteInfo &);

#if 0
const	bool DEBUG_FLAG	= true;
#else
const	bool DEBUG_FLAG	= false;
#endif

//	#define	SHOW_WORK

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class FX1_PPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

	FX1_PPMU_GDT_Instrument( int hw_type )  : UTL_VI_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created FX1_PPMU_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~FX1_PPMU_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


void FX1_PPMU_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "PPMU_FX1.xml" ;

	//	printf( "\n *****     Initialize Specific FX1_PPMU_GDT_Instrument\n" );

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( FX1_PPMU_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_FX1_PPMU_Link", xmlFile, "FX1_PPMU", GetHardwareType() ) ); 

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
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT );			//	DUT
	//	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_TO_ABUS",  			VI_TO_ABUS );			//	ABUS
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	2,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	DISCONNECTED

	//	connect HS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_LOCAL",	VI_MODE_LOCAL );			//	LOCAL
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 1,	"VI_MODE_REMOTE",	VI_MODE_REMOTE );			//	REMOTE
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 2,	"VI_MODE_VM",		VI_MODE_VM );				//	VM

	//	connect LS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_LOCAL",	VI_MODE_LOCAL );			//	LOCAL only

	//
	//	measure types	-	just these three for FX1_PPMU
	//
	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 0, measureTypes[ VI_MEASURE_UNDEFINED ],	VI_MEASURE_UNDEFINED );
	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 1, measureTypes[ VI_MEASURE_I ], 			VI_MEASURE_I );
	LoadEnum( VI_GDT_PR_MEASURE_TYPE, 2, measureTypes[ VI_MEASURE_V ], 			VI_MEASURE_V );

	//	measure method enums
	//
	StringS1D 	measureMethod( 2 ) ;
	measureMethod[ 0 ] = "MEASURE_PARALLEL";
	measureMethod[ 1 ] = "MEASURE_SERIAL";
	LoadEnums( VI_GDT_PR_MEASURE_METHOD, measureMethod );

	//	filter type enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS", VI_FILTER_BYPASS );		//	BYPASS only

	//	switch mode enums
	//
	LoadEnum( VI_GDT_PR_SWITCH_MODE,	0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO );				//	AUTO only

	//  active/passive state enums
	LoadEnum( VI_GDT_PR_DCL_STATE, 0, "PASSIVE", UTL_PASSIVE);
	LoadEnum( VI_GDT_PR_DCL_STATE, 1, "ACTIVE", UTL_ACTIVE);
	LoadEnum( VI_GDT_PR_PPMU_STATE, 0, "PASSIVE", UTL_PASSIVE);
	LoadEnum( VI_GDT_PR_PPMU_STATE, 1, "ACTIVE", UTL_ACTIVE);
}


// Levels and pin type support. These objects change the HW cell driver ID from 
// self to the gloval VI driver.
class FX1_PPMU_PIN_TYPE_INTERPRETER: public VI_PIN_TYPE_INTERPRETER 
{
public:
	FX1_PPMU_PIN_TYPE_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type):
    	VI_PIN_TYPE_INTERPRETER (parent_driver, hw_type)
        {HwCellDriverID = UTL_DRIVER_MANAGER::GetDriverManager()->
        	GetDriver("global_vi")->GetDriverID();}	
};

class FX1_PPMU_LEVELS_INTERPRETER: public VI_LEVELS_INTERPRETER 
{
public:
	FX1_PPMU_LEVELS_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type):
    	VI_LEVELS_INTERPRETER (parent_driver, hw_type)
        {HwCellDriverID = UTL_DRIVER_MANAGER::GetDriverManager()->
        	GetDriver("global_vi")->GetDriverID();}	
};




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// constructor
//

// constructor creates single object 
FX1_PPMU_DRIVER::FX1_PPMU_DRIVER( ) 
  : XS_PPMU_DRIVER( FX1_PPMU_CONSTANTS)
  //  : UTL_DRIVER( FX1_PPMU_NAME, FX1_PPMU_GENERIC_NAME, 
  //				  FX1_PPMU_VERSION, UTL_DRIVER_TYPE_PHYSICAL, UTL_DRIVER_NOT_SELF_SUFFICIENT)
  // add this constructor instead when the cross library idriver dependency is resolved
{
    if (!HWTypeFX1) {
        HWTypeFX1 = RegisterHardwareType("FX1");
    }
    HWType = HWTypeFX1;
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Initialize driver
//

void FX1_PPMU_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
	if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {
   	// Do not register the digital resource here. That is done in the 
	// xs_digital driver.
    }
	// use the object from the XS_PPMU_DRIVER base class
	XS_PPMU_DRIVER::Initialize(driver_mode); // call the base class method to create all the objects which can be used by this driver ins
	
	//
	//			Config and connect
	//
	RegisterProperty( properties->common_ppmu_CONNECT_PATH );
	RegisterProperty( properties->common_ppmu_HS_CONNECT_MODE );
	RegisterProperty( properties->common_ppmu_LS_CONNECT_MODE );
	RegisterProperty( properties->xs_ppmu_CONNECT_SETUP );
	RegisterProperty( properties->xs_ppmu_CONNECT_SETUP_HW );

	// added during PR_INITIALIZE iteration
	RegisterProperty( properties->common_ppmu_VCLAMP_MIN ); 
	RegisterProperty( properties->common_ppmu_VCLAMP_MAX );   
	RegisterProperty( properties->common_ppmu_ICLAMP_MIN );   
	RegisterProperty( properties->common_ppmu_ICLAMP_MAX );  
	RegisterProperty( properties->common_ppmu_CONFIG_MODE );  
	RegisterProperty( properties->common_ppmu_CONFIG_V );	   
	RegisterProperty( properties->common_ppmu_CONFIG_I );
	RegisterProperty( properties->common_ppmu_SWITCH_MODE );  
	RegisterProperty( properties->common_ppmu_GATE_STATE );   
	RegisterProperty( properties->xs_ppmu_INITIALIZE );   
	RegisterProperty( properties->xs_ppmu_INITIALIZE_HW );
	RegisterProperty( properties->common_ppmu_FORCE_TYPE );   
	RegisterProperty( properties->common_ppmu_VFORCE_RANGE ); 
	RegisterProperty( properties->common_ppmu_IFORCE_RANGE );
	// end added during PR_INITIALIZE iteration

	// new ones for the fillout iteration
	RegisterProperty( properties->common_ppmu_CONFIG_SETUP );
	RegisterProperty( properties->xs_ppmu_MEASURE_INITIALIZE );
	RegisterProperty( properties->xs_ppmu_MEASURE_INITIALIZE_HW );
	RegisterProperty( properties->common_ppmu_MEASURE_TYPE );
	RegisterProperty( properties->common_ppmu_MEASURE_MODE );
	RegisterProperty( properties->common_ppmu_INVALID_MEASURE_VALUE );
	RegisterProperty( properties->common_ppmu_MEASURE_FILTER_TYPE );
	RegisterProperty( properties->common_ppmu_MEASURE_SAMPLES );
	RegisterProperty( properties->common_ppmu_MEASURE_DELAY );
	RegisterProperty( properties->common_ppmu_MEASURE_METHOD );
	RegisterProperty( properties->common_ppmu_TIMEOUT );
	// end new ones for the fillout iteration

	// measure iteration
	RegisterProperty( properties->xs_ppmu_MEASURE_SETUP );
	RegisterProperty( properties->xs_ppmu_MEASURE_SETUP_HW );
	RegisterProperty( properties->common_ppmu_MEASURE_VRANGE );
	RegisterProperty( properties->common_ppmu_MEASURE_IRANGE );
	RegisterProperty( properties->xs_ppmu_READ_MEASURE_AVERAGE );
	RegisterProperty( properties->xs_ppmu_READ_MEASURE_AVERAGE_HW );

	// end measure iteration

	// forci iteration
	RegisterProperty(properties->xs_ppmu_FORCEI_SETUP );
	RegisterProperty(properties->xs_ppmu_FORCEI_SETUP_HW );
	RegisterProperty(properties->common_ppmu_IFORCE );

	RegisterProperty( properties->common_ppmu_ACCURACY );
	RegisterProperty( properties->common_ppmu_DEFAULT_BANDWIDTH );
	RegisterProperty( properties->common_ppmu_WAIT );
	RegisterProperty( properties->common_ppmu_WAIT_FOR_CHARGE );
	RegisterProperty( properties->common_ppmu_RAILSV_SETUP );
	RegisterProperty( properties->common_ppmu_VRAIL_MAX );
	RegisterProperty( properties->common_ppmu_VRAIL_MIN );
	RegisterProperty( properties->common_ppmu_ALARM_STATUS );
	RegisterProperty( properties->common_ppmu_DUTY_CYCLE_CREDIT );

	RegisterProperty(properties->common_ppmu_MEASURE_CLEAR );
	RegisterProperty(properties->common_ppmu_READ_MEASURE_COUNT );
	RegisterProperty(properties->common_ppmu_MEASURE_FILTER_FREQUENCY );

	RegisterProperty(properties->common_ppmu_DCL_STATE);
	RegisterProperty(properties->common_ppmu_PPMU_STATE);
	
	RegisterProperty(properties->common_ppmu_TRIGGER_CONNECT);

	// end forci iteration
	

	//RegisterProperty( new FX1_PPMU_PR_CONFIG_SETUP	  (VI_PR_CONFIG_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) );
	//RegisterProperty( new FX1_PPMU_PR_CONNECT_SETUP   (VI_PR_CONNECT_SETUP,  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) );

	//RegisterProperty( Fx1PpmuConfigV 		= new FX1_PPMU_PR_CONFIG_V 		 (VI_PR_CONFIG_V,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
	//RegisterProperty( Fx1PpmuConfigI 		= new FX1_PPMU_PR_CONFIG_I 	 	 (VI_PR_CONFIG_I, 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty( Fx1PpmuConfigMode		= new FX1_PPMU_PR_CONFIG_MODE	 (VI_PR_CONFIG_MODE, 	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE )));
	//RegisterProperty( Fx1PpmuConnectPath	= new FX1_PPMU_PR_CONNECT_PATH   (VI_PR_CONNECT_PATH,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)) );
	//RegisterProperty( Fx1PpmuHSConnectMode	= new FX1_PPMU_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)) );
	//RegisterProperty( Fx1PpmuLSConnectMode	= new FX1_PPMU_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)) );
	//RegisterProperty( Fx1PpmuSwitchMode		= new FX1_PPMU_PR_SWITCH_MODE 	 (VI_PR_SWITCH_MODE, 	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE )));
	//RegisterProperty( Fx1PpmuGateState		= new FX1_PPMU_PR_GATE_STATE 	 (VI_PR_GATE_STATE, 	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)) );

	//
	//			Force
	//

	// do a dummy register here, this property will be registered for real by global_vi since it involves writing to HW
	//RegisterProperty( new FX1_PPMU_PR_FORCEV_SETUP	  (VI_PR_FORCEV_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) );
	//RegisterProperty( new FX1_PPMU_PR_FORCEV_SETUP	  (VI_PR_FORCEV_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE)) );
	// This driver will do the validate method, but not the write method.  Write is done by the global driver.  this must be called first since validate is here

	RegisterProperty( properties->xs_ppmu_FORCEV_SETUP );
	RegisterProperty( properties->xs_ppmu_FORCEV_SETUP_HW );
	//RegisterProperty( new FX1_PPMU_PR_FORCEV_SETUP	  (VI_PR_FORCEV_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE)) );
	//RegisterProperty( new FX1_PPMU_PR_FORCEV_SETUP_HW	  (VI_PR_FORCEV_SETUP_HW,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE)) );
	
	//RegisterProperty( new FX1_PPMU_PR_FORCEI_SETUP    (VI_PR_FORCEI_SETUP,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)) );

	//RegisterProperty ( Fx1PpmuForceType		= new FX1_PPMU_PR_FORCE_TYPE 	 (VI_PR_FORCE_TYPE,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 

	//RegisterProperty ( Fx1PpmuVForce 		= new FX1_PPMU_PR_VFORCE 		 (VI_PR_VFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
	RegisterProperty( properties->common_ppmu_VFORCE );
	//RegisterProperty ( Fx1PpmuVRange 		= new FX1_PPMU_PR_VRANGE 	 	 (VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuVClampMin 	= new FX1_PPMU_PR_VCLAMP_MIN   	 (VI_PR_VCLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuVClampMax 	= new FX1_PPMU_PR_VCLAMP_MAX   	 (VI_PR_VCLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

	//RegisterProperty ( Fx1PpmuIForce 		= new FX1_PPMU_PR_IFORCE 		 (VI_PR_IFORCE,       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
	//RegisterProperty ( Fx1PpmuIRange 		= new FX1_PPMU_PR_IRANGE 	 	 (VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuIClampMin 	= new FX1_PPMU_PR_ICLAMP_MIN   	 (VI_PR_ICLAMP_MIN,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuIClampMax 	= new FX1_PPMU_PR_ICLAMP_MAX   	 (VI_PR_ICLAMP_MAX,   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

	//
	//			Measure
	//
	//RegisterProperty ( new FX1_PPMU_PR_MEASURE_INITIALIZE 	(VI_PR_MEASURE_INITIALIZE,	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( new FX1_PPMU_PR_MEASURE_CLEAR 	 	(VI_PR_MEASURE_CLEAR,		 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( new FX1_PPMU_PR_MEASURE_SETUP		(VI_PR_MEASURE_SETUP,      	 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

	//RegisterProperty ( new FX1_PPMU_PR_READ_MEASURE_AVERAGE (VI_PR_READ_MEASURE_AVERAGE,(UTL_PROPERTY_DESCRIPTION) 	(UTL_PROPERTY_READ_ONLY)));  
	//RegisterProperty ( new FX1_PPMU_PR_READ_MEASURE_COUNT 	(VI_PR_READ_MEASURE_COUNT,	(UTL_PROPERTY_DESCRIPTION) 	(UTL_PROPERTY_READ_ONLY)));  
	//	RegisterProperty ( new FX1_PPMU_PR_READ_MEASURE_SAMPLES (VI_PR_READ_MEASURE_SAMPLES,(UTL_PROPERTY_DESCRIPTION) 	(UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));  //cannot have cache

	//RegisterProperty ( Fx1PpmuInvMeasValue 	 = new FX1_PPMU_PR_INVALID_MEASURE_VALUE	(VI_PR_INVALID_MEASURE_VALUE,		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuMeasMethod	 = new FX1_PPMU_PR_MEASURE_METHOD 	 		(VI_PR_MEASURE_METHOD,				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));  
	//RegisterProperty ( Fx1PpmuMeasType 		 = new FX1_PPMU_PR_MEASURE_TYPE		 		(VI_PR_MEASURE_TYPE,  				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuMeasMode 		 = new FX1_PPMU_PR_MEASURE_MODE		 		(VI_PR_MEASURE_MODE,  				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE )));
	//RegisterProperty ( Fx1PpmuMeasVRange 	 = new FX1_PPMU_PR_MEASURE_VRANGE	 		(VI_PR_MEASURE_VRANGE,  			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuMeasIRange 	 = new FX1_PPMU_PR_MEASURE_IRANGE	 		(VI_PR_MEASURE_IRANGE,  			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuMeasSamples 	 = new FX1_PPMU_PR_MEASURE_SAMPLES	  		(VI_PR_MEASURE_SAMPLES,  			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuMeasDelay 	 = new FX1_PPMU_PR_MEASURE_DELAY	  		(VI_PR_MEASURE_DELAY,				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuMeasFilterType = new FX1_PPMU_PR_MEASURE_FILTER_TYPE		(VI_PR_MEASURE_FILTER_TYPE,			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuMeasFilterFreq = new FX1_PPMU_PR_MEASURE_FILTER_FREQUENCY	(VI_PR_MEASURE_FILTER_FREQUENCY,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE )));

	//RegisterProperty ( 							 new FX1_PPMU_PR_INITIALIZE				(VI_PR_INITIALIZE,					(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuTimeout		   = new FX1_PPMU_PR_TIMEOUT				(VI_PR_TIMEOUT,						(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));  
	//RegisterProperty ( Fx1PpmuAccuracy		   = new FX1_PPMU_PR_ACCURACY         		(VI_PR_ACCURACY,  					(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ + UTL_PROPERTY_WITHOUT_WRITE + UTL_PROPERTY_WITHOUT_VALIDATE + UTL_PROPERTY_WITHOUT_CACHE )));
	//RegisterProperty ( Fx1PpmuDefaultBandwidth = new FX1_PPMU_PR_DEFAULT_BANDWIDTH 		(VI_PR_DEFAULT_BANDWIDTH,   		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuWait			   = new FX1_PPMU_PR_WAIT					(VI_PR_WAIT,		 				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
	//RegisterProperty ( Fx1PpmuWaitForCharge	   = new FX1_PPMU_PR_WAIT_FOR_CHARGE		(VI_PR_WAIT_FOR_CHARGE,		 		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));
	//RegisterProperty ( Fx1PpmuRailsVsetup	   = new FX1_PPMU_PR_RAILSV_SETUP			(VI_PR_RAILSV_SETUP,      			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)));
	//RegisterProperty ( Fx1PpmuVrailMax 		   = new FX1_PPMU_PR_VRAIL_MAX	        	(VI_PR_VRAIL_MAX,    				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuVrailMin 		   = new FX1_PPMU_PR_VRAIL_MIN	        	(VI_PR_VRAIL_MIN,    				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
	//RegisterProperty ( Fx1PpmuAlarmStatus 	   = new FX1_PPMU_PR_ALARM_STATUS			(VI_PR_ALARM_STATUS, 				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));  
	//RegisterProperty ( Fx1PpmuDutyCycleCredit  = new FX1_PPMU_PR_DUTY_CYCLE_CREDIT		(VI_PR_DUTY_CYCLE_CREDIT, 			(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_CACHE)));  

    // Levels object and pin type support. Note that the MCL Executive
    // property is registered in the global_vi driver.
    RegisterProperty (new FX1_PPMU_LEVELS_INTERPRETER 	(this, HWType));
  	RegisterProperty (new FX1_PPMU_PIN_TYPE_INTERPRETER	(this, HWType));

    fx1PpmuPM = ::FX1_PPMUDriver->GetPropertyManager();

	//
 	//	register the GDT instrument for the hardware type
	//
    RegisterGDTInstrument( new FX1_PPMU_GDT_Instrument( HWType) );



}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Time out and wait
//

void FX1_PPMU_DRIVER::SetBoardIDs ( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload )
{
	const char *fxDigitalName = "TH_PECFX";
	//	const char *fxDigitalName = "TH_FACFX";

    //	Go through the passed boards and set flag to false if it finds boards this driver can 
    //	control. Otherwise this driver will end up loaded on HF/HFi and it will try to talk to 
    //	X-series hardware.

    OkayToUnload = true;
	for ( int board = 0; board < crate_board_info.size(); board++ )
	{
		if ( strcmp( (const char *)(crate_board_info[ board ].brd_name), fxDigitalName ) == 0 )
		{
			OkayToUnload = false;
			break;
		}
	}
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// process events
//

void FX1_PPMU_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
#if 0
	const PinML	*myPins	= fx1PpmuPM->GetCurrentPins();

	cout << "    ProcessEvent pins : " << *myPins << " : event : " << driver_event << std::endl;
#endif

	//	This routine will be called by system software to communicate system and
	//	program events.
	//
    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD	  :
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD :
        case UTL_DRIVER_EVENT_POWER_CYCLED		  :
		{
			//	Doing a complete initialization before program load is important 
			//	to insure the hardware is in a proper initial state especially
			//	if the previous test session has terminated abnormally.
			//
			//	Doing a complete initialization after program unload is important
			//	for leaving the hardware in a safe state in which it may end up
			//	staying for a long time.
			//
			//	This type of initialization includes opening of relays, resetting
			//	levels, freeing pattern and waveform memories, stopping running
			//	patterns and waveforms, etc.

			//	Initialize hardware here:

			//	VI.Initialize( *myPins );

			//	Initialize the property cache to match the hardware here:
			//
			for( int idx = 0;  idx < GetPropertiesNum(); idx++ )
			{
				if ( GetProperty( idx ) )
				{
					GetProperty( idx )->InitializeCache();
				}
			}

			break;
		}
        case UTL_DRIVER_EVENT_END_OF_TEST	:
		{
			//	We get this at the end of the program execution, which may be in the
			//	case of a normal program termination, a fault, or hitting the 
			//	Reset button of the OpToolor.
			//	In these cases the instrument driver must put the instrument in a 
			//	condition that will insure the safety of the DUT. This requires some
			//	selective initialization including stopping of patterns and
			//	waveforms and removing power from the DUT by disconnecting and
			//	resetting the output levels if necessary.
			//	Note that this reset is part of the test time and only the minimum
			//	necessary actions should be taken here.

			//	A selective initialization of the hardware goes here:

			//	FX1 is also Digital and TMU; full init done elsewhere

			//	Selectively initialize the property cache to match the hardware 
			//	here:
			//
			GetProperty( VI_PR_CONNECT_PATH 	)->InitializeCache();
			GetProperty( VI_PR_HS_CONNECT_MODE 	)->InitializeCache();
			GetProperty( VI_PR_LS_CONNECT_MODE 	)->InitializeCache();
			GetProperty( VI_PR_FORCE_TYPE 			)->InitializeCache();   // SPR 143438 IFVM dependent on FORCE_TYPE cache

			GetProperty( VI_PR_VFORCE 			)->InitializeCache();
			GetProperty( VI_PR_VFORCE_RANGE 	)->InitializeCache();
			GetProperty( VI_PR_VCLAMP_MIN		)->InitializeCache();
			GetProperty( VI_PR_VCLAMP_MAX		)->InitializeCache();

			GetProperty( VI_PR_IFORCE 			)->InitializeCache();
			GetProperty( VI_PR_IFORCE_RANGE 	)->InitializeCache();           // SPR 143438 IFVM dependent on IFORCE_RANGE cache
			GetProperty( VI_PR_ICLAMP_MIN		)->InitializeCache();
			GetProperty( VI_PR_ICLAMP_MAX		)->InitializeCache();

			GetProperty( VI_PR_MEASURE_VRANGE 	)->InitializeCache();
			GetProperty( VI_PR_MEASURE_IRANGE 	)->InitializeCache();
			GetProperty( VI_PR_MEASURE_SAMPLES 	)->InitializeCache();

            break;
		}
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD		:
		{
			break;
		}
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD	:
		{
            break;
		}
        case UTL_DRIVER_EVENT_PROGRAM_START			:
		{
            break;
		}
    }
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// 	instance
//

extern "C" UTL_DRIVER* get_fx1_ppmu_driver_instance()
{
    if ( FX1_PPMUDriver == NULL )
{
        FX1_PPMU_CONSTANTS = new PPMU_CONSTANTS(FX1_PPMU_NAME, FX1_PPMU_GENERIC_NAME, FX1_PPMU_VERSION,
                                                FX1_PPMU_MAX_VFORCE, FX1_PPMU_MIN_VFORCE,
                                                FX1_PPMU_MAX_VRANGE, FX1_PPMU_MIN_VRANGE,
                                                FX1_PPMU_MAX_VMEAS,  FX1_PPMU_MIN_VMEAS,
                                                FX1_PPMU_MAX_VCLAMP, FX1_PPMU_MIN_VCLAMP,
                                                FX1_PPMU_MAX_VCLAMP, FX1_PPMU_MIN_VCLAMP,
                                                FX1_PPMU_VCLAMP_DIFF_MIN,
                                                FX1_PPMU_MAX_IFORCE, FX1_PPMU_MIN_IFORCE,
                                                FX1_PPMU_MAX_IRANGE, FX1_PPMU_MIN_IRANGE, FX1_PPMU_DEFAULT_IRANGE,
                                                FX1_PPMU_MAX_IMEAS,  FX1_PPMU_MIN_IMEAS,
                                                FX1_PPMU_MAX_ICLAMP, FX1_PPMU_MIN_ICLAMP, FX1_PPMU_ICLAMP_DIFF_MIN);

        FX1_PPMU_CONSTANTS->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FX1_PPMU_IRANGE0,
                                                                                          EVr_PPMU_2UA_RANGE,
                                                                                          FX1_PPMU_IFORCE_RANGE0_DELAY,
                                                                                          FX1_PPMU_IMEAS_RANGE0_DELAY));
        FX1_PPMU_CONSTANTS->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FX1_PPMU_IRANGE1,
                                                                                          EVr_PPMU_20UA_RANGE,
                                                                                          FX1_PPMU_IFORCE_RANGE1_DELAY,
                                                                                          FX1_PPMU_IMEAS_RANGE1_DELAY));
        FX1_PPMU_CONSTANTS->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FX1_PPMU_IRANGE2,
                                                                                          EVr_PPMU_200UA_RANGE,
                                                                                          FX1_PPMU_IFORCE_RANGE2_DELAY,
                                                                                          FX1_PPMU_IMEAS_RANGE2_DELAY));

        FX1_PPMU_CONSTANTS->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FX1_PPMU_IRANGE3,
                                                                                          EVr_PPMU_2MA_RANGE,
                                                                                          FX1_PPMU_IFORCE_RANGE3_DELAY,
                                                                                          FX1_PPMU_IMEAS_RANGE3_DELAY));
        FX1_PPMU_CONSTANTS->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FX1_PPMU_IRANGE4,
                                                                                          EVr_PPMU_25MA_RANGE,
                                                                                          FX1_PPMU_IFORCE_RANGE4_DELAY,
                                                                                          FX1_PPMU_IMEAS_RANGE4_DELAY));

        FX1_PPMUDriver = new FX1_PPMU_DRIVER();
    }

    return FX1_PPMUDriver;
}




