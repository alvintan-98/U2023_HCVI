List each HUT and AUT in this directory separately in this file:

Required load board for the listed below HUTs:
       1  GX1ConnectStateHUT.ut    : Stinger Odd/Even Loopback Adapterx

HUT's
-----
1  GX1ConnectStateHUT.ut

   Purpose:  Test FPGA connect States for GX1 PMU and DCL (connect and disconnect).
             Use PPMU or DCL from even channels to force voltage and PPMU from 
             odd channels to measure the voltage. Repeat the tests with
             reversing the roles between the even and odd channels to force
             and measure.

   Owner: Anthony Thongkham
   Created: June 3, 2015

   History:
   Date:        Name                Description of change       
   ======================================================
   Jun  3 2015  Anthony Thongkham   Initial release.
   Jan 27 2016  Niraj               Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   Feb 16 2016  Anthony Thongkham   Added SotEotTest to test the synchronization
                                    between the caches and hardware values in 
                                    SOT and EOT. 

   Supported Tester Model: DiamondX with GX1 instrument.

        Required HW: GX1 board.

        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: AdpaterBoard_SlotNSeg1_3EvOddAllPins
        Simulation Supported: No

   API's Tested:
     Connect (DCL and PMU)
        DIGITAL.Connect
        DIGITAL.Disconnect
        DIGITAL.GetConnectState
        VI.Connect
        VI.Disconnect
        VI.ConnectDZ
        VI.Gate
        VI.GetConnectPath
        VI.GetConnectMode
      Levels (DCL)
        DIGITAL.SetVih
        DIGITAL.SetVil
        DIGITAL.SetVref
        DIGITAL.SetDriveMode
        DIGITAL.SetLoadMode
        DIGITAL.GetVih
        DIGITAL.GetVil
        DIGITAL.GetVref
        DIGITAL.GetDriveMode
        DIGITAL.GetLoadMode
      Force (PMU)
        VI.Force
        VI.ForceV
        VI.GetForceV
      Measure (PMU)
        VI.StartMeasure
        VI.ReadMeasureAverage
        VI.InitializeMeasure
        VI.ClearMeasurements
        VI.SetMeasureMethod
      
   Instructions: run GX1ConnectStateHUT.ut on tester
     There should be no error messages. All tests must pass.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
