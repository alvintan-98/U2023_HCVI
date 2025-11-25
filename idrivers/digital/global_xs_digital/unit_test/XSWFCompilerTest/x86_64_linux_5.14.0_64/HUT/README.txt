List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSWFCompilerTestHUT.ut

   Purpose: Tests the the different modes of the WFCompiler for X-series.

   History:
   Date:        Name    Description of change                   
   ================================================
   Jul 24, 2015 MD      Initial release.

        Supported Tester Models       : Any X series with the required FX digital pins
        Required HW                   : Atleast 1 FX1, FXHV, FXHS board or atleast 2 FX2 boards. Any combination.
        Required Load Board           : FVLB2
        Simulation Supported          : Yes but functionality is limited and it will pass only single time. Requires HW.

    Features Tested:

        FormatsUnX1:
            Unidirectional tests in evX1 (DataRatio 1)
            PinModes:
                Drive (On, Off)
                Compare (Pattern, Mask)
                Load (Off, ActiveLoad, VTT)
                Mux (None)
                Diff (None)
                Clock (T0)
            Waveforms:
                NRZ, RZ, RO, RC, CLK, Mask, Edge, Window
            Tests:
                SimpleFunc (Single timeset, test for pass)
                MultiFunc (Three timesets, test for pass)
                ExpectFail (Three timesets, each pin fails once per timeset at different locations)
                MaskFails (Three timesets, some pins with SetTestPins masking applied)
                MultiSearchDrive (Three timesets, per pin search of drive edges)
                MultiSearchCompare (Three timesets, per pin search of compare edges)
                AdjustTiming and AdjustPeriod
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        FormatsUnX2:
            Unidirectional tests in evX2 (DataRatio 2)
            PinModes:
                Drive (On, Off)
                Compare (Pattern, Mask)
                Load (Off, ActiveLoad, VTT)
                Mux (None)
                Diff (None)
                Clock (T0)
            Waveforms:
                NRZ, RZ, RO, RC, CLK, Mask, Edge, Window
            Tests:
                SimpleFunc (Single timeset, test for pass)
                MultiFunc (Three timesets, test for pass)
                ExpectFail (Three timesets, each pin fails once per timeset at different locations)
                MaskFails (Three timesets, some pins with SetTestPins masking applied)
                MultiSearchDrive (Three timesets, per pin search of drive edges)
                MultiSearchCompare (Three timesets, per pin search of compare edges)
                AdjustTiming and AdjustPeriod
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        FormatsBiX1:
            Bidirectional tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off, ActiveLoad, VTT)
                Mux (None)
                Diff (None)
                Clock (T0)
            Waveforms:
                NRZ, RZ, RO, RC, CLK, Mask, Edge, Window
            Tests:
                SimpleFunc (Single timeset, test for pass)
                MultiFunc (Three timesets, test for pass)
                ExpectFail (Three timesets, each pin fails once per timeset at different locations)
                MaskFails (Three timesets, some pins with SetTestPins masking applied)
                TestDash (verify dash period and alias)
                MultiSearchDrive (Three timesets, per pin search of drive edges)
                MultiSearchCompare (Three timesets, per pin search of compare edges)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        FormatsBiX2:
            Bidirectional tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off, ActiveLoad, VTT)
                Mux (None)
                Diff (None)
                Clock (T0)
            Waveforms:
                NRZ, RZ, RO, RC, CLK, Mask, Edge, Window
            Tests:
                SimpleFunc (Single timeset, test for pass)
                MultiFunc (Three timesets, test for pass)
                ExpectFail (Three timesets, each pin fails once per timeset at different locations)
                MaskFails (Three timesets, some pins with SetTestPins masking applied)
                TestDash (verify dash period and alias)
                MultiSearchDrive (Three timesets, per pin search of drive edges)
                MultiSearchCompare (Three timesets, per pin search of compare edges)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        ClocksX1:
            Clock tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off, ActiveLoad)
                Mux (None)
                Diff (None)
                Clock (T0, C0_Sync, C1_ASync)
            Waveforms:
                CLK, CLKC, Mask, Edge
            Tests:
                Functional (test for P/F)
                Edge Search T0 Sync
                Edge Search T0 ASync
                Edge Search T1 Sync
                Edge Search T1 ASync
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        ClocksX2:
            Clock tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off, ActiveLoad)
                Mux (None)
                Diff (None)
                Clock (T0, C0_Sync, C1_ASync)
            Waveforms:
                CLK, CLKC, Mask, Edge
            Tests:
                Functional (test for P/F)
                Edge Search T0 Sync
                Edge Search T0 ASync
                Edge Search T1 Sync
                Edge Search T1 ASync
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        StaticTests:
            PinModes:
                Drive (Pattern, Off, On, Low, High)
                Compare (Pattern, Mask)
                Load (ActiveLoad, HVTT)
                Mux (None, DualPin)
                Diff (None)
                Clock (T0)
            Waveforms:
                Nrz, Mask, Edge
            Tests:
                Functional (test for P/F)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffInputX1:
            Input differential tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off)
                Mux (None)
                Diff (None, Input)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffOutputX1:
            Output differential tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off)
                Mux (None)
                Diff (None, Output)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Pass (alternative levels)
                Test for Fail 1
                Test for Pass
                Test for Fail 2
                Test for Pass
                Test for Pass (restored levels)
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffBidirectX1:
            Bidirect differential tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (None)
                Diff (Bidirect)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Pass (alternative levels)
                Test for Fail 1
                Test for Pass
                Test for Fail 2
                Test for Pass
                Test for Pass (restored levels)
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffInputX2:
            Input differential tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off)
                Mux (None)
                Diff (None, Input)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffOutputX2:
            Output differential tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Off, On)
                Compare (Pattern, Mask)
                Load (Off)
                Mux (None)
                Diff (None, Output)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Pass (alternative levels)
                Test for Fail 1
                Test for Pass
                Test for Fail 2
                Test for Pass
                Test for Pass (restored levels)
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffBidirectX2:
            Bidirect differential tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (None)
                Diff (Bidirect)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Pass (alternative levels)
                Test for Fail 1
                Test for Pass
                Test for Fail 2
                Test for Pass
                Test for Pass (restored levels)
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        MuxBidirectX1:
            Mux mode tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (DualPin)
                Diff (None)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        MuxBidirectX2:
            Mux mode tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (DualPin)
                Diff (None)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffMuxBidirectX1:
            Mux and Diff tests in evX1 (DataRatio 1)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (DualPin)
                Diff (Bidirect)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Forced Fail
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
        DiffMuxBidirectX2:
            Mux and Diff tests in evX2 (DataRatio 2)
            PinModes:
                Drive (Pattern)
                Compare (Pattern)
                Load (Off)
                Mux (DualPin)
                Diff (Bidirect)
                Clock (T0)
            Waveforms:
                Rz, Edge
            Tests:
                Test for Pass
                Test for Forced Fail
                Test for Fail
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
            
    Driver Statements used:
            DIGITAL.TestPattern
            DIGITAL.Connect
            DIGITAL.SetTimeout
            DIGITAL.ReadCounter
            DIGITAL.ExecuteSearch
            DIGITAL.ReadSearchResult
            DIGITAL.AdjustTiming
            DIGITAL.AdjustPeriod
            DIGITAL.Disconnect
            DIGITAL.SetVil
            DIGITAL.SetVih

    Object Access Statements used:
            Search constructor
            Search::SetAxis
            Search::Execute
            Search::GetValue
            Search::Restore
            PatternSetup constructor
            PatternSetup::SetActivePins


    Instructions: Execute XSWFCompilerTestHUT.ut from command line.


