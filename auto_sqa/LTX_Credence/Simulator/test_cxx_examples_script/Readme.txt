Test Case: test_cxx_examples.ksh

Valid Releases: R15.6.0.B1 and above

This script was created by Damon Carter.


To run this test on a simulator:
=============================
1. Make sure no other simulators are running.
2. Set_os to <os_under_test>
2. Launch Optool and run a simulator using the default EX-FX1 simulator.
3. Start an xterm from Optool (From the top bar menu: Tools->Xterm)
4. In the Xterm, run the script: test_cxx_examples.ksh
5. When prompted in the Dataviewer, type "hello" and press Enter.
6. Wait for the script to complete and shows a pop-up message.


Criteria for this test case to be considered a Pass:
====================================================
--The alert message has the description: "test_cxx_examples.ksh: PASSED"


If the script failed:
=====================
--Look at the Xterm terminal and check at the difference shown. Make sure that the 
failure is not caused by the added CEX command, otherwise report an SPR.
--When failure is caused by added CEX command, do NOT report an SPR - rerun the
script with the -u to update the gold file and rerun the script without the -u.
