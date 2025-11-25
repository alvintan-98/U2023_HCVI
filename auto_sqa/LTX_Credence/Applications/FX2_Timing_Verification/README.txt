Test Case: FX2_Timing_verification (spr135497) 

Valid Releases: => R15.4.2 and later versions

Hardware needed: 
                - X series Tester with FX2 Digital hardware having 1024 FX2 PEC channels available (such as s40010)
	        - Loadboard: 1. Open type(214-544-2428, PN 9119), Short type ( PN 9120)
			     2. FVLB2 : 974-1075-00
	
Responsible Engineer: Jong Seo Lee

Purpose
this testing is to ensure timing accuracy on all FX2 PEC channels in VLSI model

Instructions:
This test should be run during every pass of SQA.  

1. Make sure the tester has 1024 FX2 PEC channels

2. Install the FVLB2 on the tester head (If use Open/Short load boards, then follow the prompts after program loaded: Open load board is for focus cal.)

3. Launch optool from the build to be tested 

4. Load the program: 
	FX2_VLSI_TimingVerify_1024_800PARtest.eva 
from following loacation:
	/u/sqa/Test_Cases/FX2_Timing_Verification/FX2_s40010_32ChanMode_TAV/PROG_1024/FVLB2

5a. Select AdpaterBoard: FVLB2_1024Chs_FX2_Only with FVLB2 load board installed

5b. select AdapterBoard: DIGITAL_LOOPBACK_1024Chs_FX2_Only if using Open/Short load boards)

6. Make sure the operator variable DO_FOCUS_CAL set to "True" to run focus cal

7. Click "Start" after focus cal passed

8. Pass results should be reported in both BinTool and Dataviewer.

Note:
1. If you don't use PARtest  program, test time will be about 20 times slower.
2. the test case is not checked into vobs due to its size.
3. Sample passing result data has been saved in the log file.
