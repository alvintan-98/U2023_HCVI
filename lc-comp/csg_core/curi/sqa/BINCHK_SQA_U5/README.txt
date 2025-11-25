BINCHK_SQA_U5
Requires: SIM
Unison Release: U5.0.0+
Operating System: C6+
64-bit required? (when applicable):  
Configuration File: curi_conf.xml
Compile Directory/Makefile: BinChecker/Program/BinChecker.make

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Purpose: Run Binchecker with Simulate Probe as robot
         Test Unload after Pause Prober/Handler

Prerequsites:
  CURI v113 or above
  U5 or above

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the BINCHK_SQA_U5.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf BINCHK_SQA_U5.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/BINCHK_SQA_U5/curi_conf.xml
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
5) Go to test directory:
   cd to <BINCHK_SQA_U5 Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/BINCHK_SQA_U5
*******************************************************************************************************

3) Launch Unison on a tester or use the default DMD sim
4) Load Binchecker.una 
5) Start Wafermap Tool
6) Press Start Prober/Handler button on optool
7) Testing should begin. 
    The tests run quickly and after 2 wafers should stop automatically.
    If it doesn't stop automatically then press the Pause Prober/Handler button on optool.

Conclusion #1:
The Wafer ID should be 02.
The final Serial Number in Bin Tool should be somwhere around 1328

8) Unload BinChecker
9) Load Binchecker.una
10) Press Start Prober/Handler button on optool
11) Testing should begin. Let it run a some tests...
12) Press Pause Prober/Handler
13) Unload BinChecker
14) Exit Optool
15) Repeat the preceding steps using OICU instead of optool (in launcher select "Production" button).
16) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions.

Conclusion #2:
If Optool exits then the test is considered a pass.
