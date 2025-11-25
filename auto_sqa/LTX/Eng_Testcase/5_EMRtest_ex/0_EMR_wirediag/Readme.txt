--------------------------------------------------------------------------------
===== How To Run =====
1. Mount loadboard.
2. Load the test program under the target OS.
3. Run and verify the passing result.
4. Change the adapter board to different ones and verify the passing result.

 * Select each of the different loadboards (see table below) depending on tester configuration and
   FVLB1 vs. FVLB2
   
   Adapterboard           Loadboard         Digital Types   Notes
   --------------------------------------   -------------   -----------------------------------------------
   EMRADB_8s              Wirediag/FVLB     EX              16 channel mode
   EMRADB_8s_FX232TCH     FVLB2             EX              32 channel mode



--------------------------------------------------------------------------------
===== Test Description =====
1. EMR mode and Non EMR mode test.
2. Search test with EMR mode.
--------------------------------------------------------------------------------
===== History =====
06/29/2009 : DIGTL3.SJ20090625 ok on s50016 tester.
01/19/2009 : PMOS.SJ20090109 ok on FX alpha1 tester.
12/21/2008 : PMOS.SJ20081218 ok on FX apha1 tester.

REV_0 --- original Release

REV_1 JEP Removed ERMADB_8s_FVLB adaptor board. The adaptorboar had duplicated resources used
          which caused errors and confussion. I believe this was an attempt to make a 16 channel
	  LB to use with the FVLB 2... which probably should be revisited at a later date.
