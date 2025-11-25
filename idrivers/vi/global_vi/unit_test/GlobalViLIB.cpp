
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
#include "UnisonDriver.h"
#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
#include "support_lib/include/xs/XS_Utilities.h" // for evRead()

//#include "/vobs/idrivers/support_lib/include/xs_ppmu.h" 

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0
#define PERLY_DONT_CARE_BIT_MASK 0x7FE0FFFF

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

TEST( BasicConnect_FX1 )
{
  printf ("\n--- Basic Connect - FX1 pins ---\n");

  PinML Fx1Pins4	= "FourFx1Pins";
  IntM1D readData(Fx1Pins4.GetNumPins());
  IntM1D perlyExpectData(Fx1Pins4.GetNumPins(), 0x44);
  IntM dataAcrossSites;
  //cout << readData << endl;
  
  VI.Initialize ( Fx1Pins4 );
  VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  evRead(PERLY, Fx1Pins4, readData);
  //	cout << hex << "actual:        " << readData << endl;
  //	cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << perlyExpectData << endl;
  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( BasicConnect_FX2 )
{
  printf ("\n--- Basic Connect - FX2 pins ---\n");

  PinML fourPins	= "FourFx2Pins";
  IntM1D readData(fourPins.GetNumPins());
  IntM1D perlyExpectData(fourPins.GetNumPins(), 0x45);
  IntM dataAcrossSites;
  //cout << readData << endl;
  RunTime.Breakpoint("BeforeConnect", "Before Connect");

  VI.Initialize ( fourPins );
  VI.Connect(fourPins, VI_TO_DUT, VI_MODE_REMOTE);
  RunTime.Breakpoint("AfterConnect", "After Connect");
  
  evRead(PERLY, fourPins, readData);
  RunTime.Breakpoint("AfterEVRead", "Before EVRead");
  //	cout << hex << "actual:        " << readData << endl;
  //	cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << perlyExpectData << endl;
  RunTime.Breakpoint("DoneTest", "DONE!!");
  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( BasicConnect_FXHV )
{
  printf ("\n--- Basic Connect - FXHV pins ---\n");

  PinML fourPins        = "FourFxhvPins";
  IntM1D readData(fourPins.GetNumPins());
  IntM1D perlyExpectData(fourPins.GetNumPins(), 0x44);
  IntM dataAcrossSites;
  //cout << readData << endl;
  RunTime.Breakpoint("BeforeConnect", "Before Connect");

  VI.Initialize ( fourPins );
  VI.Connect(fourPins, VI_TO_DUT, VI_MODE_REMOTE);
  RunTime.Breakpoint("AfterConnect", "After Connect");

  evRead(PERLY, fourPins, readData);
  RunTime.Breakpoint("AfterEVRead", "Before EVRead");
  //	cout << hex << "actual:        " << readData << endl;
  //	cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << perlyExpectData << endl;
  //RunTime.Breakpoint("DoneTest", "DONE!!");
  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( BasicConnect_FX1_FX2_FXHV )
{
  printf ("\n--- Basic Connect - FX1, FX2, and FXHV pins ---\n");
  PinML Fx1Pins             = "FourFx1Pins";
  PinML Fx2Pins             = "FourFx2Pins";
  PinML FxhvPins            = "FourFxhvPins";
  PinML EightFx1Fx2Pins     = "EightFx1Fx2Pins"; // is FourFx1Pins + FourFx2Pins
  PinML EightFx1FxhvPins    = "EightFx1FxhvPins"; // is FourFx1Pins + FourFxhvPins
  PinML EightFx2Fxhvpins    = "EightFx2FxhvPins"; // is FourFx2Pins + FourFxhvPins
  PinML TwelveFxPins        = "TwelveFxPins";     // is FourFx1Pins + FourFx2Pins + FourFxhvPins
  
  IntM1D Fx1ReadData(Fx1Pins.GetNumPins());
  IntM1D Fx1PerlyExpectData(Fx1Pins.GetNumPins(), 0x44);
  IntM1D Fx2ReadData(Fx2Pins.GetNumPins());
  IntM1D Fx2PerlyExpectData(Fx2Pins.GetNumPins(), 0x45);
  IntM1D FxhvReadData(FxhvPins.GetNumPins());
  IntM1D FxhvPerlyExpectData(FxhvPins.GetNumPins(), 0x44);
  
  VI.Initialize ( Fx1Pins );
  VI.Connect(Fx1Pins, VI_TO_DUT, VI_MODE_REMOTE);
  evRead(PERLY, Fx1Pins, Fx1ReadData);
  CHECK((Fx1ReadData & PERLY_DONT_CARE_BIT_MASK) == Fx1PerlyExpectData);

  //	cout << hex << "FX1 actual:        " << Fx1ReadData << endl;
  //	cout << hex << "masked actual: " << (Fx1ReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << Fx1PerlyExpectData << endl;
  evRead(PERLY, Fx2Pins, Fx2ReadData);

  CHECK((Fx2ReadData & PERLY_DONT_CARE_BIT_MASK) == Fx2PerlyExpectData);

  //	cout << hex << "FX2 actual:        " << Fx2ReadData << endl;
  //	cout << hex << "masked actual: " << (Fx2ReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << Fx2PerlyExpectData << endl;
  evRead(PERLY, FxhvPins, FxhvReadData);
  CHECK((FxhvReadData & PERLY_DONT_CARE_BIT_MASK) == FxhvPerlyExpectData);
  //	cout << hex << "FXHV actual:        " << FxhvReadData << endl;
  //	cout << hex << "masked actual: " << (FxhvReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //	cout << hex << "expected:      " << FxhvPerlyExpectData << endl;
}

TEST( Disconnect )
{
  printf ("\n--- Disconnect ---\n");
  const int numTests = 7;
  PinML pinArray[numTests];
  PinML pins;
  // PinML fx2Pins = "FourFx2Pins";
  pinArray[0] = "FourFx1Pins";
  pinArray[1] = "FourFx2Pins";
  pinArray[2] = "FourFxhvPins";
  pinArray[3] = "EightFx1Fx2Pins";
  pinArray[4] = "EightFx1FxhvPins";
  pinArray[5] = "EightFx2FxhvPins";
  pinArray[6] = "TwelveFxPins";


  for (int i = 0; i < numTests; i++) {
	pins = pinArray[i];
	IntM1D readData(pins.GetNumPins());
	IntM1D perlyExpectData(pins.GetNumPins(), 0x0);

//	if (i == 2) { // connect the FX2 pins up, so when the disconnect happens, there is something to disconnect
//	  VI.Connect(fx2Pins, VI_TO_DUT, VI_MODE_REMOTE);
//	}

	VI.Initialize ( pins );
	VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Disconnect(pins);
	evRead(PERLY, pins, readData);
	  //cout << hex << "actual:        " << readData << endl;
	  //cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
	  //cout << hex << "expected:      " << perlyExpectData << endl;
	CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
  }
  
}

TEST( ForceV_FX1 )
{
  printf ("\n--- ForceV - FX1 pins ---\n");

  PinML Fx1Pins4	= "FourFx1Pins";
  CHECK( Fx1Pins4.Valid() );
  CHECK( Fx1Pins4.GetNumPins() == 4 );
  
  FloatM forceValue;
  forceValue = "1V";
  
  //VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1Pins4, 10 mA);
  VI.ForceV(Fx1Pins4, forceValue);

  //XS_PPMU_TIMER *tmpTimer = new XS_PPMU_TIMER();
  
  //VI.Gate (Fx1Pins4, VI_GATE_ON);
}
TEST( ForceV_FX2 )
{
  printf ("\n--- ForceV - FX2 pins ---\n");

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

TEST( ForceV_FXHV )
{
  printf ("\n--- ForceV - FXHV pins ---\n");

  PinML FxhvPins4        = "FourFxhvPins";
  CHECK( FxhvPins4.Valid() );
  CHECK( FxhvPins4.GetNumPins() == 4 );

  FloatM forceValue;
  forceValue = "1V";

  //VI.Connect(FxhvPins4, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(FxhvPins4, 10 mA);
  VI.ForceV(FxhvPins4, forceValue);
  //VI.Gate (FxhvPins4, VI_GATE_ON);
}

TEST( ForceV_FX1_FX2_FXHV )
{
  printf ("\n--- ForceV - FX1, FX2, and FXHV pins ---\n");

  PinML Fx1Fx2Pins8  = "EightFx1Fx2Pins";
  PinML Fx1FxhvPins8 = "EightFx1FxhvPins";
  PinML Fx2FxhvPins8 = "EightFx2FxhvPins";
  PinML FxPins12     = "TwelveFxPins";
  
  CHECK( Fx1Fx2Pins8.Valid() );
  CHECK( Fx1Fx2Pins8.GetNumPins() == 8 );
  CHECK( Fx1FxhvPins8.Valid() );
  CHECK( Fx1FxhvPins8.GetNumPins() == 8 );
  CHECK( Fx2FxhvPins8.Valid() );
  CHECK( Fx2FxhvPins8.GetNumPins() == 8 );
  CHECK( FxPins12.Valid() );
  CHECK( FxPins12.GetNumPins() == 12 );

  FloatM forceValue;
  forceValue = "1V";
  
  //VI.Connect(Fx1Fx2Pins8, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1Fx2Pins8, 10 mA);
  VI.ForceV(Fx1Fx2Pins8, forceValue);
  //VI.Gate (Fx1Fx2Pins8, VI_GATE_ON);

  //VI.Connect(Fx1FxhvPins8, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx1FxhvPins8, 10 mA);
  VI.ForceV(Fx1FxhvPins8, forceValue);
  //VI.Gate (Fx1FxhvPins8, VI_GATE_ON);

  //VI.Connect(Fx2FxhvPins8, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(Fx2FxhvPins8, 10 mA);
  VI.ForceV(Fx2FxhvPins8, forceValue);
  //VI.Gate (Fx2FxhvPins8, VI_GATE_ON);

  //VI.Connect(FxPins12, VI_TO_DUT, VI_MODE_REMOTE);
  //VI.SetClampsI(FxPins12, 10 mA);
  VI.ForceV(FxPins12, forceValue);
  //VI.Gate (FxPins12, VI_GATE_ON);
}

TEST( BasicInitialize_FX1 )
{
  printf ("\n--- Basic Initialize - FX1 pins ---\n");

  PinML Fx1Pins4	= "FourFx1Pins";
  IntM1D readData(Fx1Pins4.GetNumPins());
  IntM1D perlyExpectData(Fx1Pins4.GetNumPins(), 0x0);
  IntM dataAcrossSites;
  //cout << hex << readData << endl;
  
  VI.Initialize(Fx1Pins4);
  VI.Connect(Fx1Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Initialize(Fx1Pins4);
  evRead(PERLY, Fx1Pins4, readData);
  //cout << hex << "actual:        " << readData << endl;
  //cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //cout << hex << "expected:      " << perlyExpectData << endl;
  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( BasicInitialize_FX2 )
{
  printf ("\n--- Basic Initialize - FX2 pins ---\n");

  PinML Fx2Pins4        = "FourFx2Pins";
  IntM1D readData(Fx2Pins4.GetNumPins());
  IntM1D perlyExpectData(Fx2Pins4.GetNumPins(), 0x0);
  IntM dataAcrossSites;
  //cout << hex << readData << endl;

  VI.Initialize(Fx2Pins4);
  VI.Connect(Fx2Pins4, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Initialize(Fx2Pins4);
  evRead(PERLY, Fx2Pins4, readData);
  //cout << hex << "actual:        " << readData << endl;
  //cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //cout << hex << "expected:      " << perlyExpectData << endl;
  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( BasicInitialize_FXHV )
{
  printf ("\n--- Basic Initialize - FXHV pins ---\n");

  PinML FxhvPins4        = "FourFxhvPins";
  IntM1D readData(FxhvPins4.GetNumPins());
  IntM1D perlyExpectData(FxhvPins4.GetNumPins(), 0x0);
  IntM dataAcrossSites;
  //cout << hex << readData << endl;

  VI.Initialize(FxhvPins4);
  VI.Connect(FxhvPins4, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Initialize(FxhvPins4);
  evRead(PERLY, FxhvPins4, readData);
  //cout << hex << "actual:        " << readData << endl;
  //cout << hex << "masked actual: " << (readData & PERLY_DONT_CARE_BIT_MASK) << endl;
  //cout << hex << "expected:      " << perlyExpectData << endl;

  CHECK((readData & PERLY_DONT_CARE_BIT_MASK) == perlyExpectData);
}

TEST( Initialize_FX1_FX2_FXHV )
{
    printf ("\n--- Initialize - FX1, FX2, and FXHV pins ---\n");

    const int numTests = 7;
    PinML Fx1Fx2Pins8  = "EightFx1Fx2Pins";
    PinML Fx1FxhvPins8 = "EightFx1FxhvPins";
    PinML Fx2FxhvPins8 = "EightFx2FxhvPins";
    PinML FxPins12     = "TwelveFxPins";
    IntM1D Fx1Fx2ReadData(Fx1Fx2Pins8.GetNumPins());
    IntM1D Fx1Fx2PerlyExpectData(Fx1Fx2Pins8.GetNumPins(), 0x0);
    IntM1D Fx1FxhvReadData(Fx1FxhvPins8.GetNumPins());
    IntM1D Fx1FxhvPerlyExpectData(Fx1FxhvPins8.GetNumPins(), 0x0);
    IntM1D Fx2FxhvReadData(Fx2FxhvPins8.GetNumPins());
    IntM1D Fx2FxhvPerlyExpectData(Fx2FxhvPins8.GetNumPins(), 0x0);
    IntM1D FxReadData(FxPins12.GetNumPins());
    IntM1D FxPerlyExpectData(FxPins12.GetNumPins(), 0x0);
    IntM dataAcrossSites;

    VI.Initialize(Fx1Fx2Pins8);
    VI.Connect(Fx1Fx2Pins8, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Initialize(Fx1Fx2Pins8);
    evRead(PERLY, Fx1Fx2Pins8, Fx1Fx2ReadData);
    //cout << hex << "actual:        " << Fx1Fx2ReadData << endl;
    //cout << hex << "masked actual: " << (Fx1Fx2ReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
    //cout << hex << "expected:      " << Fx1Fx2PerlyExpectData << endl;
    CHECK((Fx1Fx2ReadData & PERLY_DONT_CARE_BIT_MASK) == Fx1Fx2PerlyExpectData);

    VI.Initialize(Fx1FxhvPins8);
    VI.Connect(Fx1FxhvPins8, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Initialize(Fx1FxhvPins8);
    evRead(PERLY, Fx1FxhvPins8, Fx1FxhvReadData);
    //cout << hex << "actual:        " << Fx1FxhvReadData << endl;
    //cout << hex << "masked actual: " << (Fx1FxhvReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
    //cout << hex << "expected:      " << Fx1FxhvPerlyExpectData << endl;
    CHECK((Fx1FxhvReadData & PERLY_DONT_CARE_BIT_MASK) == Fx1FxhvPerlyExpectData);

    VI.Initialize(Fx2FxhvPins8);
    VI.Connect(Fx2FxhvPins8, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Initialize(Fx2FxhvPins8);
    evRead(PERLY, Fx2FxhvPins8, Fx2FxhvReadData);
    //cout << hex << "actual:        " << Fx2FxhvReadData << endl;
    //cout << hex << "masked actual: " << (Fx2FxhvReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
    //cout << hex << "expected:      " << Fx2FxhvPerlyExpectData << endl;
    CHECK((Fx2FxhvReadData & PERLY_DONT_CARE_BIT_MASK) == Fx2FxhvPerlyExpectData);

    VI.Initialize(FxPins12);
    VI.Connect(FxPins12, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Initialize(FxPins12);
    evRead(PERLY, FxPins12, FxReadData);
    //cout << hex << "actual:        " << FxReadData << endl;
    //cout << hex << "masked actual: " << (FxReadData & PERLY_DONT_CARE_BIT_MASK) << endl;
    //cout << hex << "expected:      " << FxPerlyExpectData << endl;
    CHECK((FxReadData & PERLY_DONT_CARE_BIT_MASK) == FxPerlyExpectData);
}
