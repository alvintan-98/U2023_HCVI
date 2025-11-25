CBIT CHECKER -- created by Frank Fuentes

Purpose: The checker is designed to check the functionality of the CBIT syntax 
for the CBITs that are available on the OVI, HCOVI, and TMBD depending on which
version of the program you run.

minimum enVision Release R15.3.0

This program can be run on a simulator using the cbit.eva or on a tester using the
cbitHwChecker.eva

Configuration need for simulator running using the cbit.eva:
============================================================

Slot 2 --- OVI 
Slot 3 --- HCOVI
Slot 17 --- TMBDIII

to run on a simulator config the simulator to have at minimum the above instrumentation.

--- Set you os under test and launch optool
--- load the cbit.eva program 
--- run the program and all sites should Pass.
--- any failure shoud be reported as an SPR after verification in known good release

Configuration needed for tester running:
========================================

slot 2 --- OVI
Slot 3 --- HCOVI

other HW needed:
apropriately configured UILB

To run on a tester the config must meet the minmum config set above

--- Load a appropriately configured UILB onto the testhead
--- Set your os under test and launch optool
--- load the cbitHwChecker.eva program 
--- run the program and all sites should Pass.
--- any failure shoud be reported as an SPR after verification in known good release

Notes:
If failures are seen the data logger can be turned on to collect failing data information

Revision:
090313 -JEP- initial revision of Readme file for SQA use
