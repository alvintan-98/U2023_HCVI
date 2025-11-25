
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Test Global VI PPMULib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxUtso.h>

#include "support_lib/include/xs/xs_ppmu.h"

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0

//	#define	ONLY_RUN_ON_SIM

using namespace std;

namespace 
{
  PinM  Fx1Pin	= "PinFx1Ppmu1";
  //PinML Fx1Pins2	= "TwoFx1Pins"; // causes "Fatal error: 	Unable to access Shared Memory. You don't have the semaphore. "
  //PinML Fx1Pins4	= "FourFx1Pins";
  //PinML Fx1Pins8	= "EightFx1Pins";
  
  //std::string const DRIVERS[] = {"global_vi", ""};
  
  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();  
  bool isSim() {
	static bool isSim = drvMgr->isSimulator();
	return isSim;
  }
}

//
//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
//
/*
bool UsingTester ()
{
    printf ("\n--- Calling Driver Manager from HUT/EUT LIB ---\n");
    UTL_DRIVER_MANAGER		*pDM		= NULL;
    UTL_DRIVER  			*pFx1Ppmu	= NULL;
    UTL_PROPERTY_MANAGER	*pPM		= NULL;

    pDM			= UTL_DRIVER_MANAGER::GetDriverManager();
	if ( pDM != NULL )
	{
		pFx1Ppmu	= pDM->GetDriver( "fx1_ppmu" );
		if ( pFx1Ppmu != NULL )
		{
			pPM			= pFx1Ppmu->GetPropertyManager();
			if ( pPM != NULL )
			{
				return ! pPM->GetSimulation();
			}
			printf( "     Could not find fx1_ppmu property manager\n" );
		}
		printf( "     Could not find fx1_ppmu driver\n" );
	}
	printf( "     Could not find driver manager\n" );

	return false;
}
*/

//
//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
//

TEST( ValidPins )
{
  //XS_PPMU_TIMER *tmpTimer = new XS_PPMU_TIMER();
  //XS_PPMU_DRIVER *tmpTimer = new XS_PPMU_DRIVER(NULL);
  
  printf ("\n--- ValidPins ---\n");
  
  if (!isSim())
	printf ("  --- Using tester ---\n");
  else
	printf ("  --- Simulating tester ---\n");
  
  CHECK( Fx1Pin.Valid() );
  
  PinML Fx1Pins2	= "TwoFx1Pins";
  CHECK( Fx1Pins2.Valid() );
  //CHECK( Fx1Pins4.Valid() );
  //CHECK( Fx1Pins8.Valid() );
  

  printf( "--- Using %d sites ---\n\n", ActiveSites.GetNumSites() );

}


TEST( ConstraintsGetML )
{
  printf ("\n--- ContraintsGetML ---\n\n");

#ifdef	ONLY_RUN_ON_SIM
	if ( !isSim() )		//	make this a simulator only test
	{
		return;
	}
#endif

	printf ("\n--- ConstraintsGetML ---\n\n");

	PinML Fx1Pins4	= "FourFx1Pins";
	CHECK( Fx1Pins4.Valid() );

    FloatS1D 	minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VFORCE, maxFloat, minFloat);
    CHECK_CLOSE ( 7.0, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -2.0, minFloat, 1.0e-6 );

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_IFORCE, maxFloat, minFloat);
    CHECK_CLOSE ( 0.025, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -0.025, minFloat, 1.0e-6 );

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
    CHECK_CLOSE ( 7.0, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -2.0, minFloat, 1.0e-6 );

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
    CHECK_CLOSE ( 7.0, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -2.0, minFloat, 1.0e-6 );

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
    CHECK_CLOSE ( 0.025, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -0.025, minFloat, 1.0e-6 );

    VI.GetConstraints ( Fx1Pins4, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
    CHECK_CLOSE ( 0.025, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( -0.025, minFloat, 1.0e-6 );

}

TEST( ForceV_FX1 )
{
  printf ("\n--- ForceV - FX1 pins ---");

  PinML Fx1Pins4	= "FourFx1Pins";
  CHECK( Fx1Pins4.Valid() );
  CHECK( Fx1Pins4.GetNumPins() == 4 );
  
  FloatM forceValue;
  forceValue = "1V";
  
  //VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1Pins4, 10 mA);
  VI.ForceV(Fx1Pins4, forceValue);

  //VI.Gate (Fx1Pins4, VI_GATE_ON);
}
TEST( ForceV_FX2 )
{
  printf ("\n--- ForceV - FX2 pins ---");

  PinML Fx2Pins4	= "FourFx2Pins";
  CHECK( Fx2Pins4.Valid() );
  CHECK( Fx2Pins4.GetNumPins() == 4 );
  
  FloatM forceValue;
  forceValue = "1V";
  
  //VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1Pins4, 10 mA);
  VI.ForceV(Fx2Pins4, forceValue);
  //VI.Gate (Fx1Pins4, VI_GATE_ON);
}

TEST( ForceV_FX1_FX2 )
{
  printf ("\n--- ForceV - FX1 and FX2 pins ---");

  PinML FxPins8 = "EightFxPins";
  
  CHECK( FxPins8.Valid() );
  CHECK( FxPins8.GetNumPins() == 8 );
  FloatM forceValue;
  forceValue = "1V";
  
  //VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1Pins4, 10 mA);
  VI.ForceV(FxPins8, forceValue);
  //VI.Gate (Fx1Pins4, VI_GATE_ON);
}






