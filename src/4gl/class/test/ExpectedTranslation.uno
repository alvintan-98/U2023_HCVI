Unison:U1.0:S4.2;
__Test Norm_mode_cal {
    __Comment = "Calibration object for Mux mode tests.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Mask[1] = Typical_timing;
    __Entry[0] = Cal_levels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __TestMethod {
            __Name = FocusCalibration;
            CalibrationMode = __Expression { __String = "if (Execute_focus_cal, CalMode:Execute_Calibration, CalMode:Load_From_File)"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
}
__Test Comparator_tests1 {
    __Comment = "PEC comparator static tests.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Mask[1] = Typical_timing;
    __Entry[0] = Comparator_test_levels;
    __Entry[1] = DCL_relays_opened;
    __Exit[0] = DCL_relays_closed;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __Title = Vol_level1;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __Value = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = SearchTest;
            SearchAxis = __Expression { __String = "&Comparator_Low_Search_Axis"; }
            SearchSetupFunction = __Expression { __String = "&Comparator_low_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            StepResultFunction = __Expression { __String = "&Comparator_tests1_Vol_level1_StepResult"; }
            SearchAlgorithm = __Expression { __String = "SEARCH_ALGORITHM:SEARCH_BINARY"; }
            SimulatedPerPinMeasurements = __Expression { __String = "Volh_test_voltage.Min"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[1] = {
        __Title = Vol_level2;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __Value = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = SearchTest;
            SearchAxis = __Expression { __String = "&Comparator_Low_Search_Axis"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SearchSetupFunction = __Expression { __String = "&Comparator_tests1_Vol_level2_Setup"; }
            StepResultFunction = __Expression { __String = "&Comparator_tests1_Vol_level2_StepResult"; }
            SearchAlgorithm = __Expression { __String = "SEARCH_ALGORITHM:SEARCH_BINARY"; }
            SimulatedPerPinMeasurements = __Expression { __String = "Volh_test_voltage.Min + Volh_test_voltage.Typ"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[2] = {
        __Title = Voh_level1;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __Value = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = OutputSearchTest;
            SearchAxis = __Expression { __String = "&Comparator_High_Search_Axis"; }
            SearchSetupFunction = __Expression { __String = "&Comparator_high_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SearchPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
            SimulatedPerPinMeasurements = __Expression { __String = "Volh_test_voltage.Min + Driver_voltage_swing"; }
        }
    }
    __Block[3] = {
        __Title = Comparator_tests1_3;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __EnableExpression = __Expression { __String = ".Voh_level1.Result = TM_RESULT:TM_FAIL"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __Value = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = SearchTest;
            SearchAxis = __Expression { __String = "&Comparator_High_Search_Axis"; }
            SearchSetupFunction = __Expression { __String = "&Comparator_high_level2_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            StepResultFunction = __Expression { __String = "&Comparator_tests1_3_StepResult"; }
            SearchAlgorithm = __Expression { __String = "SEARCH_ALGORITHM:SEARCH_BINARY"; }
            SimulatedPerPinMeasurements = __Expression { __String = "Volh_test_voltage.Min + Volh_test_voltage.Typ + Driver_voltage_swing"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[4] = {
        __Title = Check_individual_pins;
        __EnableExpression = __Expression { __String = ".Comparator_tests1_3.Result = TM_RESULT:TM_FAIL"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __Value = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = SearchTest;
            SearchSetupFunction = __Expression { __String = "&Comparator_level_tests_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            StepResultFunction = __Expression { __String = "&Comparator_tests1_Check_individual_pins_StepResult"; }
            SearchAlgorithm = __Expression { __String = "SEARCH_ALGORITHM:SEARCH_BINARY"; }
        }
    }
}
__FunctionCall Comparator_tests1_Vol_level1_Setup {
    __Function = ExecuteSearchPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_low_thrd)"; }
    TestPins = __Expression { __String = "Tester_pins"; }
    DisablePatternDatalog = __Expression { __String = "TRUE"; }
}
__FunctionCall Comparator_tests1_Vol_level1_StepResult {
    __Function = SearchStepPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_low_thrd)"; }
}
__FunctionCall Comparator_tests1_Vol_level2_Setup {
    __Function = ExecuteSearchPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_low_thrd)"; }
    TestPins = __Expression { __String = "Tester_pins"; }
    DisablePatternDatalog = __Expression { __String = "TRUE"; }
}
__FunctionCall Comparator_tests1_Vol_level2_StepResult {
    __Function = SearchStepPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_low_thrd)"; }
}
__FunctionCall Comparator_tests1_Voh_level1_Setup {
    __Function = ExecuteSearchPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
    DisablePatternDatalog = __Expression { __String = "TRUE"; }
}
__FunctionCall Comparator_tests1_3_Setup {
    __Function = ExecuteSearchPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
    TestPins = __Expression { __String = "Tester_pins"; }
    DisablePatternDatalog = __Expression { __String = "TRUE"; }
}
__FunctionCall Comparator_tests1_3_StepResult {
    __Function = SearchStepPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
}
__FunctionCall Comparator_tests1_Check_individual_pins_Setup {
    __Function = ExecuteSearchPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
}
__FunctionCall Comparator_tests1_Check_individual_pins_StepResult {
    __Function = SearchStepPatterns;
    TestPatternBurst = __Expression { __String = "GetPatternBurst(Normal_mode_adapter_seq.Thread.Test_for_high_thrd)"; }
}
__Test Driver_impedance_tests_mine {
    __Comment = "This is just for testing the translato to Unison Ascii.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Entry[0] = Power_down;
    __Entry[1] = Drivers_on_low;
    __Entry[2] = DCL_relays_opened;
    __Exit[0] = Drivers_on_low;
    __Exit[1] = DCL_relays_closed;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __Title = Impedance_on_group_A;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            LevelsSetup = __Expression { __String = "&Driver_A_level"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
            CallAfterPreset = __Expression { __String = "&DCL_relays_B_opened_Call"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(1)"; }
            MakeBeforeBreakRelays = __Expression { __String = "if(NOT FALSE,VI_CONNECT_SEQUENCE:VI_NO_BREAK,if(FALSE,VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK,VI_CONNECT_SEQUENCE:VI_BREAK_BEFORE_MAKE))"; }
            SimulatedPerPinMeasurements = __Expression { __String = "500mV/50Ohm"; }
            TestPins = __Expression { __String = "Tester_A"; }
        }
    }
    __Block[1] = {
        __Title = PostProcessExprBlock0;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "FALSE"; }
        }
    }
    __Block[2] = {
        __Title = Impedance_on_group_B;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            LevelsSetup = __Expression { __String = "&Driver_B_level"; }
            CallAfterPreset = __Expression { __String = "&DCL_relays_A_opened_Call"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(2)"; }
            MakeBeforeBreakRelays = __Expression { __String = "if(NOT TRUE,VI_CONNECT_SEQUENCE:VI_NO_BREAK,if(TRUE,VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK,VI_CONNECT_SEQUENCE:VI_BREAK_BEFORE_MAKE))"; }
            SimulatedPerPinMeasurements = __Expression { __String = "500mV/50Ohm"; }
            TestPins = __Expression { __String = "Tester_B"; }
        }
    }
    __Block[3] = {
        __Title = PostProcessExprBlock2;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "TRUE"; }
        }
    }
    __Block[4] = {
        __Title = Calc_impedance;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_SERIAL"; }
            CallAtEnd = __Expression { __String = "&Driver_impedance_test_Call"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(3)"; }
            MakeBeforeBreakRelays = __Expression { __String = "if(NOT TRUE,VI_CONNECT_SEQUENCE:VI_NO_BREAK,if(FALSE,VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK,VI_CONNECT_SEQUENCE:VI_BREAK_BEFORE_MAKE))"; }
        }
    }
    __Block[5] = {
        __Title = PostProcessExprBlock4;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "TRUE->TestProgData.ExtendedDlog"; }
        }
    }
}
__Test Normal_mode_adapter_mine {
    __Comment = "Normal mode functional test with an adapter board.
              VX4 does not have RPTP feature";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Mask[1] = Typical_timing;
    __Entry[0] = Functional_levels;
    __Entry[1] = DCL_relays_opened;
    __Entry[2] = Set_indirect_register;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __Title = Single_vector_mode;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(0)"; }
            TestPins = __Expression { __String = "Tester_pins_pairs"; }
        }
    }
    __Block[1] = {
        __Title = PostProcessExprBlock0;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "FALSE"; }
        }
    }
    __Block[2] = {
        __Title = check_global_count;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            CallAfterSetup = __Expression { __String = "&Test_counters_adapter_Call"; }
        }
    }
    __Block[3] = {
        __Title = Continuous_mode;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(2)"; }
            TestPins = __Expression { __String = "Tester_pins_pairs"; }
        }
    }
    __Block[4] = {
        __Title = PostProcessExprBlock3;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "FALSE"; }
        }
    }
    __Block[5] = {
        __Title = check_Continuous_mode;
        __EnableExpression = __Expression { __String = "if(FALSE,FALSE,TRUE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            CallAtEnd = __Expression { __String = "&Test_continue_pattern_adapter_Call"; }
        }
    }
    __Block[6] = {
        __Title = LCR_microinstructions;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(4)"; }
            TestPins = __Expression { __String = "Tester_pins_pairs"; }
        }
    }
    __Block[7] = {
        __Title = check_LCR_microinstructions;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            CallAfterSetup = __Expression { __String = "&Test_count_after_LCR_pat_adapter_Call"; }
        }
    }
    __Block[8] = {
        __Title = Match_mode;
        __EnableExpression = __Expression { __String = "FALSE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(6)"; }
            TestPins = __Expression { __String = "Tester_pins_pairs"; }
        }
    }
    __Block[9] = {
        __Title = Dpm_normal;
        __EnableExpression = __Expression { __String = "if(NOT TRUE,TRUE,FALSE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(7)"; }
            TestPins = __Expression { __String = "Tester_pins_pairs"; }
        }
    }
}
__Test Frequency_tests_mine {
    __Comment = "Tests the frequency counter and the path to each tester channel.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Mask[1] = Typical_timing;
    __Entry[0] = No_loads;
    __Entry[2] = DCL_relays_opened;
    __Exit[0] = DCL_relays_closed;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __Title = Pin_verification;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FreqTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            HighLimits = __Expression { __String = "FRQ_limit.Max"; }
            LowLimits = __Expression { __String = "FRQ_limit.Min"; }
            MaxExpectedFrequency = __Expression { __String = "200MHz"; }
            MethodOfTest = __Expression { __String = "FREQ_TEST_METHOD_ENUM:SYNCHRONOUS"; }
            OverridePatternFails = __Expression { __String = "TRUE"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(1)"; }
            SampleSize = __Expression { __String = "1000000t"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[1] = {
        __Title = Asynchronous;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FreqTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            HighLimits = __Expression { __String = "0.5 / Per + 0.1%"; }
            LowLimits = __Expression { __String = "0.5 / Per - 0.1%"; }
            MaxExpectedFrequency = __Expression { __String = "200MHz"; }
            CallAtEnd = __Expression { __String = "&Continue_pat_Call"; }
            OverridePatternFails = __Expression { __String = "TRUE"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(2)"; }
            SampleSize = __Expression { __String = "1000000t"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[2] = {
        __Title = Higher_frequency;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FreqTest;
            ShowAdditionalArgs = __Expression { __String = "TRUE"; }
            HighLimits = __Expression { __String = "1.5 / Per + 0.1%"; }
            LowLimits = __Expression { __String = "1.5 / Per - 0.1%"; }
            MaxExpectedFrequency = __Expression { __String = "200MHz"; }
            MethodOfTest = __Expression { __String = "FREQ_TEST_METHOD_ENUM:ASYNCHRONOUS"; }
            CallAtEnd = __Expression { __String = "&Continue_pat_Call"; }
            OverridePatternFails = __Expression { __String = "TRUE"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(3)"; }
            SampleSize = __Expression { __String = "1000000t"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
}
__Test mem_test1 {
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_timing;
    __Entry[0] = Power_down;
    __Entry[1] = Drivers_on_low;
    __Entry[2] = DCL_relays_opened;
    __PortExpression[0] = __Expression { __String = ".Test_result.MemTest1 = TM_RESULT:TM_FAIL"; }
    __PortExpression[1] = __Expression { __String = ".Test_result.MemTest2 = TM_RESULT:TM_FAIL"; }
    __PortExpression[2] = __Expression { __String = ".Test_result.MemTest3 = TM_RESULT:TM_FAIL"; }
    __PortExpression[3] = __Expression { __String = ".Test_result.MemTest4 = TM_RESULT:TM_FAIL"; }
    __PortExpression[4] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = MemTest1;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = MemoryTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            BitMapMode = __Expression { __String = "COLLECT_MODE:COLLECT_RESET"; }
            EnableFailLogging = __Expression { __String = "TRUE"; }
            BitMapObject = __Expression { __String = "&BM1"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(1)"; }
            RedundancyResults = __Expression { __String = "&Mem1Red_Call"; }
            TestPins = __Expression { __String = "Tester_A"; }
        }
    }
    __Block[1] = {
        __Title = MemTest2;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = MemoryTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            BitMapMode = __Expression { __String = "COLLECT_MODE:COLLECT_ACCUMULATE"; }
            EnableFailLogging = __Expression { __String = "TRUE"; }
            BitMapObject = __Expression { __String = "&BM2"; }
            CallAfterSetup = __Expression { __String = "&Continue_pat_Call"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(2)"; }
            RedundancyResults = __Expression { __String = "&Mem2Red_Call"; }
            TestPins = __Expression { __String = "Tester_B"; }
        }
    }
    __Block[2] = {
        __Title = MemTest3;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = MemoryTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            EnableFailLogging = __Expression { __String = "TRUE"; }
            BitMapObject = __Expression { __String = "&BM3"; }
            CallAtEnd = __Expression { __String = "&Continue_pat_Call"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(3)"; }
            TestPins = __Expression { __String = "Tester_A"; }
        }
    }
    __Block[3] = {
        __Title = MemTest4;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = MemoryTest;
            ShowAdditionalArgs = __Expression { __String = "FALSE"; }
            EnableFailLogging = __Expression { __String = "TRUE"; }
            BitMapObject = __Expression { __String = "&BM4"; }
            TestPatternBurst = __Expression { __String = "GetPatternBurst(4)"; }
            TestPins = __Expression { __String = "Tester_B"; }
        }
    }
}
__Test IDDQPostTest1 {
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Mask[1] = Typical_levels;
    __Mask[2] = Typical_levels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = ".Result = TM_RESULT:TM_FAIL"; }
    __Block[0] = {
        __Title = IDDQ_PM14_CORE;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            ForcedVoltage = __Expression { __String = "7V"; }
            MaxAllowedCurrent = __Expression { __String = "7A"; }
            MaxExpectedCurrent = __Expression { __String = "3mA"; }
            MeasurementAverages = __Expression { __String = "100"; }
            MeasurementDelay = __Expression { __String = "10ms"; }
            MethodOfTest = __Expression { __String = "POWER_TEST_METHOD_ENUM:STATIC"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(16)"; }
            SetupRangeAfterPreset = __Expression { __String = "TRUE"; }
            SimulatedPerPinMeasurements = __Expression { __String = "50"; }
            TestPins = __Expression { __String = "Tester_A"; }
        }
    }
    __Block[1] = {
        __Title = PostProcessExprBlock0;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "FALSE"; }
        }
    }
    __Block[2] = {
        __Title = IDDQ_PM14_PDRAM;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            ForcedVoltage = __Expression { __String = "8V"; }
            MaxAllowedCurrent = __Expression { __String = "9A"; }
            MaxExpectedCurrent = __Expression { __String = "3mA"; }
            MeasurementAverages = __Expression { __String = "100"; }
            MeasurementDelay = __Expression { __String = "10ms"; }
            MethodOfTest = __Expression { __String = "POWER_TEST_METHOD_ENUM:STATIC"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(14)"; }
            SetupRangeAfterPreset = __Expression { __String = "TRUE"; }
            SimulatedPerPinMeasurements = __Expression { __String = "51"; }
            TestPins = __Expression { __String = "Tester_B"; }
        }
    }
    __Block[3] = {
        __Title = PostProcessExprBlock2;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "TRUE"; }
        }
    }
    __Block[4] = {
        __Title = IDDQ_PM14_IO;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            ForcedVoltage = __Expression { __String = "10mV"; }
            MaxAllowedCurrent = __Expression { __String = "6mA"; }
            MaxExpectedCurrent = __Expression { __String = "100uA"; }
            MeasurementAverages = __Expression { __String = "100"; }
            MeasurementDelay = __Expression { __String = "10ms"; }
            MethodOfTest = __Expression { __String = "POWER_TEST_METHOD_ENUM:STATIC"; }
            CallAtEnd = __Expression { __String = "&Continue_pat_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(8)"; }
            SetupRangeAfterPreset = __Expression { __String = "TRUE"; }
            SimulatedPerPinMeasurements = __Expression { __String = "49"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[5] = {
        __Title = PostProcessExprBlock4;
        __TestMethod {
            __Name = ExecuteExpression;
            Expression = __Expression { __String = "FALSE"; }
        }
    }
}
__Test Reset_relays1 {
    __Comment = "PEC power down.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Entry[0] = Power_down;
    __Exit[0] = EndTestDisplay;
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[1] = __Expression { __String = "IncCounter(1)"; }
    __Block[0] = {
        __Title = Disconnect_relays;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = Connections;
            PinControl = __Expression { __String = "ACTION_ENUM:DISCONNECT_FROM_DUT"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[1] = {
        __Title = Disconnect_relays1;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = Connections;
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
}
__Test Adapterboard_test1 {
    __Comment = "This object reads the Board Id PROM and lets the decision to whether an adapter board is plugged on the test head or not.  The Test object always return through port 0.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __Exit[0] = SetupLoadBoardSelection;
    __PortExpression[0] = __Expression { __String = "TRUE"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Board_test;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = BoardIDTest;
            IDParameter = __Expression { __String = "if(evConfig.DigitalType=Dig:FX1,BOARD_ID_PARAMETER_ENUM:PART_NUMBER,BOARD_ID_PARAMETER_ENUM:PART_NUMBER)"; }
            SimulatedValue = __Expression { __String = "Board_Id[0]"; }
        }
    }
    __Block[1] = {
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = BoardIDTest;
            SimulatedValue = __Expression { __String = "Board_Id[1]"; }
        }
    }
}
__Test Opens_Shorts1 {
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = ".Result = TM_RESULT:TM_FAIL"; }
    __Block[0] = {
        __Title = Shorts_STATIC_POS;
        __EnableExpression = __Expression { __String = "if(-500uA+1A > 0A,if(FALSE,FALSE,TRUE), if(FALSE,FALSE,TRUE) AND FALSE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            ForceValue = __Expression { __String = "-500uA+1A"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD::FORCE_I_MEAS_V"; }
            LocalTestSetup = __Expression { __String = "TRUE"; }
            LowClamp = __Expression { __String = "-Abs(-1.5V)"; }
            HighClamp = __Expression { __String = "Abs(-1.5V)"; }
            LowLimit = __Expression { __String = "-100mV"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[1] = {
        __Title = Shorts_STATIC_NEG;
        __EnableExpression = __Expression { __String = "if(-500uA+1A > 0A,if(FALSE,FALSE,TRUE), if(FALSE,FALSE,TRUE) AND FALSE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            ForceValue = __Expression { __String = "-500uA+1A"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD::FORCE_I_MEAS_V"; }
            LocalTestSetup = __Expression { __String = "TRUE"; }
            LowClamp = __Expression { __String = "-Abs(-1.5V)"; }
            HighClamp = __Expression { __String = "Abs(-1.5V)"; }
            HighLimit = __Expression { __String = "-100mV"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[2] = {
        __Title = Shorts_POS;
        __EnableExpression = __Expression { __String = "if(-500uA+1A > 0A,if(FALSE,FALSE,TRUE), if(FALSE,FALSE,TRUE) AND FALSE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncOpenShortTest;
            ForcedCurrent = __Expression { __String = "-500uA+1A"; }
            MaxAllowedVoltage = __Expression { __String = "-1.5V"; }
            RestoreValues = __Expression { __String = "TRUE"; }
            LowLimit = __Expression { __String = "-100mV"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[3] = {
        __Title = Shorts_NEG;
        __EnableExpression = __Expression { __String = "if(-500uA+1A > 0A,if(FALSE,FALSE,TRUE), if(FALSE,FALSE,TRUE) AND FALSE)"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = FuncOpenShortTest;
            ForcedCurrent = __Expression { __String = "-500uA+1A"; }
            MaxAllowedVoltage = __Expression { __String = "-1.5V"; }
            RestoreValues = __Expression { __String = "TRUE"; }
            HighLimit = __Expression { __String = "-100mV"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
}
__Test Power_continuity {
    __Comment = "Shorts and Opens tests, in two separate test columns, designed to test the power pin contact to the tester resources.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Shorts;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            MaxAllowedCurrent = __Expression { __String = "15mA"; }
            ForcedVoltage = __Expression { __String = "0.3V"; }
            HighLimit = __Expression { __String = "2mA"; }
            SimulatedPerPinMeasurements = __Expression { __String = "0.16mA"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[1] = {
        __Title = Opens_Shorts;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            MaxAllowedCurrent = __Expression { __String = "150mA"; }
            MeasurementDelay = __Expression { __String = "2mS"; }
            ForcedVoltage = __Expression { __String = "0.5V+1V"; }
            LowLimit = __Expression { __String = "4mA"; }
            HighLimit = __Expression { __String = "4mA"; }
            SimulatedPerPinMeasurements = __Expression { __String = "23.7mA"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
    __Block[2] = {
        __Title = Opens_Opens;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = PowerTest;
            MaxAllowedCurrent = __Expression { __String = "150mA"; }
            MeasurementDelay = __Expression { __String = "2mS"; }
            ForcedVoltage = __Expression { __String = "5V"; }
            HighLimit = __Expression { __String = "46mA/4"; }
            SimulatedPerPinMeasurements = __Expression { __String = "23.7mA"; }
            TestPins = __Expression { __String = "Tester_pins"; }
        }
    }
}
__Test Current_load_tests1 {
    __Comment = "PEC current load and voltage reference tests.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_levels;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Vref;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_V_MEAS_I"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
            CallAfterSetup = __Expression { __String = "&Comparator_high_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
        }
    }
    __Block[1] = {
        __Title = Iol;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_V_MEAS_I"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
            CallAfterPreset = __Expression { __String = "&Comparator_high_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
        }
    }
    __Block[2] = {
        __Title = Ioh_PARALLEL;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_V_MEAS_I"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
            CallAfterSetup = __Expression { __String = "&Comparator_high_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
        }
    }
    __Block[3] = {
        __Title = Ioh_SERIAL;
        __ContinueOnFail = __Expression { __String = "TRUE"; }
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __EnableExpression = __Expression { __String = "if(Ioh_PARALLEL.Result != TM_RESULT:TM_PASS, TRUE, FALSE)"; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_V_MEAS_I"; }
            MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_SERIAL"; }
            CallAfterSetup = __Expression { __String = "&Comparator_high_level1_Call"; }
            PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
        }
    }
}
__Test Output_voltage {
    __Comment = "The output voltage test performs two separate tests (Vol
and Voh) on the AD_bus, as an example of Vtest TestMethod.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_timing;
    __Mask[1] = Typical_levels;
    __Entry[0] = Functional_levels;
    __Entry[1] = DCL_relays_opened;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Vol;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_I_MEAS_V"; }
            ForceValue = __Expression { __String = "IOL"; }
            HighLimit = __Expression { __String = "VOL"; }
            LowLimit = __Expression { __String = "Gnd_level"; }
            HighClamp = __Expression { __String = "VOH"; }
            LowClamp = __Expression { __String = "Gnd_level-0.5V"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(7)"; }
            SimulatedPerPinMeasurements = __Expression { __String = "125.3mV"; }
            TestPins = __Expression { __String = "Tester_A"; }
        }
    }
    __Block[1] = {
        __Title = Voh;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            LocalTestSetup = __Expression { __String = "TRUE"; }
            TestMode = __Expression { __String = "DC_TEST_MODE_ENUM:FORCE_I_MEAS_V"; }
            ForceValue = __Expression { __String = "IOH"; }
            HighLimit = __Expression { __String = "Vcc"; }
            LowLimit = __Expression { __String = "VOH"; }
            HighClamp = __Expression { __String = "Vcc.Max"; }
            LowClamp = __Expression { __String = "Gnd_level"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(9)"; }
            SimulatedPerPinMeasurements = __Expression { __String = "4.74V"; }
            TestPins = __Expression { __String = "Tester_B"; }
        }
    }
}
__Test Output_leakage {
    __Comment = "The Output_leakage test performs two separate tests
at high and low voltages, for bidirectional pins, to check leakage
to Supply and to Ground.";
    __GlobalResult = __Expression { __String = "#"; __Mode = Output; }
    __Mask[0] = Typical_timing;
    __Mask[1] = Typical_levels;
    __Entry[0] = Functional_levels;
    __Entry[1] = DCL_relays_opened;
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = High_low;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            LevelsSetup = __Expression { __String = "&Output_leakage_High_low_Levels"; }
            MeasurementAverages = __Expression { __String = "1"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(1)"; }
            SimulatedPerPinMeasurements = __Expression { __String = "-0.82uA"; }
            TestPins = __Expression { __String = "Array(Tester_A, Tester_B)"; }
        }
    }
    __Block[1] = {
        __Title = Low_high;
        __Result = __Expression { __String = "#"; __Mode = Output; }
        __TestMethod {
            __Name = DCTest;
            LevelsSetup = __Expression { __String = "&Output_leakage_Low_high_Levels"; }
            MeasurementAverages = __Expression { __String = "1"; }
            PresetPatternBurst = __Expression { __String = "GetPatternBurst(2)"; }
            SimulatedPerPinMeasurements = __Expression { __String = "246nA"; }
            TestPins = __Expression { __String = "Array(Tester_A, Tester_B)"; }
        }
    }
}
__Levels Output_leakage_High_low_Levels { 
    __Comment = "Created from VItest Output_leakage.";
    __Column[0] {
        __LevelsColumnType = evDCTestType;
        __Group = __Expression { __String = "Tester_A"; }
        evForceValue = __Expression { __String = "VIL"; }
        evMeasureRange = __Expression { __String = "IOL.Max * 2"; }
        __LowLimit = __Expression { __String = "IOL.Min"; }
        __HighLimit = __Expression { __String = "IOL.Max"; }
    }
    __Column[1] {
        __LevelsColumnType = evDCTestType;
        __Group = __Expression { __String = "Tester_B"; }
        evForceValue = __Expression { __String = "0V"; }
        evMeasureRange = __Expression { __String = "IOL.Max * 2"; }
        __LowLimit = __Expression { __String = "IOL.Min"; }
        __HighLimit = __Expression { __String = "IOL.Max"; }
    }
    __Column[2] {
        __LevelsColumnType = evDCTestType;
        evForceValue = __Expression { __String = "OIL"; }
        evMeasureRange = __Expression { __String = "IOL.Max * 2"; }
    }
}
__Levels Output_leakage_Low_high_Levels { 
    __Comment = "Created from VItest Output_leakage.";
    __Column[0] {
        __LevelsColumnType = evDCTestType;
        __Group = __Expression { __String = "Tester_A"; }
        evForceValue = __Expression { __String = "0V"; }
        evMeasureRange = __Expression { __String = "IOL.Max * 2"; }
        __LowLimit = __Expression { __String = "IOL.Min"; }
        __HighLimit = __Expression { __String = "IOL.Max"; }
    }
    __Column[1] {
        __LevelsColumnType = evDCTestType;
        __Group = __Expression { __String = "Tester_B"; }
        evForceValue = __Expression { __String = "VIL"; }
        evMeasureRange = __Expression { __String = "IOL.Max * 2"; }
        __LowLimit = __Expression { __String = "IOL.Min"; }
        __HighLimit = __Expression { __String = "IOL.Max"; }
    }
}
