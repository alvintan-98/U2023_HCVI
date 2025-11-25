HUT's
-----
GXScanPatternLoaderSingleSiteHUT.ut

  Purpose: Test scan pattern loading for scan patterns which use more than
           64 pins per site.  This test has two sub tests:
  
           1. GXBroadsideScanPatTest:

           Test scan pattern load for full 64 channels on a single segment 
           as scan channels with use of firmware x8 mode decompression 
           engine. Modifies the patterns and executes a burst to cause the
           pattern to load. Verifies functional pass and verifies the pattern
           pattern memory against known good pattern memory images.

           2. GXScanPatternLoaderDSPGX4X8Test

           Test multiple blocks scan pattern load with 32 scan channels
           on single segment when x4 mode firmware decompression engine
           is applied on both first and second segments. Modifies the patterns
           and executes a burst to cause the  pattern to load. Verifies functional
           pass and verifies the pattern pattern memory against known good pattern
           memory images. 

  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  Jan  20, 2015     GLT             Created test by combining GXBroadsideScanPatternLoaderHUT and GXScanPatternLoaderDSPGX4X8ModeHUT.
                                    Both of these HUTS can only have one site per board because the use more than 64 pins. As part of
                                    the updates I also changed the SetupEntryObjects to UnitTestSetupObjects, removed methods to
                                    ClearPatternMemory, DumpPatternMemory and DumpDspMemory (these have all be moved into the GX_PatternLV
                                    object.
  Apr 14, 2015      KG              Updated .una file to use Standard cal
  Jan 27, 2016      Niraj           Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
  
  Supported Tester Model: one GX board having fully populated 3 segments.

    Required HW: a GX board with fully populated 3 segments
                 TCH   0 to   63
                 TCH  64 to  127
                 TCH  128 to 191
    Required Load Board Name: Stinger Odd/Even Loopback Adapter.
    Associated Adapter Board: No.
    Simulation Supported: No.

  APIs Used:
  
    DIGITAL.SetTimeout
    DIGITAL.Connect
    DIGITAL.ExecutePattern
    
  Instructions: Execute GXScanPatternLoaderSingleSiteHUT.ut from command line.
    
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
    BroadsideScanPat.uno                      64                   64                    128            6           768
    ScanPat_30Chains.uno                      30                   30                    128            6           768
    ScanPat_30Chains_48K.uno                  30                   30                     8K            6           48K
    
Items to test

    x4 mode partial scan block load on two segments
    x4 mode multiple scan blocks load on two segments
 
   










