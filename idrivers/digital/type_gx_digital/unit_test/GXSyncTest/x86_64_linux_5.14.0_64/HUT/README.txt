List each HUT and AUT in this directory separately in this file:

HUT's
-----
GXSyncTest1SiteHUT.ut

   Purpose: Tests the UTL API driver implementations for GX on DMDx (using 1 site)
   that are listed in the Sync section of the Digital Syntax Reference.

   Owner: Anatoly Yurtsev
   Created: June 18, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   June 18, 2014  AY
   June 23, 2014  AY    added notes   
   Sep  08, 2014  AY    edit notes
   Oct  28, 2014  AY    tests updated, digMW is no longer required
   May  20, 2015  AY    enabling previously failed  test.  
   Jul  21, 2015  AY    tests updated. Tests use CmpPath = DIGITAL_CMP_VOH and EdgeType = EDGE_FALLING  
   Jan  26, 2016  Niraj Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   Nov  08, 2017  TDL   Changed Required Load Board to ODD_EVEN_Fixture (650-6437)
                        Re-enabled GXSystemCheckTest

   Supported Tester Model: DMDx

        Required HW: One GX instruments in any slot.
		    

        Required Load Board Name: ODD_EVEN_Fixture (650-6437)
        Associated Adapter Board: 
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL SYNC:
            DIGITAL.ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
                Only TriggerMode DIGITAL_TRIGGER_PULSE is legal on GX1 and is tested.
            DIGITAL.DisconnectSyncRefs()
            DIGITAL.DisconnectSyncRef(SyncRef)
            DIGITAL.ConnectSyncRefs(Burst)
            DIGITAL.ConnectSyncRefs(Pattern)
        
        
   Instructions: Execute GXTestSync1SiteHUT.ut from command line and verify no error messages.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
   
GXSyncTestMultiSiteHUT.ut

   Purpose: Tests the UTL API driver implementations for GX on DMDx (using 2 or more sites)
   that are listed in the Sync section of the Digital Syntax Reference.

   Owner: Anatoly Yurtsev
   Created: June 18, 2014 

   History:
   Date:        Name    Description of change                   
   ================================================
   June 18, 2014  AY    Initial release
   June 23, 2014  AY    added notes
   Oct  28, 2014  AY    tests updated, digMW is no longer required
   Jan  5,  2016  AY    SPR160661. Test modification.  DSP send is now used generate trigger events on shared pins. 
   Jan  26, 2016  Niraj Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   Nov  08, 2017  TDL   Changed Required Load Board to ODD_EVEN_Fixture (650-6437)
                        Re-enabled GXSystemCheckTest
        
   Supported Tester Model: DMDx

        Required HW: One GX instruments in any slot.
		 
        Required Load Board Name: ODD_EVEN_Fixture (650-6437)
        Associated Adapter Board: 
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL SYNC:
            DIGITAL.ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
                Only CmpPath DIGITAL_CMP_VOH is tested.
                Only EdgeType EDGE_RAISING is tested.
                Only TriggerMode DIGITAL_TRIGGER_PULSE is tested.
            DIGITAL.DisconnectSyncRefs()
            DIGITAL.DisconnectSyncRef(SyncRef)
            DIGITAL.ConnectSyncRefs(Burst)

   Instructions: Execute GXSyncTestMultiSiteHUT.ut from command line and verify no error messages.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.

Notes:  
        DIGITAL.GetSyncRefs and  DIGITAL.GetSyncRefPinInfo are handled by generic driver.
        These calls are tested in other HUT's.

