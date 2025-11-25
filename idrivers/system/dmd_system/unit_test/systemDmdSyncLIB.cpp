////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      systemDmdSyncLIB.cpp
//
// Description:
//      EUT for testing Diamond SyncSupport operations.
//
////////////////////////////////////////////////////////////////////////////////


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>


#include <unit_test/LtxUtso.h>
// ***************************************************************************** 

TEST(SyncSupport)
{
  std::cout << "Start of DMD SyncSupport EUT tests" << std::endl;

  try {

      // check successful SyncTable sync line allocation
      {
      UnitTestSetupObjects setupObjects("SyncTable1"); 
      CHECK_EQUAL(true, setupObjects.Valid());

      // check assigned sync lines
      IntM1D Lines(2);
      PinML Sync1Pins("P00");
      PinML Sync2Pins("P01");
      CHECK_EQUAL (UTL_GetSyncRefSourceLine("Sync1", Sync1Pins, Lines), true);
      CHECK_EQUAL (Lines[0][SITE_1], 1);
      CHECK_EQUAL (Lines[0][SITE_2], 2);
      CHECK_EQUAL (UTL_GetSyncRefSourceLine("Sync2", Sync2Pins, Lines), true);
      CHECK_EQUAL (Lines[0][SITE_1], 4);
      CHECK_EQUAL (Lines[0][SITE_2], 5);

      // check invalid sync lines
      CHECK_EQUAL (UTL_GetSyncRefSourceLine("Sync1", Sync2Pins, Lines), false);
      CHECK_EQUAL (UTL_GetSyncRefSourceLine("Sync2", Sync1Pins, Lines), false);
      }

      //
      // Check failing sync table setups
      //
      { UnitTestSetupObjects setupObjects("Err_SyncTable2"); CHECK_EQUAL(false, setupObjects.Valid()); }
      { UnitTestSetupObjects setupObjects("Err_SyncTable3"); CHECK_EQUAL(false, setupObjects.Valid()); }
      { UnitTestSetupObjects setupObjects("Err_SyncTable4"); CHECK_EQUAL(false, setupObjects.Valid()); }
      { UnitTestSetupObjects setupObjects("Err_SyncTable5"); CHECK_EQUAL(false, setupObjects.Valid()); }
      // Passes due to noconnect sync type
      { UnitTestSetupObjects setupObjects("Err_SyncTable2NC"); CHECK_EQUAL(true, setupObjects.Valid()); }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

  std::cout << "End of DMD SyncSupport EUT tests" << std::endl;
}
