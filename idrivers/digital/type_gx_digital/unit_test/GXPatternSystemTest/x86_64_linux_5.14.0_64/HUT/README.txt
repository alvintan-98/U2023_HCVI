EUT's
-----
GXPatternSystemEUT.ut

    APIs Tested:
        DIGITAL.ModifyRepeatCount(Label, CounterValue)
        DIGITAL.ModifyLoopCount(Label, CounterValue)
     
HUT's
-----
GXPatternSystemHUT.ut
GXPatternSystemHwmsHUT.ut

  Purpose: Test GX incremental pattern editing functionality. 
  
  History:
  Date:             Name            Description of change
  ================= =============== ===========================================
  Jan  21, 2016     Niraj           Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
  Apr  14, 2015     KG              Updated .una file to use Standard cal
  Jan  15, 2015     GLT             Modiified to test ModifyRepeatCounter and ModifyLoopCounter for 
                                    hardware mutisite (HWMS) using different values per site.
  June 20, 2014     Jennifer Luo    Initial release for single site HUT
  
  Supported Tester Model: one GX board having fully populated first two segments.
  
    Required HW: a GX board with fully populated 3 segments
    Required Load Board Name: Stinger Odd/Even Loopback Adapter
    Associated Adapter Board: No.
    Simulation Supported: No.
    
  APIs Tested:
        DIGITAL.ModifyRepeatCount(Label, CounterValue)
        DIGITAL.ModifyLoopCount(Label, CounterValue)
        DIGITAL.SetInvalidIntegerValue
        DIGITAL.SetInvalidFloatValue
        DIGITAL.SetTimeout 

  Instructions: Execute GXPatternSystemEUT.ut from command line.

  Connectivity issue check:
      As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
      In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
      If the connection test passes, it will continue to run rest of the HUT tests as normal.
      If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
      The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
      Always report connection issue to hardware engineering and steps taken to resolve them.
