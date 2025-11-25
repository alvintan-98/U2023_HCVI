List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. GXHWMSTestHUT.ut

   Purpose: Functionally test the Hardware Multisite features of the GX WFCompiler.

   Owner:   Mark Deome
   Created: 09-09-2014

   History:
   Date:        Name    Description of change                   
   ================================================
   09/09/2014   Mark    Initial release.
   01/26/2016   Niraj   Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   09/07/2022   azunino Added SYS.ConnectSyncRef() and SYS.DisconnectSyncRef() so the SYSTRIGIN pin is properly 
                        connected and SYS.ReadTriggerState() and SYS.ClearTrigger() have context. See SPR188333.

   Supported Tester Model: DiamondX with GX1 instruments

        Required HW: At least one PHX_GX1 board with SPEARs for all 192 channels
        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: 
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

    Features Tested:

        GXBasicFunc Tests:
            Even pins driving odd pins. Basic functional test to insure tester
            is an appropriate reference.
            PinModes:
                Drive, Compare, VTT, T0
            Waveforms:
                NRZ, Edge, Mask
            Tests:
                BasicFunc1 (Single timeset, test for pass)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)

        
        GXHWMS Tests:    
            Even pins driving odd pins. Test in HWMS mode with a match
            pattern that is designed to converge after different match
            loops per site. Verify the end cycle counts are different
            per site with running separate and are the same cycle counts
            when running synchronized.
            PinModes:
                Drive, Compare, VTT, T0
            Waveforms:
                NRZ, Edge, Mask
            Tests:
                HWMSBurst (Each site / segment separate)
                GlobalBurst (Each site / segment synchronized)
            HW References:
                Test Counters (ReadCounter)

        GXHWMSSyncReference Tests:
            Even pins driving. Test trigger logs in HWMS mode to insure
            triggers are different per site when running separate and are
            the same when running synchronized.
            PinModes:
               Drive, Compare, VTT, T0
            Waveforms:
               NRZ, CLK
            Tests:
               HWMSSyncBurst (Each site / segment separate)
               GlobalSyncBurst (Each site / segment synchronized)
            HW References:
                Trigger logs (ReadTriggerState)

   Instructions: Execute GXHWMSTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
