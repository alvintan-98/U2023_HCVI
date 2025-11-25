HUT's
-----
GXMtdPatternLoaderHUT.ut

  Purpose: Test MTD pattern loader operation. No burst is 
           executed. The test program will evaluate the pattern memory 
           against known good pattern memory images and then decide whether 
           the test is pass or fail after pattern load is done.

  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  July 22, 2014     Jennifer Luo    Initial release
  SEPT 25, 2014     GLT             Modified to add TestPattern to cause the pattern load and verify the patterns
                                    pass a functional test.
  JAN  16, 2015     GLT             Modified to remove SetupEntryObjects and to use UnitTestSetupObjects instead. Also
                                    removed local versions of DumpPatternMemory and ClearPatternMemory and switched to use
                                    version from GX_PatternLV object. Renamed gold files to be idepenent of load locations.				   
  Jan  26, 2016     Niraj           Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
  
  Supported Tester Model: DMDx with one GX board having fully populated three segments.

    Required HW: a GX board with fully populated three segments
                 
    Required Load Board Name: Stinger Odd/Even Loopback Adapter.
    Associated Adapter Board: No.
    Simulation Supported: No.

  Instructions: Execute GXMtdPatternLoaderHUT.ut from command line.

  Connectivity issue check:
      As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
      In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
      If the connection test passes, it will continue to run rest of the HUT tests as normal.
      If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
      The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
      Always report connection issue to hardware engineering and steps taken to resolve them.

Pattern Descriptions:

    MTD1_PatA               D_50M Pins on first segment 0~15
                            D_80M Pins on first segment 16~31
                            D_200M Pins on second segment 64~79
                            D_100M Pins on third segment 128~143

    MTD2_PatA               D_50M Pins on first segment 0~15
                            D_200M Pins on second segment 64~79
                            D_100M Pins on third segment 128~143
