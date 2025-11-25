
HUT
-----

ExprMultiSiteHUT

   Purpose: Regression test for SPR150063

   Owner: Diana Snitily
   Created: 10/18/2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   10/18/2013   DLS     Initial release.

   Supported Tester Model:  This test does not need to be run on a tester, but can be
if preferred.
   Required HW: If it is run on the tester there must be at least 2 loaded sites or
                the test will fail.
   Required Load Board Name: N/A
   Associated Adapter Board: N/A
   Simulation Supported: Needs a standard DMD sim

   Tested APIs: This tests that certain aspects of multi-site expressions are behaving correctly

   Instructions: Execute   ExprMultiSiteHUT.ut -tester DMD   from the command line.

   Note: It is normal for this test to have bad bins.  The pass/fail conditions are
         the expression values that the TEST is checking.


