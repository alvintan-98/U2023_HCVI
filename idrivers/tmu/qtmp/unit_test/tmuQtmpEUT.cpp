#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "UTLDriverManager.h"
#include "testerbus/manager/TesterBusIf.h"

/*
void setInstrument() {
}
*/
//extern bool using_sim;
/*
static BOOL InitializeXTester ()
{   // Determine if tester present, setup CX level simulator when no tester.
    int cage;
    int slot;

    InitializeConfiguration ();

    if (StiIDriver::OemTesterPresent())
    {   // Use tester hardware.
        StiIDriver::SetInstrumentConfig(GetIDriverTesterConfig());
        StiIDriver::SetEmulating (FALSE);
    using_sim = false;
    }
    else
    {   // Simulating
        StiInstrumentConfig* config = GetIDriverUserConfig();
        for (cage = 0 ; cage < 3 ; cage++)
        {
            config->MakeTHBoard (cage * 32,     TH_SLOT_SBB);
            config->MakeTHBoard (cage * 32 + 1, TH_SLOT_SSBA);
        }
        for (cage = 0 ; cage < 3 ; cage++)
            for (slot = 2 ; slot < 22 ; slot++)
                config->MakeTHBoard (cage * 32 + slot, TH_SLOT_PECFX);
        StiIDriver::SetInstrumentConfig(config);
        StiIDriver::SetEmulating (TRUE);
    using_sim = true;
    }
    return (TRUE);

//    LoadAndInitializeTestProgram();

}
*/

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  printf ("      Entering PreSetup\n");
  //InitializeXTester();
#if 0
    // unison managers
    UTL_DRIVER_MANAGER    *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_RESOURCE_MANAGER  *pRM = UTL_RESOURCE_MANAGER::instance();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );

  //  these are the only physical drivers we need
  //
  pDM->LoadDriver( "xs_digital" );
  if ( pDM->GetDriver( "xs_digital" ) == NULL )
  {
    printf( "\n    Driver xs_digital failed to load\n" );
  }

  pDM->LoadDriver( "fx1_ppmu" );
  if ( pDM->GetDriver( "fx1_ppmu" ) == NULL )
  {
    printf( "\n    Driver fx1_ppmu failed to load\n" );
    return false;
  }

    pDM->Initialize();
#endif

    printf ("            Exiting PreSetup\n");
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {

  printf ("\n--executing PostSetup-----\n");
  
  std::string const &systemType(LTXC::Core::TesterBusIf().getSystemTypeName());
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

  std::string adpName;
/*
  std::cout << "System type: " << systemType << std::endl;
  std::cout << "Tester type: " << testerType << std::endl;
*/
  if (testerType.empty())                      // No tester type found (when no user_config)
    return false;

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


LOAD_OBJECT_RUN_UTSO_WITH_POST_SETUP("tmuQtmpEUTLIB.utso", "tmuQtmpEUT.uno", PostSetup);
