--------------------------------------------------------------------------------
===== How To Run for LX, MX, or EX testers =====
1. Mount the FVLB2 loadboard.
2. Load the program under the target OS.

To verify 16 channel mode:

3. Test and verify the passing result for the default AdpterBoard APGAndMTOADB_1s_FVLB2 (1 site).
4. Change the AdapterBoard to APGAndMTOADB_2s_FVLB2 (2 sites).
5. Test and verify the passing result.

To verify FX2-32 channel mode:

6. Change the AdapterBoard to APGAndMTOADB_1s_FVLB2_32ch (1 site).
7. Test and verify the passing result.
8. Change the AdapterBoard to APGAndMTOADB_2s_FVLB2_32ch (2 sites).
9. Test and verify the passing result.

===== How To Run for other testers =====
1. Mount the wirediag or FVLB1 loadboard.
2. Load the program under the target OS.
3. Change the AdapterBoard to APGAndMTOADB_1s (1 site).
4. Test and verify the passing result.
5. Change the AdapterBoard to APGAndMTOADB_2s (2 sites).
6. Test and verify the passing result.

--------------------------------------------------------------------------------
===== Test Description =====
1. APG/MTO functional test.
2. APG/MTO bitmap test.
--------------------------------------------------------------------------------
===== History =====
05/06/2009 : Added AdapterBoards to support FX2-32 channel mode.
	     Added functional test column for testing APG Z address 
	     microinstructions in SVM mode.
01/19/2009 : PMOS.SJ20090109 passes on FX alpha1 tester. But still fails when
             the active adapter board is changed.
12/21/2008 : When the active adapterboard is changed, test fails under R14.5.1/
             R15.2.1.P1/PMOS.SJ20081218.

