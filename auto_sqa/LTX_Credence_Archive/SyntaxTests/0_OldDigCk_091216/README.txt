Test Case: Old Digital Check

Valid Releases: => R15.4.0.A1

Hardware needed: 
                - Test Case is abliable both in Simulator or on Hardware
                - Xseries Tester with FX1 Digital
		
Responsible Engineer: unknown

Purpose:
This Program is designed to effectively test parts of the FX Digital instrument syntax. This
test alone doesn't insure the the Digital Syntax is all functional

Instructions:
This test should be run durring every pass of SQA. 

1) load program dig_ck.eva
2) run program
3) look for Ex_Pass highlighted green in the bin tool

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,recieving the good Passing bin, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
