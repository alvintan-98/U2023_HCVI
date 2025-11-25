1) Test outline

This program is used in part to qualify the FX2 in 16 channel and 32 channel mode using the
MSDI and VLSI programming model.The program can run on FX1, FX2-16, FX2-32, and FXHS digital.
This program does not support FXHV.

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 32 pins of FX digital (FX1, FX2-16, FX2-32, or FXHS)
 * Adapterboard: FVLV1 or FVLB2 (see adapterboard selections)

3) How to run

 1: Load the program
 2: Depress start
     * The first execution runs focus calibration and should yield a pass (bin: "Pass_FocusCal"); 
       any other result is considered a regression
     * Second & subsequent runs: should yield a pass (bin: "Pass"); any other result is considered
       a regression
 3: Select each of the different loadboards (see table below), using the Optool pulldown:
    "Optool->Setup->Active Object->Adapterboard..." and repeat step 3.2 and 3.3 until all possible
    loadboards (**) have been validated.

    (**) Notes: * FVLB1 loadboards can not be installed on system with use the FXHS pogo interconnect
                * Eventhough the notes below indicate the infrastructure with each loadboard, it does 
                  not mean that loadboards listed with MX/EX will not work on an LX (same rule for
                  MX). In those cases the unvailable sites simply should not load

   
   Loadboard                                                               Digital Types                Notes
   ----------------------------------------------------------------------  ---------------------------  ----------------------
   FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096       FX1 or FX2-16                One crate   LX, MX, EX
   FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160       FX1 or FX2-16                Two crates      MX, EX
   FVLB1_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384       FX1 or FX2-16                Four crates         EX

   FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096       FX1 or FX2-16                One crate   LX, MX, EX
   FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160       FX1 or FX2-16                Two crates      MX, EX
   FVLB2_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384       FX1 or FX2-16                Four crates         EX
   FVLB2_Site1_FX2_0512_Site2_FX2_0640_Site3_FX2_0768_Site4_FX2_0896       FX2-32                       Four crates         EX 

   FVLB2_Site1_FXHS_0064_Site2_FXHS_0096_Site3_FXHS_0192_Site4_FXHS_0224   FXHS                         Two crates      MX, EX
   FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXHS_0064_Site4_FXHS_0096     FXn and FXHS mixed config    One crate   LX, MX, EX
   FVLB2_Site1_FXn_0000_Site2_FX2_0544_Site3_FXn_0064_Site4_FX2_0608       FXn and FX2-32 mixed config  One crate   LX, MX, EX

 * Adapterboard object name format:

      <FVLB>_Site<n>_<XSeries>_<FirstChan> ...

         Where: FVLB      =  FVLB1 or FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               FXHS
                FirstChan =  The first channel of the site

      The "Site<n>_<XSeries>_<FirstChan>" clause is repeated for supported site.

4) Program history

08/01/2008  HZ  Rev 0 - Original
01/20/2009  HZ  Rev 1 - General cleanup & unique versions for <= R15.3.0 and > R15.3.0
02/23/2009  HZ  Rev 2 - Enabled the "fail-counter" tests for b-cycle only fails. This
                        change requires software os >= R15.3.1 
08/03/2009  HZ  Rev 3 - Added VLSI FX2-32 channel support to the program. Added 
                        additional coverage for: 1) vlsi cadence language, 2) scan,
                        3) timing validate, and 4) differential support. This update
                        was a combined effort from the digital-driver-group.
08/31/2009  HZ  Rev 4 - Enhanced "update-vector" tests in:
                          MainFlow->VLSIFlow->VTestNonMux &
                          MainFlow->VLSIFlow->VTestNonMux_evX2
                        The enhancements enabled previously disabled (non-integrated)
                        tests; hence this change added additional coverage.
                        Also, modified the VLSI patterns used for checking the datalogger
                        by enhancing the vector comments where the expected fails occur.
09/18/2009  HZ  Rev 5 - Fixed a application bug in UpdateVector tests for VLSI in evX2
                        mode for FX1-digital. The expected fail count values did not 
                        match the hardware capabilites. 
                        This change was triggered by SPR 126651
09/21/2009  NR  Rev 6 - Split the second WFCell definition of WaveformTable in separate
                        WaveformTable WFTTSKA_2 for testing multiple Zipper WFTables.
                        This change was triggered by SPR 126674.
09/21/2009  NR  Rev 7 - Updated the FXCheckout.eva, tc.tp, by enabling the DVM-B cycle test
                        for UpdateVectors. Added OperatorVariable ReleaseLaterThanR15_4_X_20090921
                        which could be used to restrict the test for releases before that build.
                        This change was triggered by SPR 126494.
09/23/2009  NR  Rev 8 - Updated the FXCheckout.eva, tc.tp and added VPatWindowCompare.evo pattern.
                        Added the VLSI Window event tests for additional coverage for SVM.
                        As per Tim Alton, the DVM Window is similar to SVM, hence no coverage added for DVM.
                        Instead Tim suggested to add x/y combinations (which means opening on even cycle
                        v/s opening on odd cycle and similar to close events).
                        Used OperatorVariable ReleaseLaterThanR15_4_X_20090921 to disable
                        multi-cycle window compare tests.
                        This change was triggered by SPR 125705.
02/11/2011  HZ  Rev 9 - 1) A new subflow and tests were added which sequence wide and narrow patterns
			using VLSI and MSDI setups. The enhancement is a response to customer SPR 133260.
			The following files were modified as part of this change:
			    PGM/FXCheckout.eva
			    Readme.txt
			The following files were added as part of this change:
			    PAT/VLSI/VPatWide.evo
			    PAT/VLSI/VPatNarrow.evo
			    PAT/MSDI/MPatWide.evo
			    PAT/MSDI/MPatNarrow.evo
			    FLX/FX1/VPatWide.epf
			    FLX/FX1/VPatNarrow.epf
			    FLX/FX1/MPatWide.epf
			    FLX/FX1/MPatNarrow.epf
			Existing tests remained unchanged.
			2) Updated the detection of TMBD3 boards. Previously the incorrect detection would
			enable TMBD3 specific tests. During run time those test generated an error message
			stating "unsupported hardware type detected". This issue is now	resolved.
			The following files were modified as part of this change:
			    PGM/tc.tp
			
			The new test program was verified on:
			    ca-ldell390 (aka alpha1) using loadboard:
			    FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160

			    s40010 using loadboards: 
			    FVLB2_Site1_FXn_0000_Site2_FX2_0544_Site3_FXn_0064_Site4_FX2_0608
			    FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096
                        The remaining loadboards and tester configurations (as described in the work instructions
			of this SQA test program) remain valid.

			Program revision 9 requires enVision OS R15.4.3. Running this program on an OS < R15.4.3
			will cause functional fails in subflow "WideNarrowWide" when run on FX1 digital.
02/28/2011  NMR Rev 10- 1) A new subflow and tests were added to test place-holder timesets in PatternSetup.
			The enhancement is a response to customer SPR 133512. Verification of the SPR is
			done manually by comparing the object dumps between R15.4.2, R15.7.X.SJ20110218D
			and private build of this SPR. Verified that the place-holder TimeSets are no
			longer resolved and hence part of timing MCL.
			The following files were modified as part of this change:
			    PGM/FXCheckout.eva
			    Readme.txt
			Existing tests remained unchanged.
