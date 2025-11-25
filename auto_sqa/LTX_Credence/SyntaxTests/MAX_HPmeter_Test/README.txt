Test Case: MAX_HPmeter_Test

Valid Releases: => R15.3.1.P6, R15.4.0.B2

Hardware needed: 
                - Xeeries Tester connected to a HP meter (type: 3458A)
                - The HP meter address needs to switch from 22 to 20
		
Responsible Engineer: Jim Panopulos

Purpose
this testing is to verify spr127542 fix. Make sure that there are no interruption, no listen fail errors 
and no gpib timeout during meter measurement.

Instructions:
This test should be run durring every pass of SQA.  

1. Install meter HP 3458A ot the tester head, e.g. FX-Alpha1 (Jerry Wang can help in Milpitas)
2. Switch addresses on the HP meter from 22 to 20 (Jerry Wang can help in Milpitas)
4. Launch optool from the build to be tested 
5. Load the program max_hpmeter.eva from /vobs/auto_sqa/LTX_Credence/SyntaxTests/MAX_HPmeter_Test/
6. Type the following data on Dataviewer promptions:
	a. "3" for "TEST TYPE - QA ROOM"
	b. Any nubmers (such as "123") for "LOT NUMBER"
        c. Any letters (such as "abc") for "OPERATOR NAME"
        d. "Y" to comfirm your "DATA ENTRY - OK"
7. Click "Start" on optool
8. cd /ltx/apps_support/ph_emulator
9. Check that there should be no any errors, interruptions or time out on gpib.
   (Note: It does not care about the result displayed in BitTool)
10. Replace the HP meter with the regular one on the tester (Jerry Wang can help in Mipitas) 

If all above steps goes well, then it is considered to be a Pass and should be logged as such in the SQA spreedsheet 
for a given release. Any interruption/timeout/errors/failures should be reported as an SPR.

Note:
03/28/2011
Based on investigation with SPR134196, the test case has been updated with the
following:
1. removed init_dvm call from max11080_ft_5.tp
2. replaced HP3458A_gpib.mod with the one attached in SPR134196 (Measure_HP3458A_volts_Change.txt)
