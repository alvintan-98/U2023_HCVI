Test Case: FX Digital Scan

Valid Releases: => R15.4.0.A1

Hardware needed: 
                - Test Case is abliable both in Simulator or on Hardware
                - Xseries Tester EX, MX, or LX
		- FVLB2
		
Responsible Engineer: Gary Tellgren

Purpose:

This program is designed to look at the SCAN functionality for the FX digital system
in the EX tester. It will run on both FX2 and FX1 Digital cards

Instructions:

This test should be run durring every pass of SQA. Preferably this test should be run
on an actual tester. However this program will also run on a properly configured simulator,
which is exceptable if a properly configured tester is not available. Addtionally this program
needs to run on both a tester with FX2 digital and a tester with FX1 digital.

Available Adaptorboard objects               Digital Types      Sites tested

Scan_FX2_16ChanMode_MS_FVLB2PinMap           FX1,FX2            <=16
Scan_FX2_16ChanMode_S1_FVLB2PinMap           FX1,FX2            1

Scan_FX2_32ChanMode_MS_FVLB2PinMap           FX2                <=16
Scan_FX2_32ChanMode_S1_FVLB2PinMap           FX2                1 
Scan_FX2_MixedChanMode_MS_FVLB2PinMap        FX2                <=16
Scan_FX2_MixedChanMode_S1_FVLB2PinMap        FX2                1 

For FX1 digital:
================
Please run the appliciable Adaptor board objects. Note the multisite Adaptor board
will not load all 16 sites if your configuration doesn't have 512 pins.


The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program recieving the good Passing bin, and noting that no error
messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 

For FX2 digital:
================
Please run the appliciable Adaptor board objects. Note the multisite Adaptor board
will not load all 16 sites if your configuration doesn't have 32 FX2 boards.


The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program recieving the good Passing bin, and noting that no error
messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
