MCHIP_CRASH_SQA
Requires: GPIB
Unison Release: U4.0.0+
Operating System: C4+
64-bit Required? (when applicable):  
Configuration File: curi_conf.xml.mchip
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

MICROCHIP Workstation Crash Test
==================================

Software Prerequisites 
----------------------
Unison: U4.1.3 and above
CURI V113 or above

Hardware Prerequisites 
----------------------
Simulator CPU or Any Tester
Phemu CPU

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the MCHIP_CRASH_SQA.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf MCHIP_CRASH_SQA.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/MCHIP_CRASH_SQA/curi_conf.xml.mchip
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
5) Go to test directory:
   cd to <MCHIP_CRASH_SQA Location> directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/MCHIP_CRASH_SQA
*******************************************************************************************************

On the Simulator CPU or Tester
------------------------------
6) Make sure the /opt/ateTools/curi/unison link is set to the <CURI to be tested>
7) # tester FX1; stage 3

On the Phemu box
----------------
8) Connect the GPIB cable from the Phemu CPU to the Simulator CPU or Tester CPU
9) cd to the MCHIP_CRASH_SQA directory that contains the phemu sim to use
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/MCHIP_CRASH_SQA/phemu_sim
10) Start the phemu process
   # set_os <Unison build to be tested>
   # /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r mct_tapestry_gpib.sim gpib0
   May need to use the following instead:
   # /ltx/apps_support/ph_emulator/phemu -l -o CRLF,port:10 -r mct_tapestry_gpib.sim gpib1
   
Follow either the "On Simulator" or "On Tester" procedure below

On Tester
---------
11) Start Launcher
12) Load BinChecker from MCHIP_CRASH_SQA depending on what is being tested:
   If using U4.X use BinChecker_U4.una
   If using U5.X use BinChecker_U5.una
   If using U1709 or greater use BinChecker_64Bit.una 

13) Once BinChecker.una is loaded start an xterm from optool "Tools" menu
14) In the xterm that just started -> # cd evxa_program
   Note: May need to recompile this directory.  
    # rm *.o 
    # make -f evxa_makefile (for 32b) OR  # make -f evxa_makefile MBITS_CURI=64 (64b)

   # evxa_program_demo -t <tester_name>
   Should come back with Program is loaded 
   Enter "fcmd"  without the quotes a few times.
   In the phemu xterm for each time "fcmd" was sent you should see:
   GPIB -> "GetTemperatureStatus<CR><LF>"
   GPIB <- SRQ:0x43 (67)
   GPIB <- "SetTemperatureStatus SC_TRITEMP<CR><LF>"

quit phemu and quit evxa_program_demo.

15) Repeat this test using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions

Conclusion: The test is successful if workstation doesn't hang and the program doesn't crash.
