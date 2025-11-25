List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. GXBurstTestHUT.ut

   Purpose: Tests the UTL API driver implementations for GX that are listed in the Burst, Fail Log,
            Flags, Condition Loop, Keep Alive, Non Contigious looop sections of the Digital Syntax Reference.
            These are implemented in the files type_gx_digital_burst.cpp, gx_digital_fail_log.cpp, and gx_digital_flags.cpp.

   Owner:   Denise Nguyen 
   Created: June 18, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   06-18-2014   DN      Initial release.
   11-25-2014   KG      Added GX_DUT_Safe_Mode test.
   04-14-2015   KG      Updated .una file to use Standard cal
   07-26-2015   DN      Add negative test: Error generate when user try to start a pattern when sequencer is running
   07-27-2015   DN      Add negative test for base on firmware restrictions
   10-23-2015   DN      SPR159666 Add test case to verify SOF and Stop Idle on last vector of the burst
   11-18-2015   TDL     SPR160389 Add test for GetPatternPinInfo and GetPatternInfo with STOP_FAIL, STOP_IDLE, and STOP_KA.
   01-21-2016   Niraj   Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   06-27-2016   TDL     SPR162312 Add TEST(GXPatternBurstAbortUponTimeoutTest)
   01-24-2017   Niraj   Added TEST(JSRPat_SPR166073) for adding validation for STGPAT 1.4.95 release.
   12-02-2016   TDL     SPR160658 Add TEST(GXSetJSRIAddressExtValidation)

   Supported Tester Model:   DiamondX with GX instruments

   Required HW:              Single GX1 instrument
                                                 
   Required Load Board Name: Stinger Odd/Even Loopback Adapter

   Associated Adapter Board: 

   Simulation Supported:     Yes, but not all features can be tested in simulation because some tests rely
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
            DIGITAL.GetJSRIAddress();
            DIGITAL.GetNumPatternInfoRecs();
            DIGITAL.GetPatternInfo();
            DIGITAL.GetPatternPinInfo();
            DIGITAL.ReadCounter();
            DIGITAL.ReadFlag();
            DIGITAL.ReadPatternStatus();
            DIGITAL.SetActiveKeepAlivePattern();
            DIGITAL.SetFlag();
            DIGITAL.SetJSRIAddress();
            DIGITAL.SetTimeout();
            DIGITAL.StartPattern();
            DIGITAL.TestPattern();
            DIGITAL.WaitForFlag();
            DIGITAL.WaitForPattern();
            DIGITAL.WaitForPatternResult();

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

   Instructions: Execute GXBurstTestHUT.ut from command line.
                 - Error message "sequencer is in busy state, ..." will be expected.
                 Two new error message should be reported per test execution:
                 - one for JUMP/JSR cache error: too many JSR instrs allowed
                 - one for LOOPx/ENDLOOPX: too many nested loop instructions

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
