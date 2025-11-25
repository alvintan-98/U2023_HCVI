AlphaWaferID_SQA
Requires: GPIB
Unison Release: R15.7+
Operating System: C4
64-bit required? (when applicable):  
Configuration File: curi_conf.xml.wafer
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

Software Prerequisites 
----------------------
MIN Envision: R15.7.X build
MIN CURI: V113 or above
PHEMU: Need a tester or simulator box and phemu box that need to be connect via a GPIB cable.

Hardware Prerequisites 
----------------------
FX1 Simulator CPU or X-Series Tester
Phemu CPU

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-5)

*******************************************************************************************************
1) Copy the AlphaWaferID_SQA.tgz file to a local directory (Example ~/envision)
2) Extract the TAR file
   # tar -xvzf AlphaWaferID_SQA.tgz
3) Set the CURI_CONFIGURATION_FILE environment variable to the full path of the curi_conf.xml.wafer file
   Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AlphaWaferID_SQA/curi_conf.xml.wafer
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and Target to the release to be tested
   Example:
   #set_os R15.7.X
   #target R15.7.X
	-- To verify, use # ls -l /opt/ltx/ltx_os
	-- To verify, use # printenv TARGET_NAME
5) cd to <AlphaWaferID_SQA Location>/BinChecker directory
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AlphaWaferID_SQA/BinChecker
*******************************************************************************************************

On the Phemu box
----------------
1) Connect the GPIB cable from the Phemu CPU to the Simulator CPU or Tester CPU
2) cd to <AlphaWaferID_SQA Location>/phemu_sim
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/AlphaWaferID_SQA/phemu_sim
3) set_os the R15.7.X build being tested
4) Start the phemu
   # /ltx/apps_support/ph_emulator/phemu -l -c -o CRLF,port:1 -w eg4080_gpib.wmap -r eg4080_gpib.sim gpib0

Follow either the "On Simulator" or "On Tester" procedure below

On Tester
---------
1) Start Launcher
2) Load Binchecker.eva
3) Once the program completes pull down the Setup->EIM menu and press OK
4) Testing should begin momentarily. Wait for Serial number 80 when testing should stop
5) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions.

On Simulator
----------------
1) Start Launcher and select the default_FX1_sim
2) Wait for "Tester Idle" message in optool
3) Start an xterm from optool from Tools->xterm and start eimproc by typing the command:
   # eimproc +Z -tester <tester_name> -foreman
4) Load the Binchecker.eva
5) Testing should begin momentarily. Wait for Serial number 80 when testing should stop
6) Repeat the preceding steps using Helgrind. See /user/tools/sqa/CURI/helgrind_run.txt for directions.

Conclusion
---------- 
After testing stops from optool select Edit->LotInfo.
In the Wafer Id slot you should see "Eg_Wf_ID01"
