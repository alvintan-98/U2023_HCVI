1) Test outline

This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program needs HS64 to HS127 installed in first cage
along with remaining digital boards installed in first cage.
This program does not support FXHV.

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 32 pins of FX digital (FX1, FX2-16 or FX2-32 and minimum of 32 pins of FXHS)
 * Adapterboard: FVLB2 only
 * FXHS in first cage is a must (as only they can run HFM mode patterns)

3) How to run

 1: Load the program
 2: Depress start
     * Due to the large amount of tests and test timeouts, execution time for this program is long.
     * The first execution runs focus calibration and should yield a pass (bin: "CalPass"); 
       any other result is considered a regression
     * Second & subsequent runs: should yield a pass (bin: "Pass"); any other result is considered
       a regression

    (**) Notes: * Only FVLB2 loadboards is supported as it uses the FXHS pogo interconnect.

   Loadboard                                                               Digital Types                Notes
   ----------------------------------------------------------------------  ---------------------------  ----------------------
   FVLB2_evX1248_evX1248						   FXHS, FX1 or FX2-16          One crate   LX, MX, EX
   (default setup for fully populated first create with HS)

4) Program history
04/06/2010  NR  Rev 5 - Additional fail coverage tests added by Bill Kordes
04/02/2010  NR  Rev 4 - Fail coverage tests added by Bill Kordes
03/31/2010  NR  Rev 3 - Original released to SQA
