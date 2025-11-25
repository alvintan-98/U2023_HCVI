--------------------------------------------------------------------------------
===== How to run =====
1. Load the program and run.
2. Change the adapter board and run again (CheckAll01Site, CheckAll02Site, CheckAll04Site).
3. If there is not enough hardware after the adapter board is changed, 
   do not rely on failing data.
===== Only if running on FX2 ====
4. Change the adapter board to CheckAll04Site_FX232TCH and run again.

--------------------------------------------------------------------------------
===== Test Description =====
1. cadence statement "read digital pin ... failing capture data ..." is tested.
2. cadence statement "load digital pin ... vector data ..." is tested.
3. Keep Alive mode test.
4. RTV(Run-Time-Variant) test.
5. Each use model(MSD/MSDI/VLSI) is checked for proper fail processing.
--------------------------------------------------------------------------------
===== History =====
07/08/2010 : Added test for a problem with programing the period timeset if the last block of the
             pattern has only 1 vector. This problem affects the DNT/VX500/VX4 testers. The VX4 tester
             is the only one that will catch this error in the test case.  The problem occurs if you
             load the program immediately following a power up of the test head. Load the program on
             the VX4 tester after powering up the head, change the flow to the VX4 flow, and execute 
	     the program twice, the first time will pass, but it will fail the second and subsequent
             executions with a Fail_HW_Test bin. This problem will occur on all builds before the
             7/8/2010 build. Builds after 7/8/2010 will pass.
04/24/2009 : Added new AdapaterBoard CheckAll04Site_FX232TCH for FX2-32TCH testing.
             Modified number of patterns for using single alias 'x', instead of both 'x' and 'X' to limit the number of aliases per waveform reference.
             Also added check for looking at the pins under test to determine whether > 512 tester usage is made or not. If yes, disable the MSD tests.
03/16/2009 : CheckAll04Site_shared can not be used as focuscal for mux mode fails.
03/16/2009 : MSD_failcheck_test is moved to the first node of TestExSubflow. The fafmtmd value is set to 0x3
             that means the "driver always on" when the pattern is started. This value comes from MSDIFrqTestSubflow
             but MSD does not clear or put this mode to normal for its own pattern execution. SPR required.
03/16/2009 : MSDI_FreqCheck.eva pgm is fused into NewDigCheck.
03/13/2009 : VLSI_FreqCheck.eva pgm is fused into NewDigCheck.
03/13/2009 : Because of emr test problem, MSD_test and EMR_subflow are exchanged in order.
             Please refer to spr123711/spr113407 for emr problem.
03/13/2009 : VLSI emr test fails on ca-sqalx if emrPeR is 20us, but passes if emrPeR = 10us.
             More investigation is required.
03/12/2009 : 9_Fail_check_hf_hfi_ex pgm is fused into New dig check program.
03/11/2009 : Spr124965 submitted for evtc crash in simulator under R15.3.X.SJ20090308.
03/11/2009 : 8_RTVtest_hf_hfi_ex is fused into 1_NewDigCk program.
02/24/2009 : 16-site passes. No more fail under R15.3.X.SJ20090223.
01/19/2009 : PMOS.SJ20090109 8site adapter board fails as there are not enough hardware resource.
01/16/2009 : PMOS.SJ20090109 16site fails with invalid pattern label !!!
12/20/2008 : PMOS.SJ20081218 ok
12/02/2008 : R14.4.6 ok on FX alpha1
11/28/2008 : R15.2.1.P1 o.k on FX alpha1 linux
03/23/2007 : PMOS.SJ20070322 o.k on FX alpha1 Linux
07/11/2007 : PGM expanded to have 4-site / 8-site / 16-site
07/11/2007 : 16-site fails on "Fail_SVM_DataRead" test on FX alpha1 Linux.
08/18/2007 : Keep Alive Mode and Frequency test added under R14.4.3.
