MP1066ModeTestHUT.ut

   Purpose: Almost all other MP Digital HUTs test in the 800 Mbit mode of the hardare. This HUT is intended to functionally
            test the 1066 Mbit mode of the hardware. In that it contains tests for aspects of the 1066 Mbit mode that
            are unique or different from the 800 Mbit mode. Most of those tests are pattern execution capability which
            are affected by the changes in the memory locations. The other tests validate the ability to run to full
            frequency. Negative tests are contained in the SUTs.

   Owner:   Tom Lamson
   Created: 3-19-2015

   History:
   Date:        Name    Description of change                   
   ================================================
   03-27-2015   MED     Initial release.
   11-03-2015   HFZ     Removed work-around for 157962 from the LIB.cpp file
                        Released the unit-test to SQA
   11-18-2015   TL      Add tests for STOP_FAIL and STOP_IDLE GetPatternInfo and GetPatternPinInfo.
   01-16-2016   HFZ     Added operator variables to control the frequency shmoo range.

   Supported Tester Model: DMDx

        Required HW: Two MP1's in any slot
                                                 
        Required Load Board Name:   Tornado Loopback Adapter 912-1575-00
        Associated Adapter Board:   AdapterBoard_MP1_slot0_slot1
        Simulation Supported:       Yes, but not all features can be tested in simulation because some tests rely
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

        PERIOD
            DIGITAL.TestPattern()

        CAPTURE:
            DIGITAL.TestPattern()
            DIGITAL.DefineParallelCapture()
            DIGITAL.StartCapture()
            DIGITAL.WaitForCapture()
            DIGITAL.ReadCaptureWordCount()
            DIGITAL.ReadCapture()

   Instructions: Execute MP1066ModeTestHUT.ut from command line.


