//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_driver.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "target_name.h"
#include "config/phx_dighb/DIGHBGlobals.h"
#include "hb_ppmu_driver.h"
#include "hb_ppmu_properties.h"
//#include "hb_ppmu_gdt.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// pointer to delay manager
UTL_DELAY_MANAGER* UTLDM = NULL;

// debug
unsigned short HB_PPMU_DBG = 0x0000;

UTL_PROPERTY_MANAGER* VIPM = NULL;

using namespace std;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY POINTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_HB_PPMU_PR_CONFIG_V*									HBPPMUConfigV									= NULL;
UTL_HB_PPMU_PR_CONFIG_I*									HBPPMUConfigI									= NULL;
UTL_HB_PPMU_PR_CONFIG_MODE*								HBPPMUConfigMode							= NULL;
UTL_HB_PPMU_PR_CONNECT_PATH*							HBPPMUConnectPath							= NULL;
UTL_HB_PPMU_PR_HS_CONNECT_MODE*						HBPPMUHsConnectMode						= NULL;
UTL_HB_PPMU_PR_LS_CONNECT_MODE*						HBPPMULsConnectMode						= NULL;
UTL_HB_PPMU_PR_SWITCH_MODE*								HBPPMUSwitchMode							= NULL;
UTL_HB_PPMU_PR_GATE_STATE*								HBPPMUGateState								= NULL;
UTL_HB_PPMU_PR_ICLAMP_MIN*								HBPPMUIClampMin								= NULL;
UTL_HB_PPMU_PR_ICLAMP_MAX*								HBPPMUIClampMax								= NULL;
UTL_HB_PPMU_PR_VCLAMP_MIN*								HBPPMUVClampMin								= NULL;
UTL_HB_PPMU_PR_VCLAMP_MAX*								HBPPMUVClampMax								= NULL;
UTL_HB_PPMU_PR_VFORCE*										HBPPMUVForce									= NULL;
UTL_HB_PPMU_PR_VFORCE_RANGE*							HBPPMUVForceRange							= NULL;
UTL_HB_PPMU_PR_IFORCE*										HBPPMUIForce									= NULL;
UTL_HB_PPMU_PR_IFORCE_RANGE*							HBPPMUIForceRange							= NULL;
UTL_HB_PPMU_PR_FORCE_TYPE*								HBPPMUForceType								= NULL;
UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE* 		HBPPMUMeasureInvalid					= NULL; 
UTL_HB_PPMU_PR_MEASURE_TYPE*							HBPPMUMeasureType							= NULL;  
UTL_HB_PPMU_PR_MEASURE_VRANGE*						HBPPMUMeasureVRange						= NULL; 
UTL_HB_PPMU_PR_MEASURE_IRANGE*						HBPPMUMeasureIRange						= NULL;
UTL_HB_PPMU_PR_MEASURE_MODE*							HBPPMUMeasureMode							= NULL; 
UTL_HB_PPMU_PR_MEASURE_SAMPLES*						HBPPMUMeasureSamples					= NULL;
UTL_HB_PPMU_PR_MEASURE_DELAY*							HBPPMUMeasureDelay						= NULL;  
UTL_HB_PPMU_PR_MEASURE_METHOD*						HBPPMUMeasureMethod 					= NULL;
UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE*				HBPPMUMeasureFilterType				= NULL;
UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY*	HBPPMUMeasureFilterFrequency	= NULL;
UTL_HB_PPMU_PR_TIMEOUT*										HBPPMUTimeout									= NULL;
UTL_HB_PPMU_PR_VRAIL_MAX*									HBPPMURailMax									= NULL;  
UTL_HB_PPMU_PR_VRAIL_MIN*									HBPPMURailMin									= NULL; 
UTL_HB_PPMU_PR_ACCURACY*									HBPPMUAccuracy								= NULL;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::HB_PPMU_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
HB_PPMU_DRIVER::HB_PPMU_DRIVER(const char* hw_type, const char* iu_name) : UTL_DRIVER(iu_name, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL), m_hw_type(hw_type), m_iu_name(iu_name)
{
	// process debug flags
	HB_PPMU_DBG = 0x0000;
	HB_PPMU_DBG |= (getenv("HB_PPMU_DEBUG_POWER_UP") ? 0x0001 : 0x0000);
	HB_PPMU_DBG |= (getenv("HB_PPMU_DEBUG_TRACE") ? 0x0002 : 0x0000);

	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::HB_PPMU_DRIVER()");

	// register all supported hardware types
	m_hw_type_id = RegisterHardwareType(hw_type);
	if (HB_PPMU_DBG) Debug("  HARDWARE TYPE REGISTERED");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::~HB_PPMU_DRIVER()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
HB_PPMU_DRIVER::~HB_PPMU_DRIVER()
{
	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::~HB_PPMU_DRIVER()");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::Initialize(mode=%d)", driver_mode );

    if (!VIPM) VIPM = GetPropertyManager();

	/////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////
	return;				//	come back to this later
	/////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////

	// determine tester type
	std::string const &tester(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (HB_PPMU_DBG) Debug("  TESTER TYPE [%s]", tester.c_str());

	// if runtime 
	if (UTL_DRIVER_MODE_RUNTIME ==  driver_mode)
	{
		// create new resource descriptor
		UTL_RESOURCE_DESCRIPTOR *resource = new UTL_RESOURCE_DSP_DESCRIPTOR(m_hw_type, LTXC::PHX_DIGHB::CHANNELS_PER_BOARD, LTXC::PHX_DIGHB::RESOURCES_PER_CHANNEL, 1, EVc_AnalogPin);
		if (HB_PPMU_DBG) Debug("  RESOURCE DESCRIPTOR CREATED");

		UTL_RESOURCE_BOARD_INFO	boardInfo;

		if (strcmp(m_hw_type, "AWGHB_PPMU") == 0)
		{
			boardInfo.HardwareType 	= m_hw_type_id;
			boardInfo.BoardName 	= "PHX_AWGHB";
			boardInfo.PartNumber 	= "982-9999";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 0;
		}
		else
		{
			boardInfo.HardwareType 	= m_hw_type_id;
			boardInfo.BoardName 	= "PHX_DIGHB";
			boardInfo.PartNumber 	= "982-9998";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 0;
		}
		// add hardware types
		resource->AddHardwareType(m_hw_type_id, boardInfo);
		if (HB_PPMU_DBG) Debug("  HARDWARE TYPE ADDED");

		std::vector< std::string >	hbPrefixes;
		hbPrefixes.push_back( "VI" );
		resource->SetPrefixes( hbPrefixes );

		std::vector< std::string >	hbSuffixes;
		hbSuffixes.push_back( "AP" );
		hbSuffixes.push_back( "AN" );
		hbSuffixes.push_back( "BP" );
		hbSuffixes.push_back( "BN" );
		resource->SetSuffixes( hbSuffixes );

		// register descriptor with resource manager
		RegisterResource(resource);
		if (HB_PPMU_DBG) Debug("  RESOURCE DESCRIPTOR REGISTERED");
	}

	{
		// property modes
		UTL_PROPERTY_DESCRIPTION CACHE							= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ |															 UTL_PROPERTY_WITHOUT_VALIDATE);
		UTL_PROPERTY_DESCRIPTION CACHE_VALID				= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ																															);  
		UTL_PROPERTY_DESCRIPTION NO_SUPPORT					= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION READ								= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |															UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION READ_VALID					= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE |															UTL_PROPERTY_WITHOUT_CACHE																);  
		UTL_PROPERTY_DESCRIPTION READ_WRITE					= (UTL_PROPERTY_DESCRIPTION)(																													UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION VALID							= (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE																);  
		UTL_PROPERTY_DESCRIPTION WRITE							= (UTL_PROPERTY_DESCRIPTION)(															UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION WRITE_CACHE				= (UTL_PROPERTY_DESCRIPTION)(															UTL_PROPERTY_WITHOUT_READ |															 UTL_PROPERTY_WITHOUT_VALIDATE);  
		UTL_PROPERTY_DESCRIPTION WRITE_CACHE_VALID	= (UTL_PROPERTY_DESCRIPTION)(															UTL_PROPERTY_WITHOUT_READ																															);  
		UTL_PROPERTY_DESCRIPTION WRITE_VALID				= (UTL_PROPERTY_DESCRIPTION)(															UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE																);  

		// cache size
        unsigned short size = LTXC::PHX_DIGHB::RESOURCES_PER_BOARD;
        LTXC::Core::Resource dighbRsrcs("DIGHB_ALL");
        size *= dighbRsrcs.getInstrTypeInfo().getInstrumentList().size(); // Make cache support all our boards

		// register properties
		RegisterProperty (HBPPMUConfigV 									= new UTL_HB_PPMU_PR_CONFIG_V									(VI_PR_CONFIG_V, 									CACHE, size)); 
		RegisterProperty (HBPPMUConfigI 									= new UTL_HB_PPMU_PR_CONFIG_I									(VI_PR_CONFIG_I, 									CACHE, size));
		RegisterProperty (HBPPMUConfigMode 								= new UTL_HB_PPMU_PR_CONFIG_MODE							(VI_PR_CONFIG_MODE, 							CACHE, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_CONFIG_SETUP							(VI_PR_CONFIG_SETUP, 							WRITE));
		RegisterProperty (HBPPMUConnectPath 							= new UTL_HB_PPMU_PR_CONNECT_PATH							(VI_PR_CONNECT_PATH, 							CACHE, size));
		RegisterProperty (HBPPMUHsConnectMode 						= new UTL_HB_PPMU_PR_HS_CONNECT_MODE					(VI_PR_HS_CONNECT_MODE, 					CACHE, size));
		RegisterProperty (HBPPMULsConnectMode 						= new UTL_HB_PPMU_PR_LS_CONNECT_MODE					(VI_PR_LS_CONNECT_MODE, 					CACHE, size));
		RegisterProperty (HBPPMUSwitchMode 								= new UTL_HB_PPMU_PR_SWITCH_MODE							(VI_PR_SWITCH_MODE,								WRITE, size));
		RegisterProperty (HBPPMUGateState 								= new UTL_HB_PPMU_PR_GATE_STATE								(VI_PR_GATE_STATE, 								WRITE, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_CONNECT_SETUP						(VI_PR_CONNECT_SETUP, 						WRITE));
		RegisterProperty (HBPPMUIClampMin 								= new UTL_HB_PPMU_PR_ICLAMP_MIN								(VI_PR_ICLAMP_MIN, 								CACHE, size));
		RegisterProperty (HBPPMUIClampMax 								= new UTL_HB_PPMU_PR_ICLAMP_MAX								(VI_PR_ICLAMP_MAX, 								CACHE, size));
		RegisterProperty (HBPPMUVClampMin 								= new UTL_HB_PPMU_PR_VCLAMP_MIN								(VI_PR_VCLAMP_MIN, 								CACHE, size));
		RegisterProperty (HBPPMUVClampMax 								= new UTL_HB_PPMU_PR_VCLAMP_MAX								(VI_PR_VCLAMP_MAX, 								CACHE, size));
		RegisterProperty (HBPPMUVForce 										= new UTL_HB_PPMU_PR_VFORCE										(VI_PR_VFORCE, 										CACHE, size));
		RegisterProperty (HBPPMUIForce 										= new UTL_HB_PPMU_PR_IFORCE										(VI_PR_IFORCE, 										CACHE, size)); 
		RegisterProperty (HBPPMUVForceRange 							= new UTL_HB_PPMU_PR_VFORCE_RANGE							(VI_PR_VFORCE_RANGE, 							CACHE, size));
		RegisterProperty (HBPPMUIForceRange 							= new UTL_HB_PPMU_PR_IFORCE_RANGE							(VI_PR_IFORCE_RANGE, 							CACHE, size));
		RegisterProperty (HBPPMUForceType 								= new UTL_HB_PPMU_PR_FORCE_TYPE								(VI_PR_FORCE_TYPE, 								CACHE, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_FORCEV_SETUP							(VI_PR_FORCEV_SETUP, 							WRITE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_FORCEI_SETUP							(VI_PR_FORCEI_SETUP, 							WRITE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_MEASURE_INITIALIZE				(VI_PR_MEASURE_INITIALIZE, 				WRITE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_MEASURE_CLEAR						(VI_PR_MEASURE_CLEAR, 						WRITE));
		RegisterProperty (HBPPMUMeasureInvalid						= new UTL_HB_PPMU_PR_INVALID_MEASURE_VALUE		(VI_PR_INVALID_MEASURE_VALUE, 		CACHE, size));
		RegisterProperty (HBPPMUMeasureType								= new UTL_HB_PPMU_PR_MEASURE_TYPE							(VI_PR_MEASURE_TYPE,							CACHE, size));
		RegisterProperty (HBPPMUMeasureVRange							= new UTL_HB_PPMU_PR_MEASURE_VRANGE						(VI_PR_MEASURE_VRANGE, 						CACHE, size));
		RegisterProperty (HBPPMUMeasureIRange							= new UTL_HB_PPMU_PR_MEASURE_IRANGE						(VI_PR_MEASURE_IRANGE, 						CACHE, size));
		RegisterProperty (HBPPMUMeasureMode								= new UTL_HB_PPMU_PR_MEASURE_MODE							(VI_PR_MEASURE_MODE,							CACHE, size));
		RegisterProperty (HBPPMUMeasureSamples						= new UTL_HB_PPMU_PR_MEASURE_SAMPLES					(VI_PR_MEASURE_SAMPLES, 					READ, size));
		RegisterProperty (HBPPMUMeasureDelay							= new UTL_HB_PPMU_PR_MEASURE_DELAY						(VI_PR_MEASURE_DELAY, 						CACHE, size));
		RegisterProperty (HBPPMUMeasureMethod							= new UTL_HB_PPMU_PR_MEASURE_METHOD						(VI_PR_MEASURE_METHOD, 						CACHE)); 
		RegisterProperty (HBPPMUMeasureFilterType					= new UTL_HB_PPMU_PR_MEASURE_FILTER_TYPE			(VI_PR_MEASURE_FILTER_TYPE, 			CACHE, size));
		RegisterProperty (HBPPMUMeasureFilterFrequency		= new UTL_HB_PPMU_PR_MEASURE_FILTER_FREQUENCY	(VI_PR_MEASURE_FILTER_FREQUENCY,	CACHE, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_MEASURE_SETUP						(VI_PR_MEASURE_SETUP, 						WRITE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE			(VI_PR_READ_MEASURE_AVERAGE, 			READ, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES			(VI_PR_READ_MEASURE_SAMPLES, 			READ));
		RegisterProperty (																	new UTL_HB_PPMU_PR_READ_MEASURE_COUNT				(VI_PR_READ_MEASURE_COUNT, 				READ, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_DEFAULT_BANDWIDTH				(VI_PR_DEFAULT_BANDWIDTH, 				WRITE));
		RegisterProperty (HBPPMUTimeout										= new UTL_HB_PPMU_PR_TIMEOUT									(VI_PR_TIMEOUT, 									CACHE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_WAIT											(VI_PR_WAIT, 											READ, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_WAIT_FOR_CHARGE					(VI_PR_WAIT_FOR_CHARGE, 					READ, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_ALARM_STATUS							(VI_PR_ALARM_STATUS, 							READ));
		RegisterProperty (																	new UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT				(VI_PR_DUTY_CYCLE_CREDIT, 				READ, size));
		RegisterProperty (HBPPMURailMax 									= new UTL_HB_PPMU_PR_VRAIL_MAX								(VI_PR_VRAIL_MAX, 								CACHE, size));
		RegisterProperty (HBPPMURailMin	 									= new UTL_HB_PPMU_PR_VRAIL_MIN								(VI_PR_VRAIL_MIN, 								CACHE, size));
		RegisterProperty (HBPPMUAccuracy 									=	new UTL_HB_PPMU_PR_ACCURACY									(VI_PR_ACCURACY, 									WRITE, size));
		RegisterProperty (																	new UTL_HB_PPMU_PR_RAILSV_SETUP							(VI_PR_RAILSV_SETUP, 							WRITE));
		RegisterProperty (																	new UTL_HB_PPMU_PR_INITIALIZE								(VI_PR_INITIALIZE,								WRITE));

		//RegisterProperty (																	new VI_LEVELS_INTERPRETER 								(this, m_hw_type));
		//RegisterProperty (																	new VI_PIN_TYPE_INTERPRETER								(this, m_hw_type));
		//RegisterProperty (																	new VI_MCL_EXECUTIVE  										(this, m_hw_type));
		if (HB_PPMU_DBG) Debug("  PROPERTIES REGISTERED");

		// get instance of delay manager
		//UTLDM = UTL_DELAY_MANAGER::GetDelayManager();
		//if (!UTLDM)
		//	printf("***** HB: FAILED TO ACCESS DELAY MANAGER");

		//  register the GDT instrument for the hardware type
		//RegisterGDTInstrument(new HB_PPMU_GDT(m_hw_type));
		//if (HB_PPMU_DBG) Debug("  GDT REGISTERED");
	}
	if (HB_PPMU_DBG) Debug("  HB_PPMU::Initialize() DONE");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::ProcessEvent(event=%d)", driver_event);

	// process events
	switch (driver_event)
	{
		case UTL_DRIVER_EVENT_POWER_CYCLED:
			InitializeEntirePropertyCache();
			InitializeAllBoards();
			break;

		case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
			break;

		case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
			InitializeEntirePropertyCache ();                                       
			break;

		case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
			break;

		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
			break;

		case UTL_DRIVER_EVENT_PROGRAM_START:                                            
			break;

		case UTL_DRIVER_EVENT_END_OF_TEST:                                              
			break;

		case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
			break;

		case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
			break;

		case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
			break;

		default:                                                                        
			break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::InitializeAllBoards()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::InitializeAllBoards()
{
	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::InitializeAllBoards()");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::InitializeEntirePropertyCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::InitializeEntirePropertyCache ()
{
	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::InitializeEntirePropertyCache()");

	// initialize cache
	for (short id = 0 ; id < GetPropertiesNum() ; id++)
		if (GetProperty (id))
			GetProperty(id)->InitializeCache();
	if (HB_PPMU_DBG) Debug("  CACHE INITIALIZED");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::SetBoardIDs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool& ok_to_unload)
{

	///////////////////////////////////////////
	///////////////////////////////////////////
	//
	//  DISABLE DRIVERS BY NOT LOADING UNTIL 
	//	THEY HAVE BEEN CONVERTED TO THE NEW 
	//	GENERIC ADAPTER BOARD FORMAT
	//
	///////////////////////////////////////////
	///////////////////////////////////////////
	ok_to_unload = true;
	return;
	///////////////////////////////////////////
	///////////////////////////////////////////


	// trace
	if (HB_PPMU_DBG) Debug("HB_PPMU_DRIVER::SetBoardIDs()");

	// check board
	ok_to_unload = true;
	std::string tester(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (!tester.compare("PHX"))
	{
		tester += '_';
		UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, (tester + m_hw_type).c_str());
		ok_to_unload = false;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB_PPMU_DRIVER::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HB_PPMU_DRIVER::Debug(const char *format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	if (HB_PPMU_DBG & 0x0001)
	{
		char name[100];
		snprintf(name, 100, "%s/dighb_ppmu.log", getenv("HOME"));
		FILE* log = fopen(name, "a+"); 
		fprintf(log, "%s\n", str); 
		fclose(log);
	}
	else
		printf("%s\n", str);
}

