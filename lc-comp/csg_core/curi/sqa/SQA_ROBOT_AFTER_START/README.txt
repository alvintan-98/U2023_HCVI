SQA_ROBOT_AFTER_START
Requires: GPIB
Unison Release: U4.0.0+
Operating System: C4+
64-bit required? (when applicable):  
Configuration File: curi_conf.xml.robot_start
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Prerequisites:
Unison: U4.1.3 and above
CURI:   v113 and above
PHEMU: Need a tester or simulator box and phemu box that need to be connect via a GPIB cable.

===========
Procedure:
===========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the SQA_ROBOT_AFTER_START.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf SQA_ROBOT_AFTER_START.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/SQA_ROBOT_AFTER_START/curi_conf.xml.robot_start
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
*******************************************************************************************************

On simulator or tester:
-----------------------
5) Setup testing environment
   #tester FX1
   #stage 3
6) Verify that the /opt/ateTools/curi/unison link is set to <CURI to be tested>
7) cd $TRILLIUM_DIR/unit_test/AUT/BinChecker/Program/
8) Start OICU from launcher by selecting the Production button.
9) Load BinChecker.una from /ltx/test_programs/BinChecker/Program/
10) From the same terminal start /usr/local/bin/nispy&
   Note: Not certain that this is necessary.  I have been able to skip this step. 
11) Once program is loaded Click on New Lot and fill out the Lot Info Box and press Apply
    Note: It doesn't matter what data is in the Lot dialog box. I put "1" in each field except ProberHandlerID.
    NOTE: Set ProberHandlerID to EPSON_SERIES

On the PHEMU CPU:
-----------------
12) Setup testing environment
   #set_os <Unison build to be tested>
   #target <Unison build to be tested>
   #stage 3
13) Start PHEMU Process 
   # cd to SQA_ROBOT_AFTER_START/phemu_sim location 
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/SQA_ROBOT_AFTER_START/phemu_sim
   #  /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r seiko_epson_gpib.sim gpib0
	Put gpib1 instead of gpib0 if using Loopback configuration

On simulator or tester:
-----------------------
14) Press the Start button on OICU.
NOTE: Tests should start occuring. Let the tester execute a few runs. 
15) Press Stop.
16) Click on New Lot and change the ProberHandlerID to SEIKO(seiko)
17) Press Apply and then press the Start button on OICU.
NOTE: Tests should start occuring. Let the tester execute a few runs. 
18) Press Stop in OICU 
19) File->Exit OICU 
20) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions
    
Conclusion: The tester should shutdown properly.
            The test fails if testing doesn't begin when you press Start in OICU or hangs on Exit of OICU.
