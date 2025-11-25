List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
2. XSBurstTestHUT.ut

   Purpose: Tests the UTL API driver implementations for X-Series that are listed in the Burst section
   of the Digital Syntax Reference.  These are implemented in the file xs_digital_burst.cpp.

   Owner: Bob Turner
   Created: Mar 15, 2011

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar 15, 2011 BT      Initial release.
   Jun 22, 2011 BT      Fixed regression to datalog tests run in simulation
   July 2, 2011 HS      Add Flag/counter APIs test.
   Jul 14, 2011 FN      Added timeout tests.
   Aug  8, 2011 BT      Revised Keep-alive test to expect DIGITAL_PATTERN_KAP status
   Aug 18, 2011 HZ      Updated the pin termination in the PatternSetup objects to 
                        conform to pin-type changes made via SPR 136679
   AUG  31, 2001 GLT    Added test for TCI for SVM and evX2 patterns.
   Sep  1, 2011 BT      Added datalog tests to check number of records returned
                        on a passing burst for all three Collect modes.
   Sep 20, 2011 GLT     Add test to validate the vector offset returned for passing
                        datalogs for patterns that end in a STOP micro-instruction,
                        and patterns that run to the end. Also enabled checking
                        vector offsets for TCI patterns that end in STOP.
   May 22, 2012 TDC     Renamed test
   Feb 28, 2013 TDC     Added s50016_AllChannels (FXHS) AdapterBoard
   Mar 03, 2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Nov 24, 2015 HS      Denise created for UDIGX.
   Jan 22, 2016 MED     Datalog tests for STOP instructions added.
   Oct 04, 2016 TL      SPR163910 Update Test_6:9 Testing FailLog CaptureFailCycles 
                        DIGITAL_PACK_BY_CYCLE with failing DPM pattern with only EvenPinsActive
   Oct 23, 2018 DN      Add XSBurstTestMSHUT to verify SPR173099, multi site burst test
   Jan 14, 2021 MD      Added test coverage for SPR182520 to XSBurstTestMSHUT
   
   Supported Tester Model: X-Series with FX, FX2, FXHV, or FXHV digital instruments.
       Required HW: Atleast 1 FX1, FXHV, FXHS board or atleast 2 FX2 boards. Any combination.
       Required Load Board Name: FVLB2
       Associated Adapter Board: Determined at runtime based on installed instruments.
       Simulation Supported: Yes, but very limited coverage. The features tested require actual hardware
       as a reference to the various tests.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.)

        DIGITAL.TestPattern(Pattern)
        DIGITAL.TestPattern(Pattern, DigitalBurstModes())
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_TO_END))
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_STOP_ON_FAIL, IgnoreCount))
        DIGITAL.TestPattern(Pattern.Label, DigitalBurstModes(DIGITAL_EXEC_TO_END, IgnoreCount))
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_TO_END, IgnoreCount)
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(IgnoreCount))
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(EnableLabel))

        DIGITAL.TestPattern(Pattern, DigitalBurstModes(collectMode, collectSize))               // all collect modes tested
        DIGITAL.TestPattern(Pattern.Label, DigitalBurstModes(collectMode, collectSize))
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(IgnoreCount, collectMode, collectSize))
        DIGITAL.TestPattern(Pattern, DigitalBurstModes(EnableLabel, collectMode, collectSize))

        DIGITAL.ExecutePattern(Pattern)
        DIGITAL.ExecutePattern(Pattern.Label)

        DIGITAL.StartPattern(Pattern)
        DIGITAL.StartPattern(Pattern, DigitalBurstModes())
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_TO_END))
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_STOP_ON_FAIL, IgnoreCount))
        DIGITAL.StartPattern(Pattern.Label, DigitalBurstModes(DIGITAL_EXEC_TO_END, IgnoreCount))
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(DIGITAL_EXEC_TO_END, IgnoreCount))
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(IgnoreCount))
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(EnableLabel))

        DIGITAL.StartPattern(Pattern, DigitalBurstModes(CollectMode, CollectSize))              // syntax err check
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(IgnoreCount, CollectMode, CollectSize)) // syntax err check
        DIGITAL.StartPattern(Pattern, DigitalBurstModes(Label, CollectMode, CollectSize))       // syntax err check

        DIGITAL.WaitForPattern()
        DIGITAL.WaitForPatternResult()
        DIGITAL.ReadPatternStatus()
        DIGITAL.AbortPattern()

        DIGITAL.SetActiveKeepAlivePattern(PatternName)
        DIGITAL.GetActiveKeepAlivePattern()
        DIGITAL.ClearActiveKeepAlivePattern()
        DIGITAL.SetFlag(Flag, value)
        DIGITAL.ReadFlag(Flag)
        DIGITAL.ReadFlag(pins, flag, value)
        DIGITAl.WaitForFlag(Flag, value)
        DIGITAl.ReadCounter(counter, value)
        DIGITAL.ReadCounter(pins, counter, value)
        DIGITAL.SetJSRIAddress(SubrLabel)
        DIGITAL.GetJSRIAddress()
        DIGITAL.GetPatternInfo()
        DIGITAL.GetPatternPinInfo()

        DIGITAL.SetTimeout(Value)
        DIGITAL.GetTimeout()

   Instructions: Execute XSBurstTestHUT.ut from command line.
                 Execute XSBurstTestMSHUT.ut from command line.

---------------------------------------------------------------------------

