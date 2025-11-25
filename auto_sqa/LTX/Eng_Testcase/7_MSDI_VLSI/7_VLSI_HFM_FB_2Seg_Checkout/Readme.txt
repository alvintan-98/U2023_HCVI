1) Test outline

This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program only uses FXHS boards. File : TestInformation.xls
contains fractional bus period and pattern ratio information.

Note: Number of VxTrigger tests (VXTrig_right_xxxx, VXTrig_Count_OVI_ser_evXxTevXx, ...)
      should be re-enabled when SPR 127164 is fixed.

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 32 pins of FXHS digital
 * Adapterboard: FVLB2 only
 * FXHS in first cage is a must (as only they can run HFM mode patterns)

3) How to run

 1: Load the program
     * Due to the resource mapping and test setup, it would require atleast 2 sites
       loaded/active at the time of execution. If less than two sites are active
       some of the tests would fail to run and will give resource allocation error.
 2: Depress start
     * Due to the large amount of tests, execution time for this program long.
     * The first execution runs focus calibration and should yield a pass (bin: "CalPass"); 
       any other result is considered a regression
     * Second & subsequent runs: should yield a pass (bin: "Done"); any other result is considered
       a regression

    (**) Notes: * Only FVLB2 loadboards is supported as it uses the FXHS pogo interconnect.

   Loadboard                                                               Digital Types                Notes
   ----------------------------------------------------------------------  ---------------------------  ----------------------
   MainAdapt_FVLB2_Site1_HS64_Site2_HS96_Site3_HS192_Site4_HS224	   FXHS				Two crate       MX, EX
   MainAdapt_FVLB2_Site1_HS320_Site2_HS352_Site3_HS448_Site4_HS480         FXHS				Four crate          EX
   MainAdapt_SpecialInterconnect_Site1_HS64				   FXHS				NOT FOR SQA USE, ENGR USE ONLY
   MainAdapt_SpecialInterconnect_Site1_HS64_Site2_HS72			   FXHS				NOT FOR SQA USE, ENGR USE ONLY   MainAdapt_FVLB2_Site1_HS64_Site2_HS96_Site3_HS448_Site4_HS480           FXHS                         Two crate       MX, EX
   (default setup for s50016)


 * Adapterboard object name format:

      <FVLB2>_Site<n>_<XSeries>_<FirstChan> ...

         Where: FVLB2     =  FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               HS
                FirstChan =  The first channel of the site for corresponding XSeries board

      The "Site<n>_<XSeries>_<FirstChan>" clause is repeated for supported site.

4) Program history
12/10/2010  ST  Rev 12 - Add one adpater board to the program to reflect the
hardware config change (4 HSIO boards in crate 2 and 3 replaced by 2 HSIO
boards)
04/21/2010  NR  Rev 11 - Disabled the Pattern_handshake test from the program.
04/07/2010  NR  Rev 10 - Merged Trigger tests count updates from Chris Hughes.
                         Also fixed the Adapterboard RTD for PECHS pins.
04/02/2010  NR  Rev 9 - Merged Trigger tests from Chris Hughes.
03/31/2010  NR  Rev 8 - Original released to SQA
