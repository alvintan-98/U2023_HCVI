1) Test outline

This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program needs HS64 to HS127 installed in first cage
along with remaining digital boards installed in first cage and second cage.
This program does not support FXHV.

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 32 pins of FX digital (FX1, FX2-16 or FX2-32 and minimum of 32 pins of FXHS)
 * Adapterboard: FVLB2 only
 * FXHS in first cage is a must (as only they can run HFM mode patterns)

3) How to run

 1: Load the program
 2: Depress start
     * The first execution runs focus calibration and should yield a pass (bin: "CalPass"); 
       any other result is considered a regression
     * Second & subsequent runs: should yield a pass (bin: "Pass"); any other result is considered
       a regression

    (**) Notes: * Only FVLB2 loadboards is supported as it uses the FXHS pogo interconnect.

   Loadboard                                                               Digital Types                Notes
   ----------------------------------------------------------------------  ---------------------------  ----------------------
   FVLB2_S1_HS64_91_FX1_128_143_S2_HS68_HS95_FX1_144_159_S3_HS96_123_FX1_160_175_S4_HS100_127_FX1_176_191
                                                                           FXHS, FX1 or FX2-16          One crate   LX, MX, EX
   FVLB2_S1_HS64_91_FX2_0_15_S2_HS68_HS95_FX2_16_31_S3_HS96_123_FX1_160_175_S4_HS100_127_FX1_176_191
                                                                           FXHS, FX1 or FX2-16          Two crate       MX, EX
   FVLB2_S1_HS64_91_FX2_0_15_S2_HS68_HS95_FX2_16_31_S3_HS96_123_FX2_32_47_S4_HS100_127_FX2_48_63
                                                                           FXHS, FX1 or FX2-16          Two crate       MX, EX
   FVLB2_S1_HS64_91_FX2_0_11_32_43_S2_HS68_95_FXn_16_31_S3_HS96_123_FX2_512_523_FXn_36_47_S4_HS100_127_FXn_128_143
   (default setup for s50016 mix configuration of FX1, FX2-16 and FX2-32)
                                                                           FXHS, FX1 or FX2-16          Two crate       MX, EX

 * Adapterboard object name format:

      <FVLB2>_Site<n>_<XSeries>_<FirstChan>_<LastChan>[_<FirstChan>_<LastChan>]* ...

         Where: FVLB2     =  FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               HS
                FirstChan =  The first channel of the site for corresponding XSeries board
                LastChan  =  The last  channel of the site for corresponding XSeries board

      The "Site<n>_<XSeries>_<FirstChan>_<LastChan>[_<FirstChan>_<LastChan>]*" clause is repeated for supported site.

4) Program history
04/15/2010  NR  Rev 6 - Output searches enabled by Tom.
03/31/2010  NR  Rev 5 - Original released to SQA
