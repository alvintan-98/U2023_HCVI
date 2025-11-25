HUT's
-----
GXLoadSyncRefTestHUT.ut

  Purpose: Test the SyncRef loading software in the GX physical drivers. This test
           loads a pattern which contains SyncRefs on 2 vectors. It then clears
           the pattern memory and makes mofications to the pattern (change rpt value,
           remove SyncRef from a vector, add SyncRef to vector(s), move SyncRef
           from one vector to another, etc.). After each modification the pattern
           is executed and contents of the pattern memory are compared against
           a gold file which contains the expected memory dump for that change.
           The test will fail if the pattern memory does not contain the
           expected contents.
 
           
  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
   May  6, 2015     GLT             Updated the purpose, supported tester and required HW.
   May  5, 2015     GLT             Modified to make the HUT multi-site.
   Apr 30, 2015     GLT             Modified to use SysTrig and to check incrmental edits of the syncrefs.
   Apr 14, 2015     KG              Updated .una file to use Standard cal
   Jan 26  2015     GLT             Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   June 20, 2014    Jennifer Luo    Initial release

  
    Supported Tester Model: DMDx.

    Required HW: one GX board in any slot.

    Required Load Board Name: None.
    Associated Adapter Board: AdapterBoardSync
    Simulation Supported: No.

  APIs Tested:
  
    DIGITAL.SetTimeout
    DIGITAL.ConnectSyncRefs()
    DIGITAL.Connect
    DIGITAL.SetDriveState()
    DIGITAL.DisconnectSyncRefs()
    SYS.ClearTrigger()
    SYS.ReadTriggerState()
    SYS.ConnectSyncRef()
    SYS.DisconnectSyncRef()
  
  Instructions: Execute GXLoadSyncRefTestHUT.ut from command line.



