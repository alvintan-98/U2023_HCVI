Test Case: New Digital Check

Valid Releases: => R15.4.0.A1

Hardware needed: 
                - Test Case is abliable on Hardware
                - X series Tester with FX1 Digital or FX2 hardware (must have at least 80 digital pins)
		
Responsible Engineer: unknown

Purpose:
This Program is designed to effectively test parts of the FX Digital instrument syntax. This
test alone doesn't insure that all the Digital Syntax is functional.

Instructions:
This test should be run durring every pass of SQA. 

1) load program Newdigck.eva
2) Make Sure the CheckAll04Site adaptor board is selected
3) run program and ensure passing results in the bin tool
4) switch adaptor board objects to CheckAll02Sites and repeat step 3
5) switch adaptor board objects to CheckAll01Sites and repeat step 3

If on a tester with FX2 Digital:
6) switch adaptor board object to CheckAll04Sites_FX32TCH and repeat step 3


The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,recieving the good Passing bins, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
