This Test came from Todor Petrov --- and is a true syntax test

This test is to look at the functionality of the syntax behind VLSI patterns.
Under investigation are VLSI patterns, VLSI Flags, and VLSI_JSRI

This test is appliable on X series and HF / HFi series testers and can be run in simulator mode

To run this test on a tester:
=============================

--Insure no loadboard is installed (any installed LB will cause testcase to fail)
--set_os to envision release under investigation
--launch optool
--load test.eva
--run program
--should see all devices in bin tool pass

Criteria for this test case to be considered a Pass:
====================================================
--all devices in bin tool pass
--no errors seen in data viewer or durring any of the above operations
