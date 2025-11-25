Test Case: DCTM/ACTM SYNTAX CHECKER

Valid Releases: => R15.4.0.A1

Hardware needed: 
                - Test Case is abliable both in Simulator or on Hardware
                - Xseries Tester EX, MX, or LX
		- DCTM/ACTM in Slot 4, slot 5,or slot 41 (only one board needed)
                - The AC Rider must be present
		
Responsible Engineer: Josue Fulco

Purpose:
This Program is designed to effectively test the DCTM instrument syntax only. The test is not
meant as a performance marker of any kind.

Instructions:
This test should be run durring every pass of SQA. 

This program needs to be run both on a Simulator and on a physical coverage to gain the
full coverage of the testcase. In both cases The operator should expect all sites to pass.

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program, both in simulation and physicall on a tester,recieving the
good Passing bin, and noting that no error messages where logged to the dataviewer or 
error tool, this program is considered to be a Pass and should be logged as such in the
SQA spreedsheet for a given release. 
