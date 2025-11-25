Test Case: FX2_Loopback (TDR_EX3_FX2 - spr126749) 

Valid Releases: => R15.4.0.B1 and later versions

Hardware needed: 
                - X series Tester with FX1 Digital or FX2 hardware
	        - Adapter tower: HF_EX tower
	        - Loadboard: TDR09 shorted board (use TDR09 adjacent board for focus cal)
		
Responsible Engineer: Kevin Kim

Purpose
this testing is to verify two programs 1) TDR_EX checkout 2) MTO checkout
running through good on both FX1-16 pin modes and FX2-16/32 pin modes

Instructions:
This test should be run during every pass of SQA.  

1. Install the HF_EX tower on the tester head

***To invoke the FX2-32 pin mode, set following environment from
the console window before starting the Optool (launcher).

	'setenv EV_FORCE_FX2_32TCH_MODE 0xFFFFFFFF' 

2. Launch optool from the build to be tested 

3. Compile the following programs from xterm following C++ custom methods

	'MethodCompiler -t FX1 -f <tmk file>'

	a. CUSTOM/TIFreqSort.cxx (TIFreqSort.tmk)
	b. CUSTOM/TIHyperShmmotalog.cxx (TIHyperShmootalog.tmk)
	c. Custom_mto/Check_Fails.cxx (Check_Fails.tmk)

5. Load and run the following programs separately (they are independent)

 	- As for TDR_EX checkout: TDR_EX6_LOCALCUSTOM.eva
 	  (adapter board: TESTER_TYPE_BOARD)
	- As for MTO Checkout: MTO_Chk_EX1_Multisites.eva
	  (adapter board: MTO_MULTISITES_EX_FX2HD_BOARD)

After loading either TDR_EX6_LOCALCUSTOM.eva or MTO_Chk_EX1_Multisites.eva on
optool:
	a. Set operator variable DO_FOCUS_CAL to "True" (will be defaulted from "False" to "True" in enhancement later.)
	b. Keep Datalog option "off" 
	c. Click "Start"
	d. Install the adjacent load board when prompted to remove DUT,
then click "Continue" on the Error Tool
	e. Uninstall the adjacent load board and install the shorted load board when
prompted to put DUT back, then click "Continue" on the Error Tool.

6. Review the testing results
	If all above steps goes well, then it is considered to be a Pass and should be logged as such in the SQA spreadsheet 
	for a given release. Any interruption/timeout/errors/failures should be reported as an SPR.

	Reference data files:
		TDR_EX6_LOCALCUSTOM_DataLog.txt
		MTO_Chk_Multisites_DataLog.txt

Note:
	Due to the capture memory and testing time limit setting, we will ignore the
failures in BinTool when running on FX1/FX2 16 pin modes. 
	TDR_EX6_LOCALCUSTOM.eva -- FAIL_SPEED (should be PASS_ALL)
	MTO_Chk_EX1_Multisites.eva -- FAIL_TestTime (should be PASS_MTO)

	The test case outputs will be enhanced to avoid this kind of software failure and some other display problems in dataviewer later based on the discusses with Keven Kim, see file: QandA.txt.

