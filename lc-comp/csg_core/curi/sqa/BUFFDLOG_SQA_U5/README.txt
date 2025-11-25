BUFFDLOG_SQA_U5
Requires: SIM
Unison Release: U5.0.0+
Operating System: C6+
64-bit required? (when applicable): 64b
Configuration File: curi_conf.xml
Compile Directory/Makefile: testcase.make

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Prerequisites:
CURI v113 or above
U5 or above

---------------------
BUFF_DLOG_SQA_U5 Test
---------------------

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the BUFFDLOG_SQA_U5.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf BUFFDLOG_SQA_U5.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/BUFFDLOG_SQA_U5/curi_conf.xml
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
5) Go to test directory:
   cd to <BUFFDLOG_SQA_U5 Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/BUFFDLOG_SQA_U5
*******************************************************************************************************

------------------------------------
Run using the default DMD simulator.
------------------------------------

6) Compile Application library.
    # make -f testcase.make clean
    # make -f testcase.make

7) Start the tester/sim and load testcase.una
    # launcher -f
    Select the default DMD simulator
    Load testcase.una

8) Once the program loads start wafermapTool
    Tools->Wafermap

9) Press Start Prober/Handler button on optool
    Testing should begin.  You should see die filling in the wafer map in the wafermapTool
    After 3 wafers testing should stop automatically.
    Note that testing may occur slowly; this test could take up to 20 minutes to run.

Conclusion
    Check that the Wafer ID in Wafermap Tool has incremented to 03. If so this test PASSED.

NOTE: If testing does not stop automatically then press the Pause Prober/Handler button on optool.

10) Unload and exit optool.
11) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions.
