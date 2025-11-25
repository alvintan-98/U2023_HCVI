List each HUT and AUT in this directory separately in this file:

HUT's
-----
DMDScanTestHUT.ut

   Purpose: Tests the ScanData loading and execution  on DPIN96


   Owner: Tigran Babayan
   Created: Apr 20, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Jan 26  2015  GLT     Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Nov 05, 2013  GLT     Modified to add test for ScanRegister datalog field.
   Oct 15, 2013  FDN     Re-ordered pins in adapterboard to force Pin03 to be master scan ouput pin.  Also modified ScanPat4.uno
                         to re-order cell requirements to match the conditions found with ERT149802.
                         No changes are expected in test program behavior in sim & on hw.
   Sep 24, 2013  GLT     Modified to add __Namespace for each PatternSetup because of a change in the default namespace
                         behavior. The old default if the PatternSetup did not contain a namespace was to create on that
                         was unique based on the PatternSetup name, now the default is to use a default global namespace.
                         This caused all the PatternSetups to be put in the same namespace which caused Waveform Compiler
                         errors.  Also modified the ScanPat4 test to remove the testing of scan I/O with-in one pattern.
                         Because of the hardware decompression we cannot have a scan pin that is input on some vectors and
                         output on other vectors.
   Aug 21, 2013  GLT     Modified to fix problems with background aliases.
   Aug 06, 2013  GLT     Updated for UDIG.
   Jan 28, 2013  GLT     SPR146393: Added a test to check for a condition that caused pattern corruption.
   Feb 25, 2013  LRS     Changed DMDScanTestLIB.cpp to check for 16M board on either site and ignore DMDScanTest4.
   Feb 21, 2013  LRS     Changed .una due to merge issues.  
   Jan 14, 2013  GLT     Added test to verify single background (user background, no default) vector is loaded correctly
   Nov 30, 2012  GLT     Added test for greater than 1024 background vectors.
   Mar 28, 2012  GLT     Added test where first alias on scan vector is x, also added thread with normal and scan
                         pattern loaded contiguously.
   Mar 27, 2012  GLT     Modified to add test for Determining I/O type in full flow.
   Mar 13, 2012  GLT     Modified tests to check Default Background only, Default Background with unused 
                         user Background vectors, and the check using the same WFTRef for scan and parallel
                         vectors.
   Mar 06, 2012  GLT     Added new tests, added check for ScanResolve
   Feb 19, 2012  JFA	 Fix Cycle Counts for new DPIN FW
   Jan 03, 2012  LRS 	 Added new tests for scan and altered existing tests for DMDScanTestHUT.una
   Oct 14, 2010  LRS     Added DIGITAL.Connect() statement to DMDScanBurstLIB.cpp for OddEven load board.
   Jun 06, 2010  LRS     Changed DMDScanTestHUT.una so that L/H/x are specified as alias characters for Scan output pins 
                         so that all three alias characters are in the same alias group id.
   Apr, 2010     TB      Initial release.

   Supported Tester Model: Diamond with DPIN96-16M or DPIN96-32M instruments

        Required HW: One DPIN96 in slot 0.  Site 1: pins 0-31.  Site 2: pins 32-63.
                                                 OR
                     One DPIN96 in slot 1.  Site 1: pins 96-127.  Site 2: pins 128-159.

        Required Load Board Name: Odd-Even shorted loadboard on slot 0
        Associated Adapter Board: Site2_Slot0 or Site2_Slot1
        Simulation Supported: So far, nothing is tested in simulation mode. The test just passes.

         The default is to use slot2, which will contain a 32M board on many available testers.

   Features tested:
        Loading scan pattern alone. 
        Loading scan pattern with parallel pattern.
        Scan padding.
        Scan Background vector.


