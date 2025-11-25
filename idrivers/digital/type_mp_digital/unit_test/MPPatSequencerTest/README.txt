MPPatSequencerTestHUT.ut

   Purpose: Tests the MP1 Pattern Sequencer using single pattern bursts, multi-pattern bursts, jumps,
            loops, and keep-alive.  Tests are verifying the correct number of cycles executed and the
            correct sequence of addresses executed.

   Owner:   Tom Lamson
   Created: 1-13-2014

   History:
   Date:        Name            Description of change                   
   ================================================
   1/13/14      BTurner         Initial release.
   06/06/2014   TDL             Updated Required HW, Adapter Board, and APIs used.
   10/29/2014   TL              Update patterns to meet minimum vector requirement per SPR153046.
   11/09/2014   TL              Replace SetupEntryObject with UnitTestSetupObjects.
   Apr 14, 2015 KG              Updated .una file to use Standard cal

   Supported Tester Model: DiamondX with MP1 instrument

        Required HW: One MP1 in any slot.
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: AdapterBoard_MP1_slot0
        Simulation Supported: Yes, but not all checks are applied in simulation.

    APIs used, but not thoroughly tested:  (the focus is on sequencer testing, not API testing)

            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.Connect();
            DIGITAL.GetPatternInfo();
            DIGITAL.SetActiveKeepAlivePattern();
            DIGITAL.SetCompareMode();
            DIGITAL.SetTimeout();
            DIGITAL.TestPattern();

   Instructions: Execute MPPatSequencerTestHUT.ut from command line.
