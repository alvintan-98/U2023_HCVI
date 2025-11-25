
#include <unit_test/LtxSutMacros.h>
#include "UnisonDriver.h"

using namespace std;

const  int	MAX_PNAME = 1025;

char sim_tester_name[ MAX_PNAME ];

//	int ev_i_am_ghost = 1;	/* See comments in sur_main.cxx */

//	int ev_i_am_evtc = 0; //this is set to be true only inside evtc process (evtc_main.cxx)


//	UTL_STORED_STATES_MANAGER	UTLStoredStatesManager;

bool  DoTestDriverSetup( void )
{

	//
	///////////////////////////////////////////////////////////////
	//
	//	this is a runtime solution - need a compile time solution
	//	what are the relevant compiler directives to solve this  
	//	ifdef LINUX_TARGET ??
	//	ifdef DEBUG_MODE ??
	//
	//	at least this is better; it used to be required in DriverManager itself
	//
	///////////////////////////////////////////////////////////////
	//

	char	*customerDir	= getenv( "CUSTOMER_DIR" );	

	char	simPath[ 1024 ];
	const char *defaultSim	= "/default_sims/cx_sim";

	using_sim = false;
	char	*testerName = getenv( "LTX_TESTER" );
	if ( testerName != NULL )
	{
		strncpy( sim_tester_name, testerName, MAX_PNAME );
		if ( strstr( testerName, "_sim" ) != NULL )
		{
			using_sim = true;
		}
	}

	//	strcpy( simPath, customerDir );
	//	strcat( simPath, defaultSim );
	//	setenv( "LTX_TESTER",	simPath,	1 );

	char	driverPath[ 1024 ];
	strncpy( driverPath, customerDir, 1015 );
	strcat( driverPath, "/idrivers" );
	//setenv( "UNISON_ADDON_DEV",	driverPath,	1 );

	UTOverrideDriverLoad();
	return true;
}



TEST( DRIVER_MANAGER )
{

	printf( "\n" );

	//	create the Driver Manager which will also create the Resource Manager
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

#if 0
	printf ( "\n    =====>>>>> Create the Driver Manager\n" );
	printf( "\n" );
	printf ( "    Driver Manager : %p\n", pUDM );
	printf( "\n" );
	printf ( "\n    =====>>>>> Create the Resource Manager\n" );
	printf( "\n" );
#endif

	CHECK( pUDM != NULL );

///////////////////////////////////////////////////////////////
//
//	Just some quick testing for Generic Diag drivers
//

	//	there is a problem in valgrind if generic diag drivers are loaded and unloaded 
	//	followed by loading generic app drivers - definitely lost memory
	//	disable until cause can be found
	//
//	#define	TEST_GENERIC_DIAG
#ifdef	TEST_GENERIC_DIAG
	printf ( "\n    =====>>>>> Load Generic Diag drivers\n" );
	pUDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_DIAG );

	CHECK( ! pUDM->DriverLoadError() );		//	uncomment when there are some generic drivers
	pUDM->ClearDriverLoadError();
	CHECK( pUDM->GetDriversNum() >= 2 );
	CHECK( pUDM->GetPropertyManagerNum() >= 2 );

	//	printf ( "    Show Current State of Driver Manager\n" );
	//	pUDM->DebugDump(); printf( "\n" );

	printf ( "    =====>>>>> Initialize All Drivers\n" );
	pUDM->Initialize();

	CHECK( pUDM->GetDriversNum() >= 2 );

	//	printf ( "    Show Current State of Driver Manager\n" );
	//	pUDM->DebugDump(); printf( "\n" );

	printf ( "    =====>>>>> Unload Generic Diag drivers\n" );
	pUDM->UnloadDrivers( UTL_DRIVER_TYPE_GENERIC_DIAG );

	CHECK( pUDM->GetDriversNum() == 0 );
	CHECK( pUDM->GetPropertyManagerNum() == 0 );
	CHECK( pUDM->GetHardwareTypeNum() > 0);

#if 0
	printf ( "    Show Current State of Driver Manager\n" );
	pUDM->DebugDump(); printf( "\n" );
#endif

#if 0
	printf ( "    =====>>>>> Delete Driver Manager and Drivers\n\n" );
	delete pUDM;	
	pUDM = NULL;

	//	recreate the Driver Manager which will also create the Resource Manager
	pUDM = UTL_DRIVER_MANAGER::GetDriverManager();
#endif

#endif


///////////////////////////////////////////////////////////////

	printf ( "    =====>>>>> Load Generic Apps drivers\n" );
	pUDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );

	CHECK( pUDM );
	CHECK( ! pUDM->DriverLoadError() );
	pUDM->ClearDriverLoadError();
	CHECK( pUDM->GetDriversNum() >= 6 );

	CHECK( pUDM->GetPropertyManager( "vi" ) != NULL );
	CHECK( pUDM->GetPropertyManagerNum() >= 6 );
#ifdef	TEST_GENERIC_DIAG
	CHECK( pUDM->GetHardwareTypeNum() > 0);
#else
	CHECK( pUDM->GetHardwareTypeNum() == 0);
#endif

	printf ( "    =====>>>>> Load Physical drivers\n" );

//	#define	LOAD_DRIVERS_ALL_AT_ONCE
#ifdef	LOAD_DRIVERS_ALL_AT_ONCE

	pUDM->LoadDrivers( UTL_DRIVER_TYPE_PHYSICAL );

#else

	pUDM->LoadDriver( "dmd_system" );
	pUDM->LoadDriver( "system_phx" );
	pUDM->LoadDriver( "system_x" );

	pUDM->LoadDriver( "cbit_adapter" );
	pUDM->LoadDriver( "cbit_dibu" );
	pUDM->LoadDriver( "cbit_fx" );
	pUDM->LoadDriver( "cbit_hcovi" );
	pUDM->LoadDriver( "cbit_ovi" );
	pUDM->LoadDriver( "cbit_sdu" );

	pUDM->LoadDriver( "awghr_clock" );
	pUDM->LoadDriver( "awghsb_clock" );
	pUDM->LoadDriver( "dighr_clock" );
	pUDM->LoadDriver( "dighsb_clock" );
	pUDM->LoadDriver( "nh_clock" );

	pUDM->LoadDriver( "cpmu_x" );

#ifdef	STOP_LOADING_162277
	pUDM->LoadDriver( "dc_test_cpmu" );
	pUDM->LoadDriver( "dc_test_mix" );
	pUDM->LoadDriver( "dc_test_vi" );

	pUDM->LoadDriver( "dmd_digital" );
	pUDM->LoadDriver( "dpin96_digital" );
	pUDM->LoadDriver( "fx1_digital" );
	pUDM->LoadDriver( "fx2_digital" );
	pUDM->LoadDriver( "fxhs_digital" );
	pUDM->LoadDriver( "fxhv_digital" );
	pUDM->LoadDriver( "phx_digital" );
	pUDM->LoadDriver( "xs_digital" );
#endif

#if 0
		//	Initialize definitely lost block
		pUDM->LoadDriver( "dmm_34401a" );
#endif
#ifdef	STOP_LOADING_162277
	pUDM->LoadDriver( "dmm_34458a" );
	pUDM->LoadDriver( "rf16" );
	pUDM->LoadDriver( "rf32" );
	pUDM->LoadDriver( "rfnh" );
#endif

#if 0
		//	Initialize definitely lost block
		pUDM->LoadDriver( "hsio" );
		pUDM->LoadDriver( "hsio_ppmu" );		//	can't load if hsio is not loaded
#endif

#ifdef	STOP_LOADING_162277
	pUDM->LoadDriver( "dpin96_tmu" );
	pUDM->LoadDriver( "fxtmp" );
	pUDM->LoadDriver( "qtmp" );
	pUDM->LoadDriver( "vis16_tmu" );
#endif

	pUDM->LoadDriver( "ovi" );
	pUDM->LoadDriver( "hcovi" );
#ifdef	STOP_LOADING_162277
	pUDM->LoadDriver( "vi16" );
	pUDM->LoadDriver( "hdvi" );
	pUDM->LoadDriver( "hvvi" );
	pUDM->LoadDriver( "pvvi" );
	pUDM->LoadDriver( "dps16" );
	pUDM->LoadDriver( "qfvi" );
	pUDM->LoadDriver( "vis16" );
	pUDM->LoadDriver( "dpin96_ppmu" );
	pUDM->LoadDriver( "global_vi" );
	pUDM->LoadDriver( "awgmw_ppmu" );
	pUDM->LoadDriver( "digmw_ppmu" );
	//	pUDM->LoadDriver( "vs1k" );
#endif
#if 0
		//	LoadDriver definitely lost block
		pUDM->LoadDriver( "fx1_ppmu" );
		pUDM->LoadDriver( "fxhs_ppmu" );
		pUDM->LoadDriver( "fx2_ppmu" );
		pUDM->LoadDriver( "fxhv_ppmu" );
#endif

#ifdef	STOP_LOADING_162277
	pUDM->LoadDriver( "awghr" );
	pUDM->LoadDriver( "awghsb" );
	pUDM->LoadDriver( "awgmw" );
	pUDM->LoadDriver( "awgnh" );
	pUDM->LoadDriver( "dctm" );
	pUDM->LoadDriver( "dighb" );
	pUDM->LoadDriver( "dighr" );
	pUDM->LoadDriver( "dighsb" );
	pUDM->LoadDriver( "digmw" );
	pUDM->LoadDriver( "dignh" );
#endif

#endif

	CHECK( ! pUDM->DriverLoadError() );
	pUDM->ClearDriverLoadError();
	CHECK( pUDM->GetDriversNum() >= 15 );
	CHECK( pUDM->GetPropertyManagerNum() >= 6 );
	CHECK( pUDM->GetHardwareTypeNum() >= 10 );

	UTL_DRIVER *pCPMU = pUDM->GetDriver( "cpmu" );

	CHECK( pCPMU != NULL );
	CHECK( pCPMU->GetDriverType() == UTL_DRIVER_TYPE_GENERIC_APPS );
	CHECK( pCPMU->GetResourceManager() != NULL );
	CHECK( pCPMU->GetDelayManager() != NULL );
	CHECK( pCPMU->GetPropertyManager() != NULL );
	CHECK_EQUAL( pUDM->GetPropertyManager( "cpmu" ), pCPMU->GetPropertyManager()  );

	CHECK( pUDM->GetHardwareTypeNum() >= 10 );
	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );

	UTL_DRIVER *pCPMU_X = pUDM->GetDriver( "cpmu_x" );
	CHECK( pCPMU_X != NULL );
	if ( pCPMU_X != NULL )
	{
		CHECK( pCPMU_X->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL );
		CHECK( pCPMU_X->GetResourceManager() != NULL );
		CHECK( pCPMU_X->GetDelayManager() != NULL );
		CHECK( pCPMU_X->GetPropertyManager() != NULL );
		CHECK_EQUAL( pUDM->GetPropertyManager( "cpmu_x" ), pCPMU_X->GetPropertyManager()  );

		CHECK( pUDM->GetHardwareTypeNum() >= 10 );
		CHECK_EQUAL(  0, pCPMU_X->GetResourceDescriptorsNum() );
	}

	int numDrivers =  pUDM->GetDriversNum();
	int numProps   =  pUDM->GetPropertyManagerNum();

	printf ( "    =====>>>>> Unload Some Drivers\n" );
	pUDM->UnloadDriver( pUDM->GetDriver( "cpmu_x" ) );
	//pUDM->UnloadDriver( pUDM->GetDriver( "cps" ) );
	pUDM->UnloadDriver( pUDM->GetDriver( "hcovi" ) );

	CHECK( numDrivers - pUDM->GetDriversNum() >= 2 );
	CHECK_EQUAL( 0, numProps - pUDM->GetPropertyManagerNum() );
	CHECK( pUDM->GetHardwareTypeNum() >= 10 );

	numDrivers =  pUDM->GetDriversNum();
	numProps   =  pUDM->GetPropertyManagerNum();

	pCPMU = pUDM->GetDriver( "cpmu" );
	CHECK( NULL != pCPMU );
	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );

	CHECK( NULL == pUDM->GetDriver( "cpmu_x" ) );
	//CHECK( NULL == pUDM->GetDriver( "cps" ) );
	CHECK( NULL == pUDM->GetDriver( "hcovi" ) );

	printf ( "    =====>>>>> Initialize All Loaded Drivers\n" );
	pUDM->Initialize();
	//	CHECK( ! pUDM->IsSelfSufficient() );

	UTL_DRIVER *pVI = pUDM->GetDriver( "vi" );
	CHECK ( pUDM->GetPropertyType( pVI, 0 )  != UTL_PROPERTY_TYPE_INVALID );
	CHECK ( pUDM->GetPropertyType( "vi", 0 ) != UTL_PROPERTY_TYPE_INVALID );

	UTL_DRIVER *pOVI = pUDM->GetDriver( "ovi" );
	CHECK ( pUDM->GetPropertyType( pOVI, 0 )  != UTL_PROPERTY_TYPE_INVALID );
	CHECK ( pUDM->GetPropertyType( "ovi", 0 ) != UTL_PROPERTY_TYPE_INVALID );
	//	pUDM->DebugDump();

	CHECK_EQUAL( 0, numDrivers - pUDM->GetDriversNum() );
	CHECK_EQUAL( 0, numProps - pUDM->GetPropertyManagerNum() );
	CHECK( pUDM->GetHardwareTypeNum() >= 10 );

	CHECK( NULL != pUDM->GetDriver( "cpmu" ) );
	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );

	CHECK( NULL == pUDM->GetDriver( "cpmu_x" ) );

	CHECK( pUDM->GetDriversNum() >= 12 );
	CHECK( pUDM->GetPropertyManagerNum() >= 6 );
	CHECK( pUDM->GetHardwareTypeNum() >= 10 );

#if 0
	printf ( "    =====>>>>> Check GDT setups\n" );
	std::vector < UTL_GDT_INSTRUMENT *> GDTInstrArray;
	int		HWTypeOVI = pUDM->GetHardwareType( "OVI" );
	bool	status = pUDM->GetGDTInstrument( HWTypeOVI, GDTInstrArray );
	CHECK_EQUAL( true,	status );
	CHECK      ( GDTInstrArray.size() >= 1 );

	int		HWTypeFX1 = pUDM->GetHardwareType( "FX1" );
	status = pUDM->GetGDTInstrument( HWTypeFX1, GDTInstrArray );
	CHECK_EQUAL( true,  status );
	CHECK      ( GDTInstrArray.size() >= 3 );
	CHECK_EQUAL( false, UTL_RESOURCE_MANAGER::instance()->IsPinless( HWTypeFX1 ) );
#endif

#if 0
	int		HWTypeFX1None = pUDM->GetHardwareType( "FX1_No_Pin" );
	CHECK_EQUAL( true, UTL_RESOURCE_MANAGER::instance()->IsPinless( HWTypeFX1None ) );
#endif

	printf ( "    =====>>>>> Load Drivers for Validation\n" );
	vector< string >  hardwareTypes;
	hardwareTypes.clear();
	hardwareTypes.push_back( "HCOVI" );

	pUDM->LoadDriversForValidation( hardwareTypes );

	printf ( "    =====>>>>> Post Load Drivers for Validation\n" );

	CHECK( pUDM->GetDriversNum() >= 15 );
	CHECK( pUDM->GetPropertyManagerNum() >= 6 );
	CHECK( pUDM->GetHardwareTypeNum() >= 10 );

#if 0
	pCPMU = pUDM->GetDriver( "cpmu" );
	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );
	pCPMU_X = pUDM->GetDriver( "cpmu_x" );
	CHECK_EQUAL(  0, pCPMU_X->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pUDM->GetDriver( "cpmu_x" )->GetResourceDescriptorsNum() );
#else
	UTL_DRIVER *pHCOVI = pUDM->GetDriver( "hcovi" );
	CHECK_EQUAL(  0, pHCOVI->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pUDM->GetDriver( "hcovi" )->GetResourceDescriptorsNum() );
#endif

	pOVI = pUDM->GetDriver( "ovi" );
	CHECK ( pUDM->GetPropertyType( pOVI, 0 )  != UTL_PROPERTY_TYPE_INVALID );
	CHECK ( pUDM->GetPropertyType( "ovi", 0 ) != UTL_PROPERTY_TYPE_INVALID );
	CHECK (  pUDM->GetDriver( "ovi" )->GetResourceDescriptorsNum() > 0 );
	CHECK (  pOVI->GetResourceDescriptorsNum() > 0 );
	CHECK ( pOVI->GetPropertiesNum() >=  10 );
	CHECK ( pUDM->GetDriver( "ovi" )->GetPropertiesNum() >= 10 );

#if 0

	CHECK_EQUAL( 15, pUDM->GetDriversNum() );
	CHECK_EQUAL(  6, pUDM->GetPropertyManagerNum() );
	CHECK_EQUAL( 10, pUDM->GetHardwareTypeNum() );

	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );
	CHECK_EQUAL(  0, pCPMU_X->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU_X->GetPropertiesNum() );

	printf ( "    =====>>>>> Initialize All Loaded Drivers\n" );
	pUDM->Initialize();

	CHECK_EQUAL( 15, pUDM->GetDriversNum() );
	CHECK_EQUAL(  6, pUDM->GetPropertyManagerNum() );
	CHECK_EQUAL( 10, pUDM->GetHardwareTypeNum() );

	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );
	CHECK_EQUAL(  1, pCPMU_X->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  2, pCPMU_X->GetPropertiesNum() );

#endif

#if 0

	char *TestCase[] = {
		"R12.0.0",
		"R12.0.9",
		"R12.0.99",
		"R12.99.99",
		"R14.3.0",
		"R14.4.6",
		"R14.6.6",
		"R12.4.6",
		"R12.5.6",
		"R14.5.6",
		"R15.5.6",
		"R15.0.0",
		"R14.5.5",
		"R3.4.6",
		"R14.5.99",
		"R12.5.7",
		"R12.6.0"
	};

	UTL_DRIVER *pDig;
	printf ( "\n\n" );
	for ( int idx = 0; idx < (sizeof( TestCase ) / sizeof ( TestCase[ 0 ] )) ;  idx++ )
	{
		pDig = pUDM->GetDriver( "digital", TestCase[ idx ] );
		printf ( "     Driver version for %s version %-10s : %s\n", "digital", TestCase[ idx ], 
			( pDig != NULL ) ? pDig->GetDriverVersion() : "No Driver" ); 
	}
	printf ( "\n\n" );

#endif

#if 0
	printf ( "\n    =====>>>>> Exchange Inventory\n" );
	pUDM->ExchangeInventory();

	CHECK_EQUAL(  8, pUDM->GetDriversNum() );
	CHECK_EQUAL(  4, pUDM->GetPropertyManagerNum() );
	CHECK_EQUAL( 11, pUDM->GetHardwareTypeNum() );

	printf ( "\n    ====>>>>  Load Drivers for Validation\n" );
	vector< string >  hardwareTypes;
	hardwareTypes.clear();
	hardwareTypes.push_back( "FX1" );
	hardwareTypes.push_back( "CPS" );
	//	hardwareTypes.push_back( "VI16" );
	//	hardwareTypes.push_back( "ECPS" );
	// hardwareTypes.push_back( "CPMU_DPS" );

	pUDM->LoadDriversForValidation( hardwareTypes );

	printf ( "    =====>>>>> Post Load Drivers for Validation\n" );
	pUDM->DebugDump();

	CHECK_EQUAL( 15, pUDM->GetDriversNum() );
	CHECK_EQUAL(  6, pUDM->GetPropertyManagerNum() );
	CHECK_EQUAL( 10, pUDM->GetHardwareTypeNum() );

	CHECK_EQUAL(  0, pCPMU->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  0, pCPMU->GetPropertiesNum() );
	CHECK_EQUAL(  1, pCPMU_X->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  2, pCPMU_X->GetPropertiesNum() );

	CHECK_EQUAL(  1, pUDM->GetDriver( "cpmu_x" )->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  2, pUDM->GetDriver( "cpmu_x" )->GetPropertiesNum() );
	CHECK_EQUAL(  1, pUDM->GetDriver( "hcovi" )->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  7, pUDM->GetDriver( "hcovi" )->GetPropertiesNum() );
	CHECK_EQUAL(  3, pUDM->GetDriver( "cps" )->GetResourceDescriptorsNum() );
	CHECK_EQUAL(  2, pUDM->GetDriver( "cps" )->GetPropertiesNum() );

#endif

	UTL_RESOURCE_MANAGER *pURM = UTL_RESOURCE_MANAGER::instance();
	// 	pURM->DebugDump();
	(void) pURM; // Stop unused variable message.

	printf ( "    =====>>>>> Delete Driver Manager and Drivers\n\n" );
	delete pUDM;	

}

SIMPLE_RUN_ALL_WITH_PRE_SETUP( DoTestDriverSetup );



