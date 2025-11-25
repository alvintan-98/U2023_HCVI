MPD96MultiTimeDomainTestHUT.ut

   Purpose: Tests Unison Multiple Time Domain burst execution using one D96 domain and one MP1 domain.
            Patterns use no micro-instructions, but domains are designed to end at the same time boundary.
            Tests both passing and failing bursts, plus IgnoreCount and StopOnCount features.

   Owner:   Tom Lamson
   Created: 3-19-2014

   History:
   Date:        Name            Description of change                   
   ================================================
   3-19-2014    Bob Turner      Initial release.
   06-13-2014   TL              Updated Owner, Adapter Board, APIs Tested.
   07-08-2014   Kui Gong        Added a DSP capture test on D96 instrument.
   09-11-2014   TL              Updates notes that datalog should not be enabled.
   09-29-2014   TL              Fix bug in SetupEntryObject for case EV_PAT_SETUP that caused second execution to fail.
   11-09-2014   TL              Replace SetupEntryObject with UnitTestSetupObjects.
   Apr 14, 2015 KG      Updated .una file to use Standard cal

   Supported Tester Model: DMDx

        Required HW: One MP1 in any slot.  One D96 in any slot.
                                                 
        Required Load Board Name: MP1 Loopback Adapter and D96 Odd-Even Loopback Adapter.
        Associated Adapter Board: AdapterBoard_MP1_slot0
        Simulation Supported: Yes, but must features can be tested in simulation because they rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

        APIs Tested:

        DIGITAL.CaptureAllDomainCycles()
        DIGITAL.CaptureDomainFailCycles()
        DIGITAL.GetNumPatternInfoRecs()
        DIGITAL.GetPatternInfo()
        DIGITAL.GetPatternPinInfo()
        DIGITAL.TestPattern(Burst)
        DIGITAL.TestPattern(Pattern)

   Instructions: Execute MPD96MultiTimeDomainTestHUT.ut from command line.
   Note: This HUT tests aspects of the datalog system and will fail if datalog is enabled when run from optool.
