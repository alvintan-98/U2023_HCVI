List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSSearchTestHUT.ut

   Purpose: Tests the UTL API driver implementations for X-Series that are listed in the Search section
   of the Digital Syntax Reference.  These are implemented in the file idrivers/digital/apps/digital_search.cpp.

   Owner: Bob Turner
   Created: Mar 30, 2011

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar 30, 2011 BT      Initial release.
   Jul 13, 2011 Abbate  Copied MSDIAllFormat.uno to MSDIAllFormatSearch.uno for use 
                        with XSTestSearchHUT because MSDIAllFormat is also used by 
                        XSTestBurstHUT but the two have different channel maps.
   Aug 18, 2011 HZ      Updated the pin termination in the PatternSetup objects to 
                        conform to pin-type changes made via SPR 136679
   May 22, 2012 TDC     Renamed test
   May 23, 2012 BT      Modified to use a non-standard InvalidFloat value to check a change in the
                        driver which now returns the GetInvalidFloatValue() instead of TR_NO_FLOAT
                        for a "no value" return.
   Sep 18, 2012 BT      Modified to disable the driver at 90% of the cycle time. The test runs without
                        a load board using bidir pins that self-compare. The test was originally set
                        to disable the driver at the end of a drive cycle and simultaneously enable
                        it at the beginning of a compare cycle. This worked on FX1/FX2, where the
                        results was that the driver was enabled during a compare cycle, but failed on
                        FXHV where the result was that the driver was disabled during a compare cycle.
                        Moved the driver enable/disable times apart by 10ns to prevent a race condition
                        which appears to be instrument type dependent.
   Feb 28, 2013 TDC	Added adapterBoard for FXHS boards
   Mar  5, 2013 TPo     Relaxed the marginal test limits and added parameter restoration after step
                        search. 
   Mar 03, 2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects

   Supported Tester Model: X-Series with FX1 and/or FX2 digital instruments.

        Required HW: Four FX1/FX2 instruments.  Site 1: pins 0-31.  Site 2: pins 32-63.

        Required Load Board Name: None
        Associated Adapter Board: OneToOne
        Simulation Supported: Yes

        Adapterboard Fxhs_OneToOne_3site
        Required HW: Four FXn/FXHS instruments.  Site 1: pins 0-31.  Site 2: pins 32-63.
   						 Site 3: pins HS64-HS95

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.)

        DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum)
        DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum, BurstName)
        DIGITAL.ExecuteSearchStep(BurstName, Value)
        DIGITAL.ExecuteSearch(Pins, AxisObject, BurstName, Algorithm)
        DIGITAL.ReadSearchResult(Result, SimulatedValue)
        DIGITAL.ReadSearchAllPass(Result, SimulatedValue)
        DIGITAL.ReadSearchLastPass(Result, SimulatedValue)

   Instructions: Execute XS_TestSearchHUT.ut from command line.

---------------------------------------------------------------------------
