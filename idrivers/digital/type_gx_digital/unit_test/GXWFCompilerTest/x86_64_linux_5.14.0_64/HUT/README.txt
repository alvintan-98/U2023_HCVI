List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. GXWFCompilerTestHUT.ut

   Purpose: Functionally test the features of the GX WFCompiler.

   Owner:   Mark Deome
   Created: 05-27-2014

   History:
   Date:        Name    Description of change                   
   ================================================
                        Initial release.
   01/21/2016   Niraj   Removed *_16TCH_* version of altrenative test program for manaul verification on 16TCHH board bring-up, as they are no longer needed.
   11/11/2015   Niraj   Added *_16TCH_* version of alternative test programs for manual verification on 16TCH board bring-up.
                        These additional test programs are not copied to HUT directory by default.
                        These additional test programs needs to be kept in sync with GXWFCompilerHUT.una and select adapterboard with different 16 pin enabled at a time.
   01/05/2016   Mark    Added Clock Idle tests.
   01/26/2016   Niraj   Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

   Supported Tester Model: DiamondX with GX1 instruments

        Required HW: At least one PHX_GX1 board with SPEARs for all 192 channels
        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: 
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

    Features Tested:

        Mixed Tests:
            PinModes:
                Drive (Low, High, Off, On, Pattern)
                Compare (Pattern, Mask) 
                Load (Off, Vtt, RLoad) (Note: RLoad implemented with Vtt because RLoad is not supported on original SPEAR)
                PowerMode (High Speed, High Voltage)
                Clock (T0)
            Waveforms:
                NRZ, RZ, RO, RC, CLK, CLKC, Edge, Mask, Events
            Tests:
                For even pins driving odd pins (Even tests) and for odd pins driving even pins (Odd tests):
                    SimpleFunc (Single timeset, test for pass)
                    MultiFunc (Three timesets, test for pass)
                    ExpectFail (Three timesets, each pin fails once per timeset at different locations)
                    MaskFails (Three timesets, some pins with SetTestPins masking applied)
                    MultiSearchDrive (Three timesets, per pin search of drive edges)
                    MultiSearchCompare (Three timesets, per pin search of compare edges)
                    SSOffPass (Three timesets, verify StoredStates disabled)
                    SSOnPass1 (Three timesets, verify execution during StoredState creation)
                    SSOnPass2 (Three timesets, verify execution after StoredState creation)
                    SSOffPass (Three timesets, verify failing timing with StoredStates disabled)
                    SSOnPass1 (Three timesets, verify failing timing with execution during StoredState creation)
                    SSOnPass2 (Three timesets, verify failing timing with execution after StoredState creation)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)

        Clock Idle Tests:
            PinModes:
                Drive (Off, Pattern)
                Compare (Pattern)
            Waveforms:
                RZ, RO, RC, CLK, CLKC, Edge
            Tests:
                For even pins driving odd pins (Even tests) and for odd pins driving even pins (Odd tests):
                    Even Idle Test
                    Odd Idle Test
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)

        Low Jitter Clock (LJC) Tests:
            Drive with T0 - C3 clocks, measure with TMU Frequency Counter.
            PinModes:
                Clock (T0, C0, C1, C2, C3) (C0 - C3 = Low Jitter Clock feature).
            Waveforms:
                NRZ, CLK
            Tests:
                LJCCat1 (T0 = 10MHz, C0 = 10MHz, C1 = 625KHz, C2 = 312.5KHz, C3 = 156.25KHz)
                LJCCat2 (T0 = 25MHz, C0 = 6.25MHz, C1 = 3.125MHz, C2 = 12.5MHz, C3 = 25MHz)
                LJCCat3 (T0 = 12.5MHz, C0 = 12.5MHz, C1 = 195.3125KHz, C2 = 3.125MHz, C3 = 781.25MHz)
            HW References:
                Frequency Counters (TMU)

        Multiple Time Domain (MTD) Tests:
            Three Domains at Ratios of 3, 4, and 5.
            PinModes:
               Drive, Compare, VTT, T0
            Waveforms:
               NRZ, CLK
            Tests:
               MTD1E (Drive with even pins, compare with odd pins).
               MTD1O (Drive with odd pins, cmopare with even pins).
            HW References:
                Fail counters and Frequency Counters (TMU).

        Driver Statements used:
            DIGITAL.TestPattern
            DIGITAL.Connect
            DIGITAL.SetTimeout
            DIGITAL.ReadCounter
            DIGITAL.ExecuteSearch
            DIGITAL.ReadSearchResult
            DIGITAL.Disconnect
            DIGITAL.SetDriveMode
            DIGITAL.StartPattern
            DIGITAL.WaitForPattern
            TMU.MeasureFrequencyByCount

        Object Access Statements used:
            Search constructor
            Search::SetAxis
            Search::Execute
            Search::GetValue
            Search::Restore
            PatternSetup constructor
            PatternSetup::SetActivePins

        Built In Functions used:
            TIME.QueueDelay
            TIME.Wait

               
    Instructions: Execute GXWFCompilerTestHUT.ut from command line.

    Connectivity issue check:
        As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
        In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
        If the connection test passes, it will continue to run rest of the HUT tests as normal.
        If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
        The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.
