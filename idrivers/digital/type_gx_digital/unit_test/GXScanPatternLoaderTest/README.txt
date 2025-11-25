HUT's
-----
GXScanPatternLoaderHUT.ut

  Purpose: Test scan pattern load with different total scan lengths. 
           No burst is executed. The test program will evaluate
           the pattern memory against known good pattern memory images and
           then decide whether the test is pass or fail after pattern load
           is done.

  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  June 20, 2014     Jennifer Luo    Initial release for single site HUT
  SEPT 25, 2014     GLT             Modified to add TestPattern to cause the pattern load and verify the patterns
                                    pass a functional test.
  Jan  20, 2015     GLT             Updated the test to combine the following ScanPattern Load HUTS into a single HUT:

                                       GXScanPatternLoaderDSPGX2ModeTest, GXScanPatternLoaderDSPGX2X4ModeTest,
                                       GXScanPatternLoaderDSPGX4ModeTest, GXScanPatternLoaderDSPGX4X4ModeTest,
				       GXMultiBlockScanPatternLoaderTest, GXScanPatternLoaderTest

                                    Also updaed to use UnitTestSetupObjects instead of SetupEntryObjects. Removed
                                    ClearPatternMemory, DumpPatternMemory, DumpDSPMemory to use the methods from
                                    GX_PatternLV. Also modified to use 3 segments (3 sites, 32 pins per site).
  Apr 14, 2015      KG              Updated .una file to use Standard cal
  Jan 27, 2016      Niraj           Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

  Supported Tester Model: one GX board having fully populated 3 segments.

    Required HW: a GX board with fully populated first two segments
          Site 1:  TCH   0 to  31
          Site 2:  TCH  64 to  95
          Site 3:  TCH  96 to 127
    Required Load Board Name: Stinger Odd/Even Loopback Adapter.
    Associated Adapter Board: No.
    Simulation Supported: No.
    
  Instructions: Execute GXScanPatternLoaderHUT.ut from command line.

  Connectivity issue check:
      As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
      In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
      If the connection test passes, it will continue to run rest of the HUT tests as normal.
      If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
      The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
      Always report connection issue to hardware engineering and steps taken to resolve them.
  
Pattern Descriptions:
                                        Number of           Number of                               Scan        Total
    pattern name                        scan-in channel(s)  scan-out channel(s)     chain length    Vectors     scan length
    ==========================          ==================  ===================     ============    =========   ===========
    ScanPat.uno                                 3                   3                   128             6           768
    ScanPat_PartialScanBlock.uno                3                   3                  8192             1          8192
    ScanPat_MinScanLengthPerPattern.uno         3                   3                     8            16           128
    ScanPat_8Chains.uno                         8                   8                   128             6           768
    ScanPat_8Chains_48K.uno                     8                   8                    8K             6           48K
    ScanPat_24Chains.uno                       24                  24                   128             6           768
    ScanPat_24Chains_48K.uno                   24                  24                    8K             6           48K
    ScanPat_16Chains.uno                       16                  16                   128             6           768
    ScanPat_16Chains_48K.uno                   16                  16                    8K             6           48K
    ScanPat_30Chains.uno                       30                  30                   128             6           768
    ScanPat_30Chains_48K.uno                   30                  30                    8K             6           48K
    ScanPat_SingleBlock.uno                     3                   3                    8K             4           32K
    ScanPat_MultiScanBlock.uno                  3                   3                    8K            20          160K
     
Items to test

    scan setup
    partial scan block load (32K each block) 
    scan load boundary
    multiple scan patterns load
    DMA compressed parallel pattern load
    DMA compressed scan pattern load
    multi-site scan pattern load
    scan boundary load restriction
    minimum scan length per pattern
   
    x2/x4 mode partial scan block load using common x4 mode for scan pattern load
    x2/x4 mode multiple scan blocks load using common x4 mode for scan pattern load
    x4 mode partial scan block load
    x4 mode multiple scan blocks load
    single scan block load (32K block)
    multiple scan blocks load (32K each block)
