List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. PHXBurstTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the Burst, Fail Log,
            and Flags sections of the Digital Syntax Reference.  These are implemented in the files
            dmd_digital_burst.cpp, dmd_digital_fail_log.cpp, and dmd_digital_flags.cpp.

   Owner: Tom Lamson
   Created: Nov 10, 2009

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar 16  2020 GLT     Added test to check the IC_SCOP_TP1 value which is set based on local_options.cfg/options.cfg.
   Dec 22, 2015 TL      Updated test to pass with Datalog "On" and "Fails Only".
                        Removed entries for other HUTs: PHXScanTestHUT, PHXTestSyncHUT, 
                        digitalPhxPeriodHUT, PHXTestDSPHUT, PHXTestSearchHUT, and PHXMiscTestHUT
                        since those tests now have their own README.txt files or are obsolete.
                        Updated Required HW to "One DPIN96 in any slot"
                        Updated Adapter Board to "AdapterBoard_2S_Slot0"
                        Removed references to 16M boards since they are on supported on DMDx.
                        Removed obsolete references to disabled tests.
                        Removed references to deprecated tests.
                        Updated Instructions to refer to the correct ut name.
   Dec 18, 2015 TL      Add TEST(PHXTestStopInfo) for SPR160274
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Nov 05, 2014 TL      Replaced SetupEntryObject with UnitTestSetupObjects.
                        Removed TEST(PHXStops). It has been failing because SetupEntryObject was being passed obsolete objects.
                        It appeared as a "pass" because the there was no CHECK on the results.
                        The test coverage intended for this test is provided on other tests.
   Apr 30, 2014 MED     Added Stop test for ERT 153182
   Jun 19, 2013 CJ      Update for UDIG platform, add more UDIG specific
                        test cases.
   May 22, 2012 TDC     Renamed test
   Mar 12, 2012 FDN     Added timeset negative tests
   Mar 05, 2012 FDN     Added zipper's row multi-wfts validation
   Feb 14, 2012 FDN     Added multi-site serialized match tests
   Jan 03, 2012 LRS     Added more scan tests and altered existing tests in PHXScanTestHUT.una
   Dec  1, 2011 LRS     Updated .err file to match new wording of warning messages.
   Aug 30, 2011 B.White   Re-submit test for SQA Approval.
   Jun 23, 2011 CJ	Added check for new BurstName member in
                        DigitalPatternInfoStruct
   Jun 30, 2011 B.White Add this test to the Phoenix HUT set.
   Feb 25, 2011 CJ	    Check datalog results are empty for ExecutePattern()
   Feb 04, 2011 LRS     SPR129384 requires that no pattern .uno files contain
                        the old enVision or enVisionObject header.  Provided a
                        Unison header in the .uno files so the compiler will not fail.
   Nov 22, 2010 HSUN    Correct the invalid COND/JMP instructions.
   Nov 09, 2010 JH	Change the Makefile to include the new location of the DMD include files.
   Nov 08, 2010 KG      Removed two loadSend error message tests in DSP HUT, because the error messages are 
                        different depending on if the test was run on a DPin96-16M or DPin96-32M board.
   Oct  7, 2010 CJ      Changed API Burst and Patter parameter type to StringS to conform with new API format
   Sep 27, 2010 BT	Added negative tests for violations of Parallel and Serial Capture constraints
   Sep 09, 2010 FDN	Added digital pin connection before PatternBurst.
   Jul 26, 2010 LRS     Turned off tests that use LOOP_CPU/ENDLOOP_CPU and RPT_CPU when running on 16M board.
   Jun 14, 2010 LRS     Changed flag syntax for LOOP_CPU/ENDLOOP_CPU and added RPT_CPU test.
   Jun 29, 2010 HSUN    Remove user API DIGITALSetMultisiteMode and DIGITALGetMultisiteMode
   Jun 01, 2010 LRS     Changed all references to FLAG_CONT to FLAG_CPU in DMDTestBurstLIB.cpp
   Apr 13, 2010 BT      Added descriptions of new datalogging API tests
   Mar 22, 2010 GLT     Modified to change name pattern source files (.evos to .uno)
   Feb 22, 2010 JFA     Accepted HUT - Made notes in this file and submitted an SPR with deficiencies
   Jan 28, 2010 HSUN    Changed the Read API syntax.
   Dec 16, 2009 BT      Revised to match the new API interfaces.  Added tests for datalogging.  Added tests
                        for IgnoreCount, VxTrigger, and StopOnFail.  Added tests for StartCycle on fail logging
                        APIs.  Added support for execution in simulation.  Limited tests for 32M features to
                        only run on a 32M instrument.
   Nov 10, 2009 BT      Initial release.

   Supported Tester Model: Diamondx with DPIN96-32M instruments

        Required HW: One DPIN96 in any slot.
        Required Load Board Name: None
        Associated Adapter Board: AdapterBoard_2S_Slot0
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL BURST CONTROL:
            DIGITAL.SetTimeout() // JFA: Not Tested (not sure how the API is actually tested)
            DIGITAL.SetMultisiteMode(Mode)
            DIGITAL.GetMultisiteMode()
            DIGITAL.StartPattern(StringS Name)
            DIGITAL.StartPattern(StringS Name, Modes) with IgnoreCount and EXEC_TO_END
            DIGITAL.ExecutePattern(StringS Name)
            DIGITAL.TestPattern(StringS Name, EnableDlog, SimResult) without datalog
            DIGITAL.TestPattern(StringS Name, Modes, EnableDlog, SimResult) with and without datalog
            DIGITAL.TestPattern(StringS Name, Modes, EnableDlog, SimResult) with IgnoreCount and EXEC_TO_END
            DIGITAL.TestPattern(StringS Name, Modes, EnableDlog, SimResult) with maxFails and DIGITAL_COLLECT_PATTERN
            DIGITAL.TestPattern(StringS Name, Modes, EnableDlog, SimResult) with maxFails and DIGITAL_COLLECT_PIN_FAILS
            DIGITAL.TestPattern(StringS Name, Modes, EnableDlog, SimResult) with maxFails and DIGITAL_COLLECT_ALL_FAILS
            DIGITAL.WaitForPattern()
            DIGITAL.WaitForPatternResult(SimResult)
            DIGITAL.AbortPattern()
            DIGITAL.ReadPatternStatus(status, SimValue)
            DIGITAL.ReadPatternStatus(status) // JFA: Incomplete (this form of the API is not tested)
            DIGITAL.GetNumPatternInfoRecs()
            DIGITAL.GetPatternInfo()
            DIGITAL.GetPatternPinInfo()

            The following are not applicable on Diamond and are not supported:
                DIGITAL.SetJSRIAddress(Label)
                DIGITAL.GetJSRIAddress()
                DIGITAL.SetActiveKeepAlivePattern(Pattern Pattrn)
                DIGITAL.GetActiveKeepAlivePattern()
                DIGITAL.ClearActiveKeepAlivePattern()

        DIGITAL FAIL LOG:

            DIGITAL.CaptureFailCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxFailCycles)
            DIGITAL.CaptureAllCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxCycles)

            The following are not applicable on Diamond and are not supported:
            // JFA: Not Tested (should have negative tests to be run as EUT's)
                DIGITAL.CaptureFailCycles(Pins, Pattrn, MaxExecs, PackMode, StartCycle, MaxFailCycles)
                DIGITAL.CaptureFailCycles(Pins, Pattrn, StartLabel, MaxExecs, PackMode, StartCycle, MaxFailCycles)
                DIGITAL.CaptureAllCycles(Pins, Pattrn, MaxExecs, PackMode, StartCycle, MaxCycles)
                DIGITAL.CaptureAllCycles(Pins, Pattrn, StartLabel, MaxExecs, PackMode, StartCycle, MaxCycles)


        DIGITAL FLAGS AND COUNTERS:

            DIGITAL.SetFlag(Flag, Value) //JFA: Incomplete (not called with DIGITAL_FLAG_CPU or DIGITAL_FLAG_F2)
            DIGITAL.ReadFlag(Flag)
            DIGITAL.ReadFlag(Pins, Flag)
            DIGITAL.WaitForFlag(Flag, Value)
            DIGITAL.ReadCounter(Counter, SimValue)
            DIGITAL.ReadCounter(Pins, Counter, SimValue)


        DATALOGGING:

            DIGITAL.TestPattern(StringS Name, DigitalBurstModes Modes, BoolS EnableDlog, TMResultM SimResult)
                where Modes tested are DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS, and DIGITAL_COLLECT_ALL_PINS


   Instructions: Execute PHXBurstTestHUT.ut from command line.
