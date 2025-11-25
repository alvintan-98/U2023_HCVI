CHUCK_TEMP_ONLOTSTART
Requires: GPIB
Unison Release: U4.0.0+
Operating System: C4+
64-bit required? (when applicable):  
Configuration File: curi_conf.xml
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

TEST CASE FOR CHUCK TEMPERATURE MEASURED AT THE START OF EACH LOT
Using EnableOnLotStartTemperature configuration option

Software Prerequisites 
----------------------
U4.X or above
CURI V122 or above
Hardware Prerequisites 
----------------------
DMDx Simulator CPU or Tester
Phemu CPU

==========
Procedure:
==========

On the Simulator CPU or Tester
------------------------------
If using the automatic testing script, you may skip the following set of steps (1-4)

*******************************************************************************************************
1) Copy the CHUCK_TEMP_ONLOTSTART.tgz file to a local directory (Example ~/unison)
2) Extract the TAR file
   # tar -xvzf CHUCK_TEMP_ONLOTSTART.tgz 
3) Set the CURI_CONFIGURATION_FILE environment variable to the correct curi_conf.xml file.
    Example => # setenv CURI_CONFIGURATION_FILE /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/CHUCK_TEMP_ONLOTSTART/curi_conf.xml
        -- To verify, use # printenv CURI_CONFIGURATION_FILE
4) Set the OS and target to the release to test.
   # set_os <release>
        -- To verify, use # ls -l /opt/ltx/ltx_os
   # target <release>
        -- To verify, use # printenv TARGET_NAME
*******************************************************************************************************

On the Simulator CPU or Tester
------------------------------
5) Make sure the /opt/ateTools/curi/unison link is pointing to the correct CURI version.
6) cd to the BinChecker/Program directory in the build
   # cd /ltx/test_programs/BinChecker/Program
7) Start launcher 
   a) On simulator select the default_DMDx_sim
   b) On tester just start launcher

On the Phemu box
----------------
8) Connect the GPIB cable from the Phemu CPU to the Simulator CPU or Tester CPU
9) cd to <ChuckTemp Location>/phemu_sim
   Example => # cd /u/sqa/Test_Cases/CURI/testing/TestPass-CURI_1.12_2.121.x86_64-U1709/ChuckTempOnLotStart/phemu_sim
10) set_os the unison build being tested
11) Start the phemu
   # /ltx/apps_support/ph_emulator/phemu -lc -o RCRLF -r tel_p8_gpib.sim gpib0
OR if using Loopback configuration, use gpib1 instead of gpib0:
   # /ltx/apps_support/ph_emulator/phemu -lc -o RCRLF -r tel_p8_gpib.sim gpib1


On the Simulator or Tester CPU
------------------------------
12) Load Binchecker.una
13) Setup -> External Equipment
14) Insert Equipment -> TEL P8 GPIB
15) Press the Start Prober Handler button
16) Testing should begin.

Conclusion
----------
On the phemu side, you should see the following message:
   # GPIB -> "PerDieString<CR><LF>"
   # GPIB <- "44444444"

And less frequently, but still occurring:
   # GPIB -> "PerDieString<CR><LF>"
   # GPIB <- "88888888"

If you see these messages on the phemu, this test is considered a pass. 

17) Press the Pause Prober/Handler button to stop.
