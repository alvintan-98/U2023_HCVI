Test Case: CadDsoSendCap

Valid Release: => R15.4.0.A1

Hardware Needed:
            - Test Case is abliable both in Simulator or on Hardware
            - Xseries Tester EX, MX, or LX
            - FX1 or FX2 Digital channels 0-63
	    - DPRO

Responsible Engineer: unknown

Purpose:
This Program is designed to check DSP send and dpro Capture in both SVM and DVM.
1. DSP send & dpro capture for  8-bit (both SVM and DVM)
2. DSP send & dpro capture for 10-bit (both SVM and DVM)
3. DSP send & dpro capture for 12-bit (both SVM and DVM)
4. DSP send & dpro capture for 18-bit (both SVM and DVM)

Instructions:
This test should be run durring every pass of SQA. Preferably this test should be run
on an actual tester. However this program will also run on a properly configured simulator,
which is exceptable if a properly configured tester is not available.

===== How To Run =====
1. Load the test program.
2. Run and verify the passing result.
3. Change the adapter board from Single_site_ADB1 to Dual_site_ADB1.
4. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
5. From the optool, Run and verify the passing result of dual site program.
===== Only if running on FX2 ====
6. Change the adapter board from Dual_site_ADB1 to Single_site_ADB1_FX232TCH.
7. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
8. From the optool, Run and verify the passing result of single site program.
9. Change the adapter board from Single_site_ADB1_FX232TCH to Dual_site_ADB1_FX232TCH.
10. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
11. From the optool, Run and verify the passing result of dual site program.

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

If all applicable test pass for the assigned tester the test can be marked as a pass
in the SQA spreedsheet. Any failures should be reported as an SPR.
