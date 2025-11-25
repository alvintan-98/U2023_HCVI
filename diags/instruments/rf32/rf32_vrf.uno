Unison-UDS:U1.0c:S5.3;

/***** These two opvars are moved in build******/
__OperatorVariable UNUSED_1 {
    __Comment = "Not Used.";
    __Expression = __Expression { __String = ""; }
    __UserMode = Production;
}
__OperatorVariable UNUSED_2 {
    __Comment = "Not Used.";
    __Expression = __Expression { __String = ""; }
    __UserMode = Production;
}



__OperatorVariable FactoryMode {
    __Comment = "TRUE = Enable tests that require equipment only available in the factory.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ExpandedDatalog {
    __Comment = "TRUE = Expands Datalog to include diagnostic information.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable UseServiceFFF {
    __Comment = "TRUE = load SERVICE_RFCALCFG file. do not load User FFF files.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable UseDefaultFFF {
    __Comment = "TRUE = load DEFAULT_RFCALCFG file plus Diagnostic Frequencies. Do not load User Frequencies.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ENABLE_HIGH_SNR {
    __Comment = "TRUE = RF_PERFORMANCE_HIGH_SNR. FALSE = RF_PERFORMANCE_HIGH_LINEARITY.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


/**********************************************************************************/
/* Temporary Opvar until Characterization Parameters are editable in the TestTool */
/*                    TODO: Remove these later                                    */
/**********************************************************************************/
__OperatorVariable CHARACTERIZATION_OPVARS_BELOW {
    __Comment = "Will be removed when characterization parameters are editable in TestTool.";
    __Expression = __Expression { }
    __UserMode = Production;
}
__OperatorVariable RF32_DO_SERIAL_MEASURE {
    __Comment = "For all Tasks in Group(where possible), TRUE = measure serially, FALSE = measurement in Parallel.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_TASK_TRACE {
    __Comment = "For all Tasks in Group, TRUE = Send Task Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_RFDUMP_TRACE {
    __Comment = "For all Tasks in Group, TRUE = Send RF Dump Info Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_TIME_TRACE {
    __Comment = "For all Tasks in Group, TRUE = Send Time Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_ENABLE_HB_STEP3 {
    __Comment = "TRUE = Step3(EnableConverter2). FALSE = Step2(HSB Equiv.).";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable ScaSrcVer_SelectedPort {
    __Comment = "0 = All Ports, Num = PortNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVerSelectedFreq {
    __Comment = "0.0=All, >0.0 the selected frequency only";
    __Expression = __Expression { __String = "0.0e9"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_DebugFreq {
    __Comment = "Single Frequency in Hertz to replace the FFF frequencies.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_NumDebugFreqs {
    __Comment = "Number of times to measure at the DebugFreq. Min=2.";
    __Expression = __Expression { __String = "2"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_LimitLevelsAtNonDiagnosticFrequencies {
    __Comment = "TRUE = Test Non Diagnostic Frequencies at fewer levels. FALSE = Test all frequencies at all levels.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_EnablePlot {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_Plot_FrequencyRestriction {
    __Comment = "1 = Diagnostic, 2 = Interpolation, 3 = Focus Frequencies";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_Plot_LevelIndex {
    __Comment = "0-17, level = (10 dB - (3 dB * LevelIndex)), Except 17 is -40 dB, Only 0 or 17 for Focus Frequencies.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_Plot_RF_SETUP_2TONE {
    __Comment = "TRUE = Plot 2TONE. FALSE = Plot CW.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_Plot_GeneratorOption2 {
    __Comment = "TRUE = Plot Generator Option 2. FALSE = Plot Generator Option 1.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrcVer_Plot_AdjacentPortModActive {
    __Comment = "TRUE = Plot Adjacent Port Module Enabled. FALSE = Plot Adjacent Port Module Disabled.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}





__OperatorVariable SCA_MEAS_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = PortNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_SELECTED_LEVEL {
    __Comment = "0 = All Levels, Num = Level 1..7.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RFHF_SELECTED_PATH {
    __Comment = "0 = All Levels, Num = Level 1..7.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_SELECTED_FREQ {
    __Comment = "0.0=All, >0.0 the selected frequency only";
    __Expression = __Expression { __String = "0.0e9"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_DEBUG_FREQ {
    __Comment = "Debug frequency if > 0.0e9.";
    __Expression = __Expression { __String = "0.0e9"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_NUM_DEBUG_FREQS {
    __Comment = "Number of times to measure at the DebugFreq. Min=2.";
    __Expression = __Expression { __String = "10"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_ENABLE_SCALAR {
    __Comment = "TRUE = Enable Scalar Verify.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_ENABLE_INCIDENT {
    __Comment = "TRUE = Enable Incident Verify.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_DIG_ENABLE {
    __Comment = "TRUE = Enable Subtask, FALSE = Disable Subtask";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_DET_ENABLE {
    __Comment = "TRUE = Enable Subtask, FALSE = Disable Subtask";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_DIG_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_DET_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}



__OperatorVariable SCA_MEAS_IF_SELECTED_MODULE {
    __Comment = "0 = All Ports, Num = ModuleNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_SELECTED_DIPLEXER {
    __Comment = "0 = All Diplexers, Diplexer Num 1=7MHz,2=50MHz,3=200MHz,4=Bypass.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_SELECTED_FILTER {
    __Comment = "0 = All Filters, Filter Num 1=1MHz,2=25MHz,3=50MHz,4=100MHz,5=200MHz.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_SELECTED_LEVELNUM {
    __Comment = "0 = All Levels, Level Num 1..10 = Max-1dB Max-10dB.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_PATH_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DIG_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DET_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_PATH_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DIG_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DET_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_MSRLEVEL1_BELOW_MAX {
    __Comment = "Measurement Input Level 1 Below the Max Path Level in dB.";
    __Expression = __Expression { __String = "3.0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_MSRLEVEL2_BELOW_MAX {
    __Comment = "Measurement Input Level 2 Below the Max Path Level in dB.";
    __Expression = __Expression { __String = "9.0"; }
    __UserMode = Production;
}


__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_MODULE {
    __Comment = "0 = All Ports, Num = ModuleNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_FLTR_COMBO {
    __Comment = "0 = All combinations, Num = Diplexer/Filter combination 1=7/1, 2=7/25, 3=50/1, 4=50/25, 5=50/50, 6=200/1, 7=200/25, 8=200/50, 9=200/100, 10=200/200.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_DSA {
    __Comment = "0 = All DSA Codes, Num = DSA Enum 1=0..128=127.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_AMP {
    __Comment = "0 = All AmpOptions, Num = AmpOption 1=OpAmp, 2=GainBlock.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_DIG {
    __Comment = "0 = All DigOptions, Num = DigOption 1=Dig1, 2=Dig2, 3=Dig3, 4=Dig4, 5=Dig5, 6=Dig6.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_FREQ_NUM {
    __Comment = "0 = All IF Freqs, Num = FreqNum 1..128.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_DEBUG_FREQ {
    __Comment = "When not 0.0, the single Frequency used to assess repeatability 100 times.";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_DELTADIG_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}


__OperatorVariable SCA_MEAS_IFFREQ_DELTADET_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_DELTADIG_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_DELTADET_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_MSRLEVEL1_BELOW_MAX {
    __Comment = "Measurement Input Level 1 Below the Max Path Level in dB.";
    __Expression = __Expression { __String = "3.0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_MSRLEVEL2_BELOW_MAX {
    __Comment = "Measurement Input Level 2 Below the Max Path Level in dB.";
    __Expression = __Expression { __String = "9.0"; }
    __UserMode = Production;
}



__OperatorVariable VECTOR_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = Port.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_SELECTED_MSR_RANGE {
    __Comment = "0 = All MsrRanges, Num = MsrRange.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_SELECTED_NUM_UTPS {
    __Comment = "Number of UTPs to average, Min = 1, Max = 512.";
    __Expression = __Expression { __String = "512"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_DIG {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable PlotSave";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_UNWRAP_PHASE {
    __Comment = "TRUE = Enable UnwrapPhase, FALSE = Disable UnwrapPhase";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_OPPOSITE_ORIENTATION {
    __Comment = "TRUE = Plot Opposite Port Pair Orientation Only When All Ports Selected, FALSE = Plot Forward Orientation Only";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_FILE_COUNTER {
    __Comment = "TRUE = Run counter suffix added to plot data file, FALSE = No suffix added";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable NOISE_VERIFY_PRODUCTION_FREQS {
    __Comment = "TRUE = Enable Production Frequencies, FALSE = Use List from Cal File";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable NoiseVerify_Use_Amplifier_LB {
    __Comment = "TRUE = Use Amplifier DUT LB";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable SWEPT_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = Port.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_SELECTED_MSR_RANGE {
    __Comment = "0 = All MsrRanges, Num = MsrRange.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_SELECTED_NUM_UTPS {
    __Comment = "Number of UTPs to average, Min = 1, Max = 512.";
    __Expression = __Expression { __String = "512"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_DIG {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable PlotSave";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_UNWRAP_PHASE {
    __Comment = "TRUE = Enable UnwrapPhase, FALSE = Disable UnwrapPhase";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_OPPOSITE_ORIENTATION {
    __Comment = "TRUE = Plot Opposite Port Pair Orientation Only When All Ports Selected, FALSE = Plot Forward Orientation Only";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_FILE_COUNTER {
    __Comment = "TRUE = Run counter suffix added to plot data file, FALSE = No suffix added";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_RAW_MEASURE {
    __Comment = "TRUE = Enable Raw Measure - No Calfactors Applied";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_SELECTED_STEP_SIZE_NUM {
    __Comment = "StepFreq = SelectedStepSizeNum * 500KHz, Min = 1, Max = 400.";
    __Expression = __Expression { __String = "2"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_2PORT_THRU_STD {
    __Comment = "TRUE = Enable 2Port THRU standard - in place of 10dB THRU.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}



