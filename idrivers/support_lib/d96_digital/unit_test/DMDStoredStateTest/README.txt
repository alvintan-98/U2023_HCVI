TestName: DMD_StoredStateHUT
Purpose: Tests the internal APIs for creating, recording, and replaying stored states.  These are
         implemented in the files DMD_DigCaptMemMgr.cpp, DMD_TimingStoredState.cpp, and
         DMD_StoredState.cpp

List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. DMD_StoredStateHUT

   Owner: Bob Turner
   Created: Nov 10, 2009

History:
Date:             Name            Description of change
====================================================================
06/27/2010        bturner         Created
06/21/2013        cjones          Updated for UDIG, fixed to enable multiple runs with no errors.
12/06/2013        bturner         Added more negative tests and changed some negative tests which aren't supposed to fail anymore.
Apr 14, 2015      KG              Updated .una file to use Standard cal

	Supported Testers: D10
	Required Hardware: One DPIN96 in slot 0.  Site 1: pins 0-31.  Site 2: pins 32-63.
	Required Load Board: None

APIs Tested:
    DigCaptMemMgr:
        allocate()
        deallocate()
        getNextAvailAddr()
        getAllocSize()
        getFreeSize()

    TimingStoreState:
        openRecording()
        markTimeSetUsed()
        markFormatSetUsed()
        closeRecording()
        restore()

    StoredState:
        createStoredState()
        deleteStoredState()
        openStoredState()
        closeCurrentStoredState()
        executeStoredState()
        getNumStoredStateRecords()
        getStoredStateRecordValue()
