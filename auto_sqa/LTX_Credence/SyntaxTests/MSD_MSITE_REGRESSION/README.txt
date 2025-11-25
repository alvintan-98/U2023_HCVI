MSD_MSITE_REGRESSION TEST

Purpose: This test checks to make sure that there are not pattern curruption
issues with FX digital is used with MSD mode.

Origninal test case developer: Mike Myers

Hardware required:
        MX or EX test system
	FX1 or FX2 digital in slots 16, 18, 48 and 50
	
Procedure:
-- set_os to Release under test
-- launch optool
-- load the program from prod_nc1/SPR131060_verify.eva
-- ensure that the program passes the on load sequence
-- depress start,
-- verify that both sites pass in the bin tool.

If both sites pass in the bin tool this test can be marked as a pass in the SQA
spread sheet. 

note, If you turn on the datalogger you will see passing results for the test
however the summary will show a failure. This test is set up to do all its
checking and report a result to the bin tool in cadence, so this is expected
behavior.
