XSHWMSTestHUT.ut

   Purpose: Tests HWMS for X-series.


   Owner: Tom Lamson
   Created: May 7, 2015

   History:
   Date:        Name    Description of change                   
   ================================================
   May 07, 2015 MD      Initial release.
   Sep 22, 2015 TL      Add HWMS Trigger tests
   Sep 29, 2015 TL      Add Tests for AbortPattern, WaitForPattern, and WaitForPatternResult.
                        Note the tests for WaitForPatternResult are disabled.
                        Use the OpVar EnaHWMSWaitForPatternResult to enable the test.
   Aug 16, 2016 TL      Fix intermittent failures in TEST(HWMSTest) and TEST(HWMS_TriggerTest)
   Nov 02, 2016 TL      Add JSRI extended validation tests.

   Supported Tester Model: X-Series with FX, FX2, FXHV, or FXHV digital instruments.

        Required HW: At least 2 of any one of the four X-Series digital instruments FX1, FXHV, FXHS, or FX2

        Required Load Board Name: FVLB2
        Associated Adapter Board: Determined at runtime based on installed instruments.

        Simulation Supported: Yes, but very limited coverage. The features tested require actual hardware
        as a reference to the various tests.

   APIs Tested:

        The tests in this unit-test are mainly focused on the feature set of the various instruments.
        The tests are not necessarily for specific UTL APIs.

   Instructions: Execute XSHWMSTestHUT.ut from command line.
