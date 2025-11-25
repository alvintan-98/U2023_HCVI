List each HUT and AUT in this directory separately in this file:

HUT's
-----
PHXMiscTestHUT.ut

   Purpose: Tests miscellaneous features of digital driver

   Owner: Tom Lamson 
   Created: Nov, 07, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun 27  2016 TL     Update patterns to meet "no branch on last 2 vectors" requirement per SPR159554
   Aug 06  2015 TL     By-pass code that should only run in the HUT.
                       This stopped error tool from appearing.
                       Removed MPMiscTestLIB.err now that there are no intentional errors when running the HUT.
   Jan 26  2015 GLT    Modified to use UnitTestSetupObjects instead of SetupEntryObjects.
   Oct 29  2014 TL     Update patterns to meet minimum vector requirement per SPR153046.
   June 6  2014 HSUN   Linda updated the test with MPT support. 
                       The following tests are added:
                       ModifyRpt, ModifyLoop, ModifyCondLoop,Modify Large
                       loop, Modify small loop. ModifyRpt with fail, ModifyLoop
                       with fail. 
   Nov 07  2013 TC     Initial release.

   Supported Tester Model: Diamondx with at least one MP1 instrument in any slot
   Required Load Board Name: Tornado Loopback Adapter on the first MP1.
   Associated Adapter Board: AdapterBoard_MP1_generic
   Simulation Supported: no.




