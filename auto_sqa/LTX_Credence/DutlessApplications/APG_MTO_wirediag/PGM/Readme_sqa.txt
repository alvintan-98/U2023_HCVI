This test is designed to test the APG and MTO Alt. Memorey Sources on the HF /
HFI and X series testers.

This Test requires:

64 Digital Pins
The WireDiag LB if running on the HF/HFi tester
The FVLB if running on a X series tester

To Run this testcase

--Set_os to the release under investigation
--Launch optool and calibrate the digital subsystem
--mount the applicable LB
--Load the Program
--Test the program and verify passing results in bin tool

Criteria for this test to pass for SQA purposes:
-- all above steps must pass with out error or warnings
-- bin tool must show all pass
-- you should be able to select the alternate adaptorboard and test with passing
results
-- you should be able to slect datalog to on and record data to dataviewer

