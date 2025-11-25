MPBurstTestHUT.ut

   Purpose: Tests the UTL API driver implementations for MP1 that are listed in the Burst, Fail Log,
            Flags, Condition Loop, Keep Alive, Non Contigious loop sections of the Digital Syntax Reference.
            These are implemented in the files mp_digital_burst.cpp, mp_digital_fail_log.cpp, and mp_digital_flags.cpp.

   Owner:   Tom Lamson
   Created: 9-9-2013

   History:
   Date:        Name    Description of change                   
   ================================================
   09-09-2013   TWP     Initial release.
   06-13-2014   TL      Updated Owner, Required HW, and Adapter Board.
   08-20-2014   TL      Bypassed some tests due to SPR154659 and SPR154784.
                        Revised patternInfo.Mode to be dependent on datalog setting.
                        Added TEST(PHXTestBurstStopOnFail)
                        Fixed bug in SetupEntryObject that would casue 2nd executions to fail with the added tests
   10-13-2014   TL      Revised the incorrect expected results for DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER) 
   10-29-2014   TL      Update patterns to meet minimum vector requirement per SPR153046.
   11-09-2014   TL      Replace SetupEntryObject with UnitTestSetupObjects.
   11-18-2014   TL      Change Required HW from one MP1 to 2.
                        Disable additional StopOnFail tests due to SPR154659.
                        Fixed a bug in TEST(PHXTestWalkingFail) for DigitalPatternPinStruct test.
                        Add disabled test for TC_OFF and TC_ON.
   11-21-2014   TL      Added TEST(PHXTestCompareMode).
   11-25-2014   KG      added MP_DUT_Safe_Mode test.
   12-23-2014   TL      Enable test for TC_OFF and TC_ON.
   04-09-2015   TL      Add calls to DIGITAL.ReadPatternStatus() after starting bursts in CPU loop
                        to verify that it returns DIGITAL_PATTERN_RUNNING.
   04-13-2015   HFZ     Enabled the decimation/replication tests for:
                        - cycle count & inhibit cycle count
                        - pattern bursts
                        - keep-alive
                        - datalog
                        - ignore count
                        This change requires XPAT >= 1.6.17 and MPAT >= 1.6.70
   04-14-2015   TL      Pat3.uno (used in multiple tests) add 3 inhibited vectors between failing vectors to validate 
                        firmware handling of <TC_OFF> <TC_ON> microinstructions.
                        Update expected results for Pat3.uno change for these tests:
                        - TEST(PHXTestFlags)
                        - TEST(PHXTestDataLog)
                        - TEST(PHXTestNonContiguousBurstWithKeepAlive_NoShortSegments)
                        - TEST(PHXTestNonContiguousBurstWithKeepAlive_ShortSegments)
                        Removed leftover code for deprecated Stop On Fail tests.
   04-22-2015   HFZ     Added explicit MinorId setting to the DLOP.Value(...) API. Doing so does not cause a 
                        large summary output upon unloading of the HUT program
   04-28-2015   HFZ     Corrected the test for AbortPattern. Previsously this test would run a "long" pattern
                        and expect the AbortPattern call to shut the pattern down before it ended. That approach
                        causes time sensitivity issues and started to fail in case the first site is disabled.
                        The updated AbortPattern test uses a infinite pattern based on flags. Another AbortPattern
                        test was added using a CPU flag to cause the infinite burst.
   04-29-2015   HFZ     Updated the KA Test using DLOG.Value vs. CHECK_CLOSE
   07-22-2015   TL      Add TEST(PHXTestJMP) to validate SOT and Jump Table.
   07-24-2015   TL      Add test to verify that an error occurs when trying to start a pattern burst
                        while one is already running.
   10-28-2015   TL      Add test for KA pattern with max number of vectors (255).
                        Add test for KA pattern with LOOPA/ENDLOOPA microinstructions.
                        Add test for Stop_Fail micro instruction on last vector.
   11-18-2015   TL      Add tests for STOP_FAIL and STOP_IDLE GetPatternInfo and GetPatternPinInfo.
   05-17-2016   TL      Add test to verify that an error occurs when DIGITAL.SetActiveKeepAlivePattern 
                        is called for a different keep alive pattern while the pattern is running in keep-alive mode.
   06-28-2016   TL      Add TEST(MPPatternBurstAbortUponTimeoutTest)

   Supported Tester Model: DMDx

        Required HW: Two MP1's in any slot
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: AdapterBoard_MP1_slot0_slot1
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
            DIGITAL.AbortPattern();
            DIGITAL.CaptureAllCycles();
            DIGITAL.CaptureFailCycles();
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.Connect();
            DIGITAL.ExecutePattern();
            DIGITAL.GetActiveKeepAlivePattern();
            DIGITAL.GetNumPatternInfoRecs();
            DIGITAL.GetPatternInfo();
            DIGITAL.GetPatternPinInfo();
            DIGITAL.ReadCounter();
            DIGITAL.ReadFlag();
            DIGITAL.ReadPatternStatus();
            DIGITAL.SetActiveKeepAlivePattern();
            DIGITAL.SetFlag();
            DIGITAL.SetTimeout();
            DIGITAL.StartPattern();
            DIGITAL.TestPattern();
            DIGITAL.WaitForFlag();
            DIGITAL.WaitForPattern();
            DIGITAL.WaitForPatternResult();

            The following are not applicable on MP and are not supported:
                DIGITAL.SetJSRIAddress()
                DIGITAL.GetJSRIAddress()

        DIGITAL FAIL LOG:

                DIGITAL.CaptureFailCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxFailCycles)
                DIGITAL.CaptureAllCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxCycles)


        DIGITAL FLAGS AND COUNTERS:

                DIGITAL.SetFlag(Flag, Value) 
                DIGITAL.ReadFlag(Flag)
                DIGITAL.ReadFlag(Pins, Flag)
                DIGITAL.WaitForFlag(Flag, Value)
                DIGITAL.ReadCounter(Counter, SimValue)
                DIGITAL.ReadCounter(Pins, Counter, SimValue)


        DATALOGGING:

            DIGITAL.TestPattern(StringS Name, DigitalBurstModes Modes, BoolS EnableDlog, TMResultM SimResult)
                where Modes tested are DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS, and DIGITAL_COLLECT_ALL_PINS


   Instructions: Execute MPBurstTestHUT.ut from command line.


