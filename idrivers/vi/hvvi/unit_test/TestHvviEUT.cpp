//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestHvviEUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "IDrivers.h"
#include <unit_test/LtxEutMacros.h>
#include "UTLDriverManager.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iostream>
#include "TestProg.hxx"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {

  printf ("\n--executing PostSetup-----\n");

  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
/*
  std::string const &systemType(LTXC::Core::TesterBusIf().getSystemTypeName());
  
  std::cout << "System type: " << systemType << std::endl;
  std::cout << "Tester type: " << testerType << std::endl;
*/

  std::string adpName;
  if (testerType.empty()) {                    // No tester type found (when no user_config)
    std::cout << "Empty tester type: " << testerType << std::endl;
    return false;
  }

  if (!testerType.compare("PHX")) {            // PHX tester
    adpName.assign("my_lb_phx");
  } else if (!testerType.compare("Xseries")) { // Xseries tester
    adpName.assign("my_lb_xs");
  } else {
    std::cout << "Unknown tester type: " << testerType << std::endl;
    return false;
  }
  
  BaseSymbol *lbrdSym(TR_FindSymbol(adpName.c_str(), EV_LOADBOARD));
  
  if (lbrdSym) {
    std::cout << "Selecting Loadboard: "<< adpName << std::endl;
    EV_CURTP->SetActiveLoadboard(lbrdSym);
    return true;
  } else {
    std::cout << "Cannot find LoadBoard: " << adpName << std::endl;
    return false;
  }
}


LOAD_OBJECT_RUN_UTSO_WITH_POST_SETUP("TestHvviEUTLIB.utso", "TestHvvi.uno", PostSetup);

