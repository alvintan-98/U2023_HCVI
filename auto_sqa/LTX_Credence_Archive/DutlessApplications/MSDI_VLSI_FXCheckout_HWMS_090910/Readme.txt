1) Test outline

This program is used in part to qualify the FX2 in 16 channel and 32 channel mode in MSDI. The 
program can run on FX1, FX2-16, FX2-32, and FXHS digital.

minimum OS > R15.3.1.P2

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
     a)FVLB1_FX_Site1_0000_Site2_0032_Site3_0064_Site4_0096
     b)FVLB1_FX_Site1_0000_Site2_0032_Site3_0128_Site4_0160
     c)FVLB1_FX_Site1_0000_Site2_0128_Site3_0256_Site4_0384
 
     d)FVLB2_FX1_FX2_Site1_0000_Site2_0032
 
     e)FVLB2_FX2_Site1_0000_Site2_0016_Site3_0032_Site4_0048
 
     f)FVLB2_FX_Site1_0000_Site2_0032_Site3_0064_Site4_0096
     g)FVLB2_FX_Site1_0000_Site2_0032_Site3_0128_Site4_0160
     h)FVLB2_FX_Site1_0000_Site2_0128_Site3_0256_Site4_0384
 
     i)FVLB2_FXHS_Site1_0000_FXHS_Site2_0096_FXHS_Site3_0192_FXHS_SITE4_224
     j)FVLB2_MIX_FX_Site1_0000_FX_Site2_0032_FXHS_Site3_064_FXHS_Site4_096
 
     k)TMP_FVLB1_FX_Site1_0096_Site2_0064_swapped
     l)TMP_FVLB2_FX2_Site1_0048_Site2_0032_swapped
     m)TMP_FVLB2_FX2_Site1_0064_Site2_0048_Site3_0016_Site4_0096_only23valid_s50026
     n)TMP_FVLB2_FX_Site1_0016_Site2_0192_Site3_0064_Site4_0096_onlys1valid_s50016
 
 (note: The FVLB1 designation indicates FVLB loadboard and FVLB2 disignation indicates FVLB2 loadboard usage)

 
4) Criteria for this program to be considered successsful in an SQA investigative Pass.

This testcase must be run on the following exsisting testers or similar configurations:

Tester              Digital Configuration                       adaptorboard object to run
------              ---------------------                       --------------------------
S40010              All FX2 Digital Hardware                    d,e,f,g,h,l,
FX2 Norwood         All FX1 Digital Hardware                    d,f,g,h,k  
FX2 Milpitas        FX2 and FXHS mixed configuration            i,j,m,n
SQALX or S50016     ALL FX1 Digital Hardware limited Pincount   a,b,c

note: in some cases not all sites will load however you should be able to successfully test the sites that do load. 

In the event that tester resources don't allow adaptor board object to load, that adaptor board object maybe skipped.
However if the adaptor board is normally loadable on that tester you must record the absence of the adapotor board
object being run in the spreadsheet.





