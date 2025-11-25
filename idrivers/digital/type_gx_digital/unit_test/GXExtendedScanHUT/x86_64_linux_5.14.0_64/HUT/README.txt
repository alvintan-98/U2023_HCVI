HUT's
-----
GXScanPatternLoaderHUT.ut

  Purpose: Test extended scan pattern test. This test verifies that very large
           scan patterns can be loaded and run. The segment order table has a 24bit
           entry for the total number of scan elements (bits) in the pattern. This
           test verifies scan patterns that have more than 16777216 scan elements (bits)
           run correctly. (the segment order table was modified to add mulitple scan
           entries for these patterns SPR182118).

           Note: This has is not part of the SQA process, it contains very large scan
                 patterns which take about 40 minutes to compile.

  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  June 20, 2014     GLT             Initial release for single site HUT

  Supported Tester Model: one GX board having fully populated 3 segments.

    Required HW: a GX board with fully populated first two segments
          Site 1:  TCH   0 to  31
          Site 2:  TCH  64 to  95
          Site 3:  TCH  96 to 127
    Required Load Board Name: Stinger Odd/Even Loopback Adapter.
    Associated Adapter Board: No.
    Simulation Supported: No.
    
  Instructions: Execute GXExtentedScanHUT.ut from command line.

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

