This test is designed to look at the regression that was found in R15.3.X where
the READ TMU Crashed the work station as reported in SPR 128123

Requirements: enVision release > R15.3.1.P7
              Tester with TMDIII and 32 pins of FX1 digital
	      OVI in slot 2
	      VI16 in slot 7 and 8
	      DIGHR in slot 11
	      AWGHR in slot 9
	     
Procedure:
1) set_os under test
2) load .eva
3) run program (this will take a while)
4) verify good passing bin, in the bin tool, as well as no error logged to the
error tool, or to the dataviewer window.	     
	      
note: if this test is loaded on a tester where a VI16 is available only in slot
7 or 8 only one of the 2 active sites will load. It is acceptable to run the
program in this fashion.

As long as at least one site is run, and Passes. Along with No errors being
logged into either the dataviewer or the error tool then this test can be
considered success and marked as passed in the SQA spread sheet.
