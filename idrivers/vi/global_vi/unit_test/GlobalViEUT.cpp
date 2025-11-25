//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestGlobalViEUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"
#include <unit_test/LtxEutMacros.h>
#include "TestProg.hxx"
#include "dev/UTLPropertyManager.h"

//#include "/vobs/idrivers/support_lib/include/xs_ppmu.h"

#include <unit_test/LtxUtso.h>


//#include "rtls_stubs.h"

//namespace {
//  std::string const DRIVERS[] = {"global_vi", ""};
//}

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  printf ("\n--executing PreSetup---\n");

  SharedMemory::lock shmLock;
  //extern void init_tpa_globals (int, int);
  //extern void system_reset(int, const char*, unsigned32, boolean );
  //init_tpa_globals (0, (tr_sp != NULL) ? tr_sp -> tcid : 33);

  return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void)
{
  {
	SharedMemory::lock shmLock;
	BaseSymbol * tmpSymbol;
	EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));

  } // release shared memory
   
  return true; //don't actually know if the adapterboard switch was successful
}

TEST( notMuch )
{
  //XS_PPMU_TIMER *tmpTime = new XS_PPMU_TIMER(); 
  PinML Fx1Pins4	= "FourFx1Pins";
  //FloatM forceValue;
  //forceValue = "1V";
 
  //VI.ForceV(Fx1Pins4, forceValue);
  printf ("\n--- Running Not Much ---\n"); 
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GlobalViLIB.utso", "GlobalViEUT.uno", PreSetup, PostSetup);
//LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("GlobalViLIB.utso", "GlobalViEUT.uno", PreSetup);

