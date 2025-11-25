--------------------------------------------------------------------------------
===== How To Run =====
1. Load the program "Histogram_SQA.eva" under PGM directory on EX tester type.
2. Start the program.
3. Check the bintool and if failure happen, then turn on the
   datalog and check the dataviewer for failure analysis.
4. In order to try the different loadbord, please reload the program
   and change the adapter board to different one before the first start
   and run/verify the passing result.

--------------------------------------------------------------------------------
===== Requirement =====
1. This RTH SQA program is for EX tester type.
2. Hardware baseline >= 4
3. It does not need any loadboard.
4. The used digital channels are from 0 to 31.
5. The single site program takes about 120 seconds. After this it takes about 50s.(Non-debug build)
--------------------------------------------------------------------------------
===== History =====
02/05/2009 - Archie Kim   -  R15.2.X.SJ20080922 ok
02/05/2009 - Archie Kim   -  R15.3.0 ok on FX alpha1 tester.
03/17/2009 - Henk Zantman -  Changed the default loadboard from Histogram_2_site_adb to 
                             Histogram_2_site_maxim. The new adapterboard uses a non
                             sequential pin order for site 2.



