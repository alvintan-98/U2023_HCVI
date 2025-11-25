Test Case: QFVI SYNTAX CHECKER

Valid Releases: => R15.4.0.A1

Hardware needed: 
                - Test Case is abliable both in Simulator or on Hardware
                - Xseries Tester EX, MX, or LX
		- QFVI in Slot 7

Responsible Application Engineer: Brain Carter

Purpose:
This Program is designed to effectively test the QFVI instrument syntax only. The test is not
meant as a performance marker of any kind. If Perfromance of the instrument is in question please
refer to the QFVI SVM Program.

Instructions:
This test should be run durring every pass of SQA. Preferably this test should be run
on an actual tester with the QFVI instrument. However this program will also run on a 
properly configured simulator, which is exceptable if a properly configured tester is 
not available.

This program should run through to completion and give a good Passing Bin one in the bin
tool.

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program recieving the good Passing bin, and noting that no error
messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
