
Test Name: emr_sqa.eva

======================== Revision History ======================================
04/15/2009 : Jim A.	: Proposed format and content changes
04/14/2009 : Jason      : Updated Readme for SQA purposes.

======================== Comments ==============================================
04/14/2009 : Jason      : R15.4.X ran on FX2 Norwood ok
01/19/2009 : unknown	: PMOS.SJ20090109 ok on FX alpha1 tester.
12/21/2008 : unknown    : PMOS.SJ20081218 ok on FX apha1 tester.

======================== Description ===========================================
This test case is set up to test the EMR timing mode with the VLSI pattern
model. It can be run on both FX1 and FX2 Hardware. Because this test is the only
EMR coverage SQA has, it is mandatory to run this testcase before every release.
1. Tests EMR mode and Non EMR mode test.
2. Runs a Search test with EMR mode.

======================== Tester Requirements ==================================
Tester Requirements:
--EX / MX Tester with > 224 Digital Pins of either FX1, FX2-16, or FX2-32
--Digital and TMU Calibrations Passing
--Loadboard: FVLB1

======================== How To Run ===========================================
This program needs to be run on a tester with FX1 digital and also on a tester with
FX2 digital to check for proper perfomance.

on tester with FX1 or FX2 Digital use the follow protocal:

1.  Mount WireDiag/FVLB1 loadboard.
2.  Load the test program under the target OS. 
3.  Verify the Program loads with the EMRADB_8s adaptor board object
4.  Run and verify the passing result
5.  Turn datalog on
6.  Rerun and verify the dataloging of results
7.  Change the adaptorboard object to the EMRADB_2s version
8.  Run and verify the passing result
9.  Change the adaptorboard object to the EMRADB_1s version
10. Run and verifty the passing result
11. Change the adaptor board object to the EMRADB_8s version 
12. Run and verify the passing result

If tester has FX2 Digital please continue to the following steps:

13. remove the FVLB1 and Mount FVLB2 loadboard.
14. Change the adaptorboard object to the EMRADB_1s_FX232TCH version
15. Run and verify the passing result
16. Change the adaptorboard object to the EMRADB_8s_FX232TCH version
17. Run and verifty the passing result


If all the above steps are preformed with passing results and no reported
errors, this test case is considered to have passed and can be marked as such in
the SQA spreadsheet. Any error seen or failures seen are cause for the test case
to be reported as a fail. The test should be check to pass under a past release
and an SPR must be written to record the regression.
