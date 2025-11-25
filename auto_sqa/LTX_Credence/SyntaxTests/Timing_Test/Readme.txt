This Test came from Todor Petrov --- and is a true syntax test

This test is to look at the functionality of the syntax pattern timming.
Under investigation are MSD timing, reg-send_capture and sync tests

This test is appliable on X series testers and can be run in simulator mode


HW REQUIREMENTS:
===============
Digital 64 PINs FX1

To run this test on a tester:
=============================

--Insure no loadboard is installed (any installed LB will cause testcase to fail)
--set_os to envision release under investigation
--launch optool
--load timing_test.eva
--run program
--should see all devices in bin tool pass

Criteria for this test case to be considered a Pass:
====================================================
--all devices in bin tool pass
--no errors seen in data viewer or durring any of the above operations
