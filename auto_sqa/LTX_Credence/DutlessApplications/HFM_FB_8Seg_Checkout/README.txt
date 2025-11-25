Test Case: HFM_8seq_Checkout (moved from Eng_Testcase: 8_VLSI_HFM_FB_8Seq_Checkout)

Valid Releases: => R15.6.0

Hardware needed: 
                - Test Case is abliable on Hardware (validated on s50016 in milpitas)
                - Supported infrastructures: EX, MX, or LX
 		- Per site the program requires: 32 pins of FX digital(FX1, FX2-16 or FX2-32 and minimum of 32 pins of FXHS)
 		- Adapterboard: FVLB2 only as it uses the FXHS pogo interconnect
 		- FXHS in first cage is a must (as only they can run HFM mode patterns)

Responsible Engineer: Niraj Rangwala

Purpose:
This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program needs HS64 to HS127 installed in first cage
along with remaining digital boards installed in first cage.
This program does not support FXHV.

Instructions:
This test should be run durring every pass of SQA. 

1) load program HFM_FB_8Seg_Checkout.eva 	
2) run program with default adapter board and ensure passing results "Pass" in the bin 
   tool after calibration passes ("CalPass").

Loadboard                                                   Digital Types                Notes
----------------------------------------------------------  ---------------------------  ----------------------
FVLB2_evX1248_evX1248				   	    FXHS, FX1 or FX2-16          One crate   LX, MX, EX
(default setup for fully populated first create with HS)

---------------------------------------------------------------------------------------------------------------

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,recieving the good Passing bins, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
