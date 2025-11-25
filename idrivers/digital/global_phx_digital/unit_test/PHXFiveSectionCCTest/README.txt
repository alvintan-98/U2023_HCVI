This directory contains one HUT:

ConcurrentTest FiveSection HUT
-------------------------------
   Purpose: Tests that two DPIN96 instruments and three segments of one GX instrument can execute function and DSP tests independently.

   Owner: Kui Gong
   Created: Apr 30, 2012

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun 30, 2015 KG      moved test case from using 5 DPIN96s to use two DPIN96s and one GX
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Sep 17, 2013 KG      modified .una to add NameSpace for PatternSetup objects.
   Aug 15, 2013 KG      ported to UDIG branch.
   Apr 30, 2012 KG      Initial release.

   Supported Tester Model: Phoenix with two DPIN96 and one GX instruments

        Required HW: One VIS16 instrument and two DPIN96 and on GX instruments. 
		     Test uses first two DPIN96 and one GX instruments on the tester.

        Required Load Board Name: Two odd-even finger boards for two DPIN96 instruments, and one odd-even finger boards for one GX instrument.
        Associated Adapter Board: EvenOddShorted__SecA_SecB_SecC_SecD_SecE
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.


   Instructions: Execute PHXCCTestFiveSectionsHUT.ut from command line.



