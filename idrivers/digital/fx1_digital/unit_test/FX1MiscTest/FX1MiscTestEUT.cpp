#include "IDrivers.h"

// unison includes
#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"
#include <mtplib/mtp_client.hxx>

namespace {
  std::string const DRIVERS[] = {"system_x", "global_xs_digital", "fx1_digital", ""};
}


bool PreSetup(void)
{
  using_sim = true;//!UTL_DMDIsDiamondTester(); // sim or real DMD tester
    
 /*   // unison managers
    UTL_DRIVER_MANAGER		*pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_RESOURCE_MANAGER	*pRM = UTL_RESOURCE_MANAGER::instance();

    pDM->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
    pDM->LoadDrivers( UTL_DRIVER_TYPE_PHYSICAL );

    pDM->Initialize();
    
    InitializeXTester();
    
*/
  return true;
}

bool PostSetup(void)
{
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("FX1MiscTestLIB.utso", "FX1MiscTestEUT.uno", PreSetup);
