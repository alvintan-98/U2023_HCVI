1) Test outline

This program is used in part to qualify the FX2 in 16 channel and 32 channel mode in MSDI. The 
program can run on FX1, FX2-16, FX2-32, and FXHS digital.

minimum OS > R15.4.X.WW20090921

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 32 pins of FX digital (FX1, FX2-16, FX2-32, or FXHS)
 * Adapterboard: FVLB2 or FVLB

3) How to run

 * Load the program
 * Depress start
     * The first execution runs focus calibration and should yield a pass (bin: "PassCalibration"); 
       any other result is considered a regression
     * Second & subsequent runs: should yield a pass (bin: "Pass"); any other result is considered
       a regression
 * Select each of the appliable adaptorboards depending on tester configuration and
   FVLB1 vs. FVLB2

     Adaptorboard object
     -------------------
     a)FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096
     b)FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160
     c)FVLB1_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384
     
     d)FVLB2_Site1_FX2_0512_Site2_FX2_0640_Site3_FX2_0768_Site4_FX2_0896
     
     e)FVLB2_Site1_FXHS_0000_Site2_FXHS_0096_Site3_FXHS_0192_SITE4_FXHS_224
     
     f)FVLB2_Site1_FXn_0000_Site2_FX2_0544_Site3_FXn_0064_Site4_FX2_0608
     
     g)FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXHS_0064_Site4_FXHS_0096 

     h)FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096
     i)FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160
     j)FVLB2_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384 
     
     
 
 (note: The FVLB1 designation indicates FVLB loadboard and FVLB2 disignation indicates FVLB2 loadboard usage)

 
4) Criteria for this program to be considered successsful in an SQA investigative Pass.

This testcase must be run on the following exsisting testers or similar configurations:

Tester              Digital Configuration                       adaptorboard object to run
------              ---------------------                       --------------------------
S40010              All FX2 Digital Hardware                    d,f
FX2 Norwood         All FX1 Digital Hardware                    h,i,j  
FX2 Milpitas        FX2 and FXHS mixed configuration            e,g
SQALX or S50016     ALL FX1 Digital Hardware limited Pincount   a,b,c

note: in some cases not all sites will load however you should be able to successfully test the sites that do load. 

In the event that tester resources don't allow adaptor board object to load, that adaptor board object maybe skipped.
However if the adaptor board is normally loadable on that tester you must record the absence of the adapotor board
object being run in the spreadsheet.

04/13/2011:
Bring updated PGM/FXCheckout.eva from ENG with a new subflow added to responed the customer SPR133512.
Please note the following 2existing issues with FX2/FXHS type:
1. TR_Test failure will be investigated/fixed with SPR134773 
2. VLSI_VTT failure will be investigated/fixed with SPR133702



