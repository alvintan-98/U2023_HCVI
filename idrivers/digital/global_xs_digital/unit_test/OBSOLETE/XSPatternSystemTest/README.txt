List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSPatternSystemTestHUT.ut

   Purpose: Test the pattern system working together.  The strategy is to use the interfaces in:
   /vobs/objects/object_access/pattern/Pattern.cpp to modify loaded patterns with random changes, then validate the
   results of running the modified pattern.

   Owner: Stuart Nelson
   Created: July 21, 2011

   History:
   Date:        Name    Description of change                   
   ================================================
   Jul 21, 2011 SHN     Initial release.
   May 22, 2012 TDC	Renamed test
   Jul 24, 2012 TDC     Updated LIB w/new flow name per change in Unison syntax
   Aug 20, 2012 TDC     Added adapterboard for fxhs pins (s50016)
   Sep 18, 2012 BT      Modified to run at 2MHz instead of 10MHz so the test will work on FXHV boards.
                        The FXHV takes twice as long as FX1/FX2 for a disabled driver to reach the Vref
                        voltage used in the test. This caused M compare states to fail on FXHV.
   Mar 18, 2013 LRS     Modified for UDIG but is currently incomplete and does not include changes to support the EUT.
   Mar 03, 2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects

   Supported Tester Model: X-Series with FX1 and/or FX2 digital instruments.

        Required HW: For Site 1 : FX2 installed as TCH   0 to TCH  31
                              2 : FX2 installed as TCH  32 to TCH  63
                              3 : FX2 installed as TCH  64 to TCH  95
                              4 : FX2 installed as TCH  96 to TCH 127
                              5 : FX2 installed as TCH 128 to TCH 159
                              6 : FX2 installed as TCH 160 to TCH 191
        Required Load Board Name: FVLB2
        Associated Adapter Board: FVLB2_6sites_1to1, FVLB2_1site_1to1
        Simulation Supported: Yes

         There are two adaptor boards defined, one with site 1 resources (2 FX2 boards usage) and another
         with 6 sites (12 FX2 boards). At present, one must manually switch the adaptor board used in the
         TestProg (if required).
         The default is to use 6 site AdapterBoard.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h
	    
	DIGITAL.TestPattern(PatName)
	DIGITAL.ReadCounter(PinML, counterType, IntM1D, simulatedFailsCount)
	DIGITAL.ReadCounter(PinM, counterType, IntM, simulatedFailsCount)
	DIGITAL.GetPatternInfo()

	non-UTL APIs
	Pattern::GetPatternPins()
	Pattern::GetNumberOfVectors()
	Pattern::GetVectorString(vec) 
	Pattern::ChangeVectorString(vec)
	Pattern::GetMicroInstruction(vec)

   Instructions: Execute XSTestPatternSystemHUT.ut from command line.
   Requires FLVB2 loadboard

   ERT 135064 forces use of HS pins on fxhs hardware.  
   FXHS support select FVLB2_24sites_HS adapterboard (tester s50016 currently)

---------------------------------------------------------------------------

