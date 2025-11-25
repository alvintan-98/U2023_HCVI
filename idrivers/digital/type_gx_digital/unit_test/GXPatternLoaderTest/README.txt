HUT's
-----
GXPatternLoaderTestHUT.ut

  Purpose: Test parallel pattern load under different scenarios. Modifies
           the patterns and executes a burst to cause the pattern to load.
           Verifies functional pass and verifies the pattern pattern memory
           against known good pattern memory images.

  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  June 20, 2014     Jennifer Luo    Initial release for single site HUT
  SEPT 25, 2014     GLT             Modified to add TestPattern to cause the pattern load and verify the patterns
                                    pass a functional test.
  DEC  11, 2014     GLT             Updated to add a pattern with 7 blocks, to catch a problem with the translator
                                    incorrectly determing the blocking of the pattern file.
  Jan  20, 2015     GLT             Updated the test to combine GXKapLoaderTest and GXPatternLoaderTest into one HUT.
                                    Also updaed to use UnitTestSetupObjects instead of SetupEntryObjects. Removed
                                    ClearPatternMemory, DumpPatternMemory, DumpDSPMemory to use the methods from
                                    GX_PatternLV. Also modified to use 3 segments (3 sites, 32 pins per site).
  Apr 14, 2015      KG              Updated .una file to use Standard cal			
  Jan 27, 2016      Niraj           Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

  Supported Tester Model: DMDx with one GX board having fully populated 3 segments.

    Required HW: a GX board with fully populated 3 segments
          Site 1:  TCH   0 to  31
          Site 2:  TCH  64 to  95
          Site 3:  TCH  96 to 127
    Required Load Board Name: Stinger Odd/Even Loopback Adapter.
    Associated Adapter Board: No.
    Simulation Supported: No.

  Instructions: Execute GXPatternLoaderTestHUT.ut from command line.

  Connectivity issue check:
      As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
      In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
      If the connection test passes, it will continue to run rest of the HUT tests as normal.
      If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
      The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
      Always report connection issue to hardware engineering and steps taken to resolve them.

Pattern Descriptions:

    DIGFormats.uno          40 vectors with RPTi and LOOP_CPU
    DIGPat1.uno             1 vector
    DIGPat10k.uno           10K vectors             <ENDLOOP*> at the first vector of next block
    DIGPat128.uno           128 vectors
    DIGPat8kminus1.uno      8K-1 vectors
    DIGPat7Blocks.uno       51200 vectors
    JumpPatMS               577 vectors  Invoke the MSPG pattern
    MSDIAllFormatsJSRI      40 vectors.
    PatMS                   64 vectors MSPG pattern.
    GXKapPatTest            64 vectors
    GXPatKap                56 vectors
