List each HUT and AUT in this directory separately in this file:

There are two HUTs for GX1 PPMU. Each one use with differen loadboards
Required load board for the listed below HUTs:
       1  viGxPpmuEvOdHUT.ut    : Stinger Odd/Even Loopback Adapter
       2  viGxPpmuMeasureHUT.ut : DMDx GX1 PPMU jig board
For running 16 pins tests,  set OperatorVariable exec16pins = TRUE (by default)
For running 192 pins tests, set OperatorVariable exec16pins = FALSE

HUT's
-----
1  viGxPpmuEvOdHUT.ut

   Purpose:  Test  measurement VI APIs on DiamondX GX1 PPMU
             Tested FV/MI mode in remote sense mode connection
             Tested resistive load mode

   Owner: Karen Sahakyan
   Created: June 4, 2014

   History:
   Date:        Name          Description of change       
   ================================================
   June  4 2014 Karen Sahakyan      Initial release.
   Feb   4 2015 Karen Sahakyan      Added testing resistive load mode
                                    Added support for testing 16 pins or 192 pins
   Mar   3 2015 vkurkchi            Replace SetupEntryObject with UnitTestSetupObjects
   Jan  27 2016 Niraj               Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

   Supported Tester Model: DiamondX with GX1 instrument.

        Required HW: GX1 board.

        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: AdpaterBoard_SlotNSeg1_3EvOddAllPins
        Simulation Supported: No

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/vi/apps/VI.h

     Connect
        VI.Connect(pins,VI_TO_DUT,VI_MODE_REMOTE);
     Force
        VI.ForceV
     Measure
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.InitializeMeasure
       VI.StartMeasure
       VI.ReadMeasureAverage
    Digital API
      DIGITAL.Connect
      DIGITAL.SetLoadMode
      DIGITAL.SetVref
      DIGITAL.Disconnect
      
   Instructions: run viGxPpmuEvOdHUT.ut on tester
     There should be no error messages. All tests must pass.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.

-----
2  viGxPpmuMeasureHUT.ut

   Purpose:  Test measurement VI APIs on DiamondX GX1 PPMU
             1 Tested Connect,Force,Clamp, Measure VI APIs
             2 FI/MV FV/MV and MV/FI modes are tested in locale mode connection
             3 Voltage clamp is tested
             4 DCTEST API for GX1 instrunent 

   Owner: Karen Sahakyan
   Created: June 4, 2014

   History:
   Date:        Name          Description of change       
   ================================================
   June  4 2014 Karen Sahakyan      Initial release.
   Feb   4 2015 Karen Sahakyan      Added 3 TESTs: SetMeasureSamples,VIConnectDisconnect,FVMVDCtest,ClampV
                                    Added support for testing 16 pins or 192 pins

   Supported Tester Model: DiamondX with GX1 instrument.

        Required HW: GX1 board.

        Required Load Board Name: DMDx GX1 PPMU jig board
        Associated Adapter Board: AdpaterBoard_SlotNSeg1_3PPMUJigAllPins
        Simulation Supported: No

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/vi/apps/VI.h
     Connect
        VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
        VI.Disconnect
     Force
       VI.Force
       VI.ForceV
     Measure
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureIAverage
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
    DCTEST API
      DCTEST.Setup
      DCTEST.Measure
      DCTEST.GetInfo
   Instructions: run viGxPpmuMeasureHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
