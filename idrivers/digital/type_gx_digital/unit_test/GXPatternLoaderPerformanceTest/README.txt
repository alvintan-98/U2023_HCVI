HUT's
-----
GXPatternLoader1Site64PinsHUT.ut
GXPatternLoader2Sites64PinsHUT.ut
GXPatternLoader3Sites64PinsHUT.ut
GXPatternLoader30Sites64PinsHUT.ut
GXPatternLoader30Sites32PinsHUT.ut
GXPatternLoader30Sites16PinsHUT.ut
GXPatternLoader30Sites8PinsHUT.ut
GXPatternLoader30Sites4PinsHUT.ut
GXPatternLoader30Sites2PinsHUT.ut
GXPatternLoader30Sites1PinHUT.ut
or run all the above .ut's with: RunGXPatLoadPerfHuts 

GXPatternLoaderMemTest128MegHUT.ut
GXPatternLoaderMemTest256MegHUT.ut


  
  ===============================================================================
  Purpose: Measures pattern load time, for different number of sites, different number of 
           pins and different pattern sizes. One can tell the number of sites and number of 
           pins per site from the name of the .ut executable. The 10 .ut's can be run by
           themselves or together using "RunGXPatLoadPerfHuts" shell script.

           New tests added to Test filling pattern memory for 128M and 256M GX boards.
           GXPatternLoaderMemTest128MegHUT.ut and GXPatternLoaderMemTest256MegHUT.ut

  History:
  Date:             Name            Description of change
  ================= =============== =====================================================
  Mar 31, 2016      KK              Added Pattern Load Time (U5.1.X) for future reference
  Nov  6, 2015      GLT             Update to add new HUTs to test filling the memory
  Apr 14, 2015      KG              Updated .una file to use Standard cal
  Feb  3, 2015      Kui Gong        Initial release


  Test:  GXPatternLoaderPerformanceTest 
  Supported Tester Model: DMDx with one or more GX boards

    Required HW: one or more GX boards with fully populated 3 segments.
    Required Load Board Name: None
    Associated Adapter Boards:
	       AutoConfig_64pins_1site,
	       AutoConfig_64pins_2sites,
	       AutoConfig_64pins_3sites,
	       AutoConfig_64pins_30sites,
	       AutoConfig_32pins_30sites,
	       AutoConfig_16pins_30sites,
	       AutoConfig_8pins_30sites,
	       AutoConfig_4pins_30sites,
	       AutoConfig_2pins_30sites,
	       AutoConfig_1pin_30sites
    Simulation Supported: No.

  Instructions: Execute "RunGXPatLoadPerfHuts" from command line.


  Test:  GXPatternLoaderMemTest128MegHUT.ut
  Supported Tester Model: DMDx with one or more GX 128M boards

    Required HW: one or more GX 128M boards with fully populated 3 segments.
    Required Load Board Name: StingerLoopBack
  Instructions: Execute GXPatternLoaderMemTest128MegHUT.ut from command line.


  Test:  GXPatternLoaderMemTest256MegHUT.ut
  Supported Tester Model: DMDx with one or more GX 256M boards

    Required HW: one or more GX 256M boards with fully populated 3 segments. The AdapterBoard
                 is setup to test the first GX board (it uses @Slot0), it is expecting the first
                 GX board to be a 256M board.

    Required Load Board Name: StingerLoopBack
  Instructions: Execute GXPatternLoaderMemTest256MegHUT.ut from command line.



Pattern Descriptions:

DIG0FailingPat.uno.gz  PatternType = Logic Pattern, NumVecs = 56
DIG008KVecPat1.uno.gz, PatternType = Logic Pattern, NumVecs = 8192
DIG01MegVecPat1.uno.gz, PatternType = Logic Pattern, NumVecs = 1048576
DIG008MegVecPat1.uno.gz, PatternType = Logic Pattern, NumVecs = 8388608
DIG016MegVecPat1.uno.gz, PatternType = Logic Pattern, NumVecs = 16777216
DIG032MegVecPat1.uno.gz, PatternType = Logic Pattern, NumVecs = 33554432
ScanPat_3Chains_1.uno.gz, PatternType = Scan Pattern, NumVecs = 3072, NumScanVecs = 576, ScanMode = 0
ScanPat_3Chains_2.uno.gz, PatternType = Scan Pattern, NumVecs = 3145728, NumScanVecs = 589824, ScanMode = 0
ScanPat_3Chains_3.uno.gz, PatternType = Scan Pattern, NumVecs = 6291456, NumScanVecs = 1179648, ScanMode = 0
ScanPat_8Chains_1.uno.gz, PatternType = Scan Pattern, NumVecs = 3072, NumScanVecs = 576, ScanMode = 1
ScanPat_8Chains_2.uno.gz, PatternType = Scan Pattern, NumVecs = 3145728, NumScanVecs = 589824, ScanMode = 1
ScanPat_8Chains_3.uno.gz, PatternType = Scan Pattern, NumVecs = 6291456, NumScanVecs = 1179648, ScanMode = 1
ScanPat_16Chains_1.uno.gz, PatternType = Scan Pattern, NumVecs = 3072, NumScanVecs = 576, ScanMode = 2
ScanPat_16Chains_2.uno.gz, PatternType = Scan Pattern, NumVecs = 3145728, NumScanVecs = 589824, ScanMode = 2
ScanPat_16Chains_3.uno.gz, PatternType = Scan Pattern, NumVecs = 6291456, NumScanVecs = 1179648, ScanMode = 2
ScanPat_30Chains_1.uno.gz, PatternType = Scan Pattern, NumVecs = 3072, NumScanVecs = 576, ScanMode = 3
ScanPat_30Chains_2.uno.gz, PatternType = Scan Pattern, NumVecs = 3145728, NumScanVecs = 589824, ScanMode = 3
ScanPat_30Chains_3.uno.gz, PatternType = Scan Pattern, NumVecs = 6291456, NumScanVecs = 1179648, ScanMode = 3

|==================================================================================================================================|
| Pattern            |                                AdapterBoard(Sites/Pins) - Pattern Load Time in Seconds                      |
|==================================================================================================================================|
|                    | S_1/P_64 | S_2/P_64 | S_3/P_64 | S_30/P_64| S_30/P_32| S_30/P_16| S_30/P_8 | S_30/P_4 | S_30/P_2 | S_30/P_1 |
|==================================================================================================================================|
| DIG008KVecPat1     |  0.25500 |  0.25525 |  0.25683 |  0.26050 |  0.12970 |  0.06935 |  0.03905 |  0.02410 |  0.01605 |  0.01246 |
| DIG008MegVecPat1   | 28.90997 | 29.36401 | 29.77954 | 33.83199 | 21.35622 | 14.73175 | 11.38014 |  9.71067 |  8.87401 |  8.44748 |
| DIG016MegVecPat1   | 57.63193 | 58.53644 | 59.33678 | 67.45690 | 42.60765 | 29.41725 | 22.75843 | 19.42474 | 17.74331 | 16.99370 |
| ScanPat_3Chains_1  |  0.01766 |  0.01841 |  0.01882 |  0.02337 |  0.01584 |  0.01244 |  0.01084 |  0.00796 |  0.00553 |  0.00504 |
| ScanPat_3Chains_2  | 10.26641 | 10.57194 | 10.80404 | 13.08234 |  9.45550 |  8.68554 |  6.40360 |  5.79740 |  3.64417 |  3.37808 |
| ScanPat_3Chains_3  | 20.54268 | 21.23241 | 21.59675 | 26.27305 | 18.83187 | 16.89315 | 12.43032 | 11.91671 |  7.27044 |  6.74387 |
| ScanPat_8Chains_1  |  0.02437 |  0.02511 |  0.02578 |  0.03493 |  0.02649 |  0.02408 |  0.01533 |  0.01056 |  0.00862 |  0.00819 |
| ScanPat_8Chains_2  | 16.65157 | 17.01794 | 17.32322 | 20.96853 | 17.89204 | 16.44920 | 10.00285 |  6.93558 |  5.87120 |  5.75535 |
| ScanPat_16Chains_1 |  0.03407 |  0.03501 |  0.03582 |  0.04709 |  0.04133 |  0.02355 |  0.01393 |  0.01054 |  0.00890 |  0.00788 |
| ScanPat_16Chains_2 | 25.93708 | 26.35075 | 26.72140 | 31.74449 | 28.63376 | 16.43260 |  9.95503 |  6.90000 |  5.88120 |  5.72674 |
| ScanPat_30Chains_1 |  0.05299 |  0.05494 |  0.05578 |  0.07254 |  0.04007 |  0.02397 |  0.01434 |  0.01000 |  0.00842 |  0.00902 |
| ScanPat_30Chains_2 | 44.10069 | 44.76377 | 45.71394 | 51.74775 | 28.71132 | 16.52436 | 10.00540 |  6.99248 |  5.89657 |  5.88682 |
|==================================================================================================================================|
| S_1, S_2, S_3       : (1/2/3 sites/board)                                                                                        |
| S_30                : (3 sites/board)     : The data represents time for 12 sites                                                |
|==================================================================================================================================|
| Host                : ca-sqa-dmdx1                                                                                               |
| CPU Type            : PCD2                                                                                                       |
| Baseline            : U5.1.X_03_08_2016                                                                                          |
| Number of GX Boards : 4                                                                                                          |
|==================================================================================================================================|
 








