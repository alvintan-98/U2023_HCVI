#include "IDrivers.h"

// unison includes
#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"
#include <mtplib/mtp_client.hxx>

namespace {
  std::string const DRIVERS[] = {"system_x", "xs_digital", "fx2_digital", ""};
}

bool PreSetup(void)
{
  using_sim = true;//!UTL_DMDIsDiamondTester(); // sim or real DMD tester
    
  return true;
}

bool PostSetup(void)
{
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("FX2Md32chTestLIB.utso", "FX2Md32chTestEUT.uno", PreSetup);
