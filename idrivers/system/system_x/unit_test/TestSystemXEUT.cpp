// testscape includes - must come before unison includes
#include "IDrivers.h"

// unison includes
#include <unit_test/LtxEutMacros.h>
#include <mtplib/mtp_client.hxx>
#include "TestProg.hxx"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
//#include "SystemInit.cpp"


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void) {
    // environment
    //setenv( "LTX_TESTER", "ffuentes_mynew_mx_sim", 1 );
    //setenv( "LTX_IDRIVER_PATH", "/vobs/source/lib/Linux-i686-dbg/idrivers", 1 );

//    MTP_Client::SetSessionType(EVX_UNISON_SESSION_TYPE);
    // unison managers
//    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
//    UTL_RESOURCE_MANAGER* UTLResourceManager = UTL_RESOURCE_MANAGER::instance();
//    UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_GENERIC_APPS);
//    UTLDriverManager->LoadDrivers(UTL_DRIVER_TYPE_PHYSICAL);
//    UTLDriverManager->Initialize();

    //	InitializeXTester();

    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {
  { // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
  
    LTXC::Core::TesterBus::InstrumentTable &iTbl = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
    if (iTbl.getInstrument(1) -> getName() == "STEPBUSIII")
      EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_sb3", EV_LOADBOARD));
    else
      EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb_sb2", EV_LOADBOARD));
  } // release semaphore
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestSystemXLibEUT.utso", "TestSystemX.uno", PreSetup, PostSetup);


