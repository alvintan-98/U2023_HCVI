///////////////////////////////////////////////////////
//
//      FXHV-PPMU DRIVER
//
///////////////////////////////////////////////////////



//#undef min
//#undef max

//#ifndef RUNTIMEDATA_HXX
//#include <RunTimeData.hxx>
//#endif

#include "fxhv_ppmu.h"
#include "dev/UTLLevelsDriverSupport.h"


extern "C" UTL_DRIVER *get_fxhv_ppmu_driver_instance();

static	UTL_PROPERTY_MANAGER            *fxhvPpmuPM      = NULL;
static	UTL_DELAY_MANAGER		*DelayManager	= UTL_DELAY_MANAGER::GetDelayManager();

int                                      FXHV_PPMU_DRIVER::HWTypeFXHV = 0;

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
class FXHV_PPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{
  
public:
  
  FXHV_PPMU_GDT_Instrument( int hw_type )  : UTL_VI_GDT_Instrument( hw_type )
  { 
	//	printf( "\n *****     Created FXHV_PPMU_GDT_Instrument : hardware type %d\n", hw_type );
	hwType = hw_type;
  }
  
  ~FXHV_PPMU_GDT_Instrument()
  { }
  
  virtual	void 	InitializeSpecific( void );
  int GetHardwareType(void) { return hwType; }
private:
  int hwType;
};

//void FXHV_PPMU_GDT_Instrument::GetHardwareType( void)
//{
//  return hwType;
//}
void FXHV_PPMU_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "PPMU_FXHV.xml" ;

	//	printf( "\n *****     Initialize Specific FXHV_PPMU_GDT_Instrument\n" );

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( FXHV_PPMU_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_FXHV_PPMU_Link", xmlFile, "FXHV_PPMU", GetHardwareType() ) );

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
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	DISCONNECTED

	//	connect HS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 0,	"VI_MODE_LOCAL",	VI_MODE_LOCAL );			//	LOCAL
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 1,	"VI_MODE_REMOTE",	VI_MODE_REMOTE );			//	REMOTE
	LoadEnum( VI_GDT_PR_CONNECT_MODE_HS, 2,	"VI_MODE_VM",		VI_MODE_VM );				//	VM

	//	connect LS mode enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_MODE_LS, 0,	"VI_MODE_LOCAL",	VI_MODE_LOCAL );			//	LOCAL only

	//  active/passive state enus
	LoadEnum( VI_GDT_PR_DCL_STATE, 0, "PASSIVE", UTL_PASSIVE);
	LoadEnum( VI_GDT_PR_DCL_STATE, 1, "ACTIVE", UTL_ACTIVE);
	LoadEnum( VI_GDT_PR_PPMU_STATE, 0, "PASSIVE", UTL_PASSIVE);
	LoadEnum( VI_GDT_PR_PPMU_STATE, 1, "ACTIVE", UTL_ACTIVE);
	//
	//	measure types	-	just these three for FXHV_PPMU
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
}


class FXHV_PR_DUT_RELAY: public UTL_PROPERTY_BOOL_PM1D
{
public:
  FXHV_PR_DUT_RELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags )
        : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, XS_NUM_DIGITAL_CHANNELS, FALSE ) {}

  void Read (const utl_IPinML& pins, BoolM1D& value)
  {
        const int DT_BIT = BIT_20;
        IntM1D data(pins.GetNumPins());

        evRead(PERLY, pins, data);

        utl_IPinMLIter      pIter;
        utl_IRIntM1DIter    dataIter( data, pIter );
        utl_IRWBoolM1DIter  valueIter( value, pIter );

        for ( pIter = pins.Begin() ; !pIter.End() ; pIter++ ) {
              if (*dataIter & DT_BIT) {
                  *valueIter = true;   // True when DUT relay readback bit is set
              }
              else {
                  *valueIter = false;  // False otherwise.
              }
        }
  }
};


// Levels and pin type support. These objects change the HW cell driver ID from 
// self to the gloval VI driver.
class FXHV_PPMU_PIN_TYPE_INTERPRETER: public VI_PIN_TYPE_INTERPRETER 
{
public:
	FXHV_PPMU_PIN_TYPE_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type):
    	VI_PIN_TYPE_INTERPRETER (parent_driver, hw_type)
        {HwCellDriverID = UTL_DRIVER_MANAGER::GetDriverManager()->
        	GetDriver("global_vi")->GetDriverID();}	
};

class FXHV_PPMU_LEVELS_INTERPRETER: public VI_LEVELS_INTERPRETER 
{
public:
	FXHV_PPMU_LEVELS_INTERPRETER (UTL_DRIVER* parent_driver, int hw_type):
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


static PPMU_CONSTANTS *getFxhvPpmuConstants()
{
	PPMU_CONSTANTS *constants = new PPMU_CONSTANTS(FXHV_PPMU_NAME, FXHV_PPMU_GENERIC_NAME, FXHV_PPMU_VERSION,
                                                FXHV_PPMU_MAX_VFORCE, FXHV_PPMU_MIN_VFORCE,
                                                FXHV_PPMU_MAX_VRANGE, FXHV_PPMU_MIN_VRANGE,
                                                FXHV_PPMU_MAX_VMEAS,  FXHV_PPMU_MIN_VMEAS,
                                                FXHV_PPMU_MAX_VCLAMP_HI, FXHV_PPMU_MIN_VCLAMP_HI,
                                                FXHV_PPMU_MAX_VCLAMP_LO, FXHV_PPMU_MIN_VCLAMP_LO,
                                                FXHV_PPMU_VCLAMP_DIFF_MIN,
                                                FXHV_PPMU_MAX_IFORCE, FXHV_PPMU_MIN_IFORCE,
                                                FXHV_PPMU_MAX_IRANGE, FXHV_PPMU_MIN_IRANGE, FXHV_PPMU_DEFAULT_IRANGE,
                                                FXHV_PPMU_MAX_IMEAS,  FXHV_PPMU_MIN_IMEAS,
                                                FXHV_PPMU_MAX_ICLAMP, FXHV_PPMU_MIN_ICLAMP, FXHV_PPMU_ICLAMP_DIFF_MIN);

        constants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FXHV_PPMU_IRANGE1,
                                                                                          EVr_PPMU_20UA_RANGE,
                                                                                          FXHV_PPMU_IFORCE_RANGE1_DELAY,
                                                                                          FXHV_PPMU_IMEAS_RANGE1_DELAY));
        constants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FXHV_PPMU_IRANGE2,
                                                                                          EVr_PPMU_200UA_RANGE,
                                                                                          FXHV_PPMU_IFORCE_RANGE2_DELAY,
                                                                                          FXHV_PPMU_IMEAS_RANGE2_DELAY));

        constants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FXHV_PPMU_IRANGE3,
                                                                                          EVr_PPMU_2MA_RANGE,
                                                                                          FXHV_PPMU_IFORCE_RANGE3_DELAY,
                                                                                          FXHV_PPMU_IMEAS_RANGE3_DELAY));
        constants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(FXHV_PPMU_IRANGE4,
                                                                                          EVr_PPMU_25MA_RANGE,
                                                                                          FXHV_PPMU_IFORCE_RANGE4_DELAY,
                                                                                          FXHV_PPMU_IMEAS_RANGE4_DELAY));

	return constants;
}


// constructor creates single object
FXHV_PPMU_DRIVER::FXHV_PPMU_DRIVER( )
  : XS_PPMU_DRIVER(getFxhvPpmuConstants())
{
    if (!HWTypeFXHV) {
        HWTypeFXHV = RegisterHardwareType("FXHV");
    }
    HWType = HWTypeFXHV;
}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Initialize driver
//

void FXHV_PPMU_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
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


	//
	//			Force
	//
	RegisterProperty( properties->xs_ppmu_FORCEV_SETUP );
	RegisterProperty( properties->xs_ppmu_FORCEV_SETUP_HW );
	RegisterProperty( properties->common_ppmu_VFORCE );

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
// end forci iteration

	// Register so the GDT can know the correct state of the combo DCL/PPMU relay for the FXHV
        RegisterProperty(properties->common_ppmu_COMBO_DCL_PPMU_RELAY);

        RegisterProperty(properties->common_ppmu_DCL_STATE);
        RegisterProperty(properties->common_ppmu_PPMU_STATE);

        // SPR 143517: Add UTL_PROPERTY_WITHOUT_GLOBAL_SS and UTL_PROPERTY_WITHOUT_LOCAL_SS to cause error if property is accessed during sequence recording.
        RegisterProperty(new FXHV_PR_DUT_RELAY (VI_PR_DUT_RELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));
	
	RegisterProperty(properties->common_ppmu_TRIGGER_CONNECT);
    
    // Levels object and pin type support. Note that the MCL Executive
    // property is registered in the global_vi driver.
    RegisterProperty (new FXHV_PPMU_LEVELS_INTERPRETER 	(this, HWType));
  	RegisterProperty (new FXHV_PPMU_PIN_TYPE_INTERPRETER(this, HWType));

	// get_fxhv_ppmu_driver_instance gets the super class object, i.e. XS_PPMU_DRIVER
    fxhvPpmuPM = get_fxhv_ppmu_driver_instance()->GetPropertyManager();

	//
 	//	register the GDT instrument for the hardware type
	//
    RegisterGDTInstrument( new FXHV_PPMU_GDT_Instrument( HWType) );

}

//
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Time out and wait
//

void FXHV_PPMU_DRIVER::SetBoardIDs ( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload )
{
	const char *fxDigitalName = "TH_PECHV";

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

void FXHV_PPMU_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
#if 0
	const PinML	*myPins	= fxhvPpmuPM->GetCurrentPins();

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

			//	FXHV is also Digital and TMU; full init done elsewhere

			//	Selectively initialize the property cache to match the hardware 
			//	here:
			//
			GetProperty( VI_PR_CONNECT_PATH 	)->InitializeCache();
			GetProperty( VI_PR_HS_CONNECT_MODE 	)->InitializeCache();
			GetProperty( VI_PR_LS_CONNECT_MODE 	)->InitializeCache();
			GetProperty( VI_PR_FORCE_TYPE 		)->InitializeCache();      // SPR 143438 IFVM dependent on FORCE_TYPE cache

			GetProperty( VI_PR_VFORCE 		)->InitializeCache();
			GetProperty( VI_PR_VFORCE_RANGE 	)->InitializeCache();
			GetProperty( VI_PR_VCLAMP_MIN		)->InitializeCache();
			GetProperty( VI_PR_VCLAMP_MAX		)->InitializeCache();

			GetProperty( VI_PR_IFORCE 		)->InitializeCache();
			GetProperty( VI_PR_IFORCE_RANGE 	)->InitializeCache();      // SPR 143438 IFVM dependent on IFORCE_RANGE cache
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

extern "C" UTL_DRIVER* get_fxhv_ppmu_driver_instance()
{
	static FXHV_PPMU_DRIVER *driver = new FXHV_PPMU_DRIVER();

    return driver;
}
