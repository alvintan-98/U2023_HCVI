--------------------------------------------------------------------------------
===== Requirements =====
1. No load board is required to execute this program.
2. EX, MX, LX configurations can be used.
3. A TMBD3 is required for full testing.
4. Digital must be installed in the appropriate slots for each of the Adapter Board objects used below.
   Please refer to the each test program to retrieve the digital configuration information.

--------------------------------------------------------------------------------
===== How To Run =====
1. Load the test program "Check_syncbus.eva" under the target build.
2. Turn on datalog and run/verify the passing result.
3. Change the adapter board to "ADB1S_0016_0031" and verify the passing result.
4. !!! FX2 ONLY, software >= DIGTL3.20090501 !!!
     Change the adapter board to "ADB2S_0528_0575" and verify the passing result.
5. Unload program and load the program "Check_syncbus_ovi.eva" and verify the passing result.
6. Turn on datalog and run/verify the passing result.
7. Unload program and load the program "Check_syncbus_tmbd3.eva" and verify the passing result.
8. Turn on datalog and run/verify the passing result.

--------------------------------------------------------------------------------
===== Test Description =====
1. VLSI syncbus test
2. MSD syncbus test
3. MSDI syncbus test
4. SyncBus to OVI connection test
5. TMBD3 digital pin to SyncBus routing connection test.

--------------------------------------------------------------------------------
===== History =====
11/18/2009 : Check_syncbus.eva VLSISyncBusTests_0: VLSITRTest and evx2_VLSITRTest: 
	       Added arrow t (pattern trigger) tests for cpm and dpm
	     Check_syncbus.eva VLSISyncBusTests_0:
	       Added SVM and evx2 Frequency tests for cpm and dpm.
05/04/2009 : Changed the order of tests by having MSDITRTest before MSDIThreadSyncBusTest.
             Changes made for FX2 (32TCH) => Modified the testcase so it checks for usage
             of any pins operating in 32TCH mode and disables the MSD test nodes.
01/19/2009 : PMOS.SJ20090109 passes on ca-sqalx tester.
