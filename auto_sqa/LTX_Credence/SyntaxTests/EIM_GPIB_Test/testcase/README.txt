Test Case: EIM_GPIB_Test

Valid Releases: => R15.3.1.P6, R15.4.0.B2

Hardware needed:
		    - Xseries Tester connected to two OS boxes
		    - There is a gpib box installed on tester station
		    - Extra GPIB cable is required to connect the two OS boxes

Responsible Engineer: Jim Panopulos

Purpose
this testing is to verify spr127328 fix. Make sure that there are no Aetrium55V8 EIM errors/no timeout 
during "communication" (at listen) between the 2 OS boxes after the program is loaded and running.

Instructions:
This test should be run durring every pass of SQA.  

1. Connect two OS boxes (both of them connected to the same tester, e.g. FX-Alpha1) by the gpib cable
2. Switch addresses on the gpib box that is located in inside of the back door of the tester station
	a. put down #4 and #6 (counted from the right site)
	b. put up #8 (the most left one)
3. Reset gpib box after the addresses have been switched
4. Launch optool from the build to be tested on OS#1, e.g. ca-ldell390
5. Bring up an xterm screen from optool on OS#1 
6. rlogin to OS#2 e.g. b3-sun on the above xterm screen
7. make sure there is a build installed on OS#2 to access /opt/ltx/...
8. Prepare to run phemu command with the "new sim" on OS#2 as the following:
      $cd /vobs/auto_sqa/LTX_Credence/SyntaxTests/EIM_GPIB_Test/
      (corresponding view should be set for accessing the test case)
      $/ltx/apps_support/ph_emulator/phemu -lc -o port:1 -r AETRIUM_55V8_GPIB.sim gpib0 
      (but do not run it yet)
9. Load the test program eim_gpib.eva from /vobs/auto_sqa/LTX_Credence/SyntaxTests/EIM_GPIB_Test/testcase/ 
    on optool that has been launched in above step 4 in OS#1

10. Implement phemu command in above step 9 on OS#2 when eim_gpib.eva loading is about 45%
    (just "Check any ExternalRef" dispaying in the bottom of optool)
11. The passing results should be as the following:
	a. The following messages should be displaying on xterm screen (no any errors or time out)
           ... ...
           
	   GPIB <-- "1A"
           
           GPIB --> "P1X<CR><LF>"
           
           PIB --> "DOOZX<CR><LF>"
           
           GPIB --> "P3X<CR><LF>"
           
           GPIB --> "DODZX<CR><LF>"
           
           GPIB --> "P4X<CR><LF>"
           
           GPIB --> "ROX<CR><LF>"
           
           GPIB <-- "10"
           
           ... ...
	
        b. The following messages should be displayed on dataviewer
           ... ...
           
           Iteration 1
           
           Iteration 2
           
           Iteration 1
           
           Iteration 2
           
           ... ...
	
        c. On the optool/bintool messages displaying reflects the running process 
    (The running process should keep going on untill the user manually stops it.) 
13. Stop running, Unload program and Exit optool 
14 Restore the testing environment by repeat above steps 2, 3 and 1 as the following:
	  a. Switch addresses on gpib box back to normal 
		- put down #1 (the most left one) and put up #4 and #6 (counted from the right site) on the gpib box	
        b. Reset the gpib box after the addresses have been switched back
        c. Disconnect the two OS boxes by removing the gpib cable

If all above steps goes well, then it is considered to be a Pass and should be logged as such in the SQA spreedsheet 
for a given release. Any interruption/timeout/errors/failures should be reported as an SPR.

