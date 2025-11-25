List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSFailLogTestHUT.ut

   Purpose: Tests the UTL API driver implementations for X-Series that are listed in Fail Log
            section of the Digital Syntax Reference.  These are implemented in the files
            xs_digital_fail_log.cpp.

   Owner: Niraj Rangwala
   Created: Mar 10, 2011

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar  10, 2011 NMR     Initial release.
   June 29, 2011 MD      Added XSTestDatalog_MSDI test
   July 11, 2011 HZ      Added evX2 patterns and tests #101 and #102
   May  22, 2012 TDC	 Renamed test
   Sep  18, 2012 BT      Modified to run at 2MHz instead of 10MHz so the test will work on FXHV boards.
                         The FXHV takes twice as long as FX1/FX2 for a disabled driver to reach the Vref
                         voltage used in the test. This caused M compare states to fail on FXHV.
   Feb  28  2013         Added s50016_FVLB2_24sites_21 adapterBoard for FXHS boards
   Mar  03  2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects

   Supported Tester Model: X-Series with FX2 instruments

        Required HW: For Site 1 : FX2 installed as TCH   0 to TCH  31
                              2 : FX2 installed as TCH  32 to TCH  63
                              3 : FX2 installed as TCH  64 to TCH  95
                              4 : FX2 installed as TCH  96 to TCH 127
                              5 : FX2 installed as TCH 128 to TCH 159
                              6 : FX2 installed as TCH 160 to TCH 191
        Required Load Board Name: FVLB2
        Associated Adapter Board: FVLB2_6sites_1to1, FVLB2_1site_1to1
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

         There are two adaptor boards defined, one with site 1 resources (2 FX2 boards usage) and another
         with 6 sites (12 FX2 boards). At present, one must manually switch the adaptor board used in the
         TestProg (if required).
	Adapterboard s50016_FVLB2_24sites_21
        Required HW: For Site 1 : FXx installed as TCH   0 to TCH  31
                              2 : FXx installed as TCH  32 to TCH  63
                              3 : FXHS installed as TCH  64 to TCH  95
                              4 : FXx installed as TCH  96 to TCH 127
                              5 : FXx installed as TCH 128 to TCH 159
                              6 : FXx installed as TCH 160 to TCH 191
                              7 : FXHS installed as TCH 192 to TCH 223
                              8 : FXHS installed as TCH 224 to TCH 255
                              9 : FXx installed as TCH 256 to TCH 287
                             10 : FXx installed as TCH 288 to TCH 319
                             11 : FXHS installed as TCH 320 to TCH 351
                             12 : FXHS installed as TCH 352 to TCH 383
                             13 : FXx installed as TCH 384 to TCH 
                             14 : FXx installed as TCH 416 to TCH 447
                             15 : FXHS installed as TCH 448 to TCH 479
                             16 : FXHS installed as TCH 480 to TCH 511
                             17 : FX2 installed as TCH 544 to TCH 575
                             18 : FX2 installed as TCH 608 to TCH 639
                             19 : FX2 installed as TCH 672 to TCH 703
                             20 : FX2 installed as TCH 736 to TCH 767
                             21 : FX2 installed as TCH 800 to TCH 831
                             22 : FX2 installed as TCH 864 to TCH 895
                             23 : FX2 installed as TCH 928 to TCH 959
                             24 : FX2 installed as TCH 992 to TCH 1023

        Required Load Board Name: FVLB2

         The default is to use 6 site AdapterBoard.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL FAIL LOG:

            DIGITAL.CaptureFailCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxFailCycles)
            DIGITAL.CaptureAllCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxCycles)

   Instructions: Execute XSTestFailLogHUT.ut from command line.

---------------------------------------------------------------------------

