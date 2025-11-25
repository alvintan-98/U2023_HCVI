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
__OperatorVariable IncrementalCal {
    __Comment = "TRUE = Overwrite and Add to the current RF32Calibration file.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ResumeCal {
    __Comment = "TRUE = Resume the previous interupted Cal.";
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
__OperatorVariable RF32_ALWAYS_SAVE_CALFILE {
    __Comment = "TRUE=Save a failing calfile ( original file is renamed with _Backup suffix, FALSE=failing calfile is saved with _Fail suffix.";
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
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_ENABLE_HB_STEP3 {
    __Comment = "TRUE = Step3(EnableConverter2). FALSE = Step2(HSB Equiv.).";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}


__OperatorVariable RF32_OVERRIDE_DDC_CAPTURESIZE {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_OVERRIDE_DDC_IFFREQ {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_OVERRIDE_DDC_SAMPLEFREQ {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_OVERRIDE_DDC_NUMUTPS {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_OVERRIDE_DDC_CAPTURESPERLOOP {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_OVERRIDE_DDC_LEVELSETTLETIME {
    __Comment = "Val>0.0 overrides the programmed value";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}
__OperatorVariable RF32_DDC_ENABLED {
    __Comment = "FALSE = Disable DownConversion and use ReadPower instead";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}



__OperatorVariable ScaSrc_SelectedSourcePort {
    __Comment = "0 = All Ports, Num = PortNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_DebugFreq {
    __Comment = "Single Frequency in Hertz to replace the FFF frequencies.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_NumDebugFreqs {
    __Comment = "Number of times to measure at the DebugFreq. Min=2.";
    __Expression = __Expression { __String = "2"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_LimitFocusedFrequenciesTo6GHz {
    __Comment = "TRUE = Limit Focused Frequencies To 6GHz. FALSE = Allow Focused Frequencies Above 6GHz.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_PlotSingleStage {
    __Comment = "TRUE = Enable Execution and Plotting of a Single Stage.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
/* changed to task parameter
__OperatorVariable ScaSrc_StageToRun {
    __Comment = "7 = All Stages, Num 0-6 = Single Stage.";
    __Expression = __Expression { __String = "7"; }
    __UserMode = Production;
}
*/
__OperatorVariable ScaSrc_Plot_RF_SETUP_2TONE {
    __Comment = "TRUE = Plot only RF_SETUP_2TONE. FALSE = Plot only RF_SETUP_CW.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_Plot_GeneratorOption2 {
    __Comment = "TRUE = Plot only Generator Option 2. FALSE = Plot only Generator Option 1.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_Plot_AdjacentPortModActive {
    __Comment = "TRUE = Plot only Adjacent Port Module Enabled. FALSE = Plot only Adjacent Port Module Disabled.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_Plot_OutputDSACode {
    __Comment = "Num 0-127 = DSA Code.";
    __Expression = __Expression { __String = "16"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_Plot_PADigipotCode {
    __Comment = "Num 128-255 = DSA Code.";
    __Expression = __Expression { __String = "128"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_PathToPlot {
    __Comment = "Num = Path. Paths 4, 11 and 12 are valid for Stage 2. Paths 2, 3, 6, 8 and 18 are valid for Stage 4.";
    __Expression = __Expression { __String = "4"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_PlotFileNameSuffix {
    __Comment = "May be 0 or any positive integer.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_PrintExecutionTimeData {
    __Comment = "TRUE = Enable the printing of execution-time data.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_PrintDevelopmentEngData {
    __Comment = "TRUE = Enable the printing of engineering data.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ScaSrc_IsASecondGenBrick {
    __Comment = "TRUE = Configure Code for Second Gen Brick., FALSE = Configure Code for First Gen Brick.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}



__OperatorVariable SCA_MEAS_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = PortNum.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_SELECTED_PATH {
    __Comment = "0 = All Paths, Num = Path = 1 to 7.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_SELECTED_DISCRIMINATOR {
    __Comment = "0=All, 1=RF_PORT_DISCRIMINATOR_3_2GHZ, 2=RF_PORT_DISCRIMINATOR_1_6GHZ, 3=RF_PORT_DISCRIMINATOR_BYPASS";
    __Expression = __Expression { __String = "0"; }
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
__OperatorVariable SCA_MEAS_RF_DIG_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_MSRLEVEL_BELOW_MAX {
    __Comment = "Measurement Input Level Below the Max Path Level in dB.";
    __Expression = __Expression { __String = "15.0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_CALMODE {
    __Comment = "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode.";
    __Expression = __Expression { __String = "0"; }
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
__OperatorVariable SCA_MEAS_IF_SELECTED_DSA {
    __Comment = "0 = All DSA settings, DSA Num 1..128 = 0..127.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTAPATH_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTADIG_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTADET_ENABLE {
    __Comment = "TRUE = Enable SubTask, FALSE = Disable SubTask.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTAPATH_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTADIG_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_DELTADET_ENABLE_PLOT {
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
    __Expression = __Expression { __String = "15.0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_CALMODE {
    __Comment = "Override Task IF CalMode 0=No, 1=CalMode, 2=VerifyMode.";
    __Expression = __Expression { __String = "0"; }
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
    __Expression = __Expression { __String = "32"; }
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
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_CONV {
    __Comment = "0 = All ConvOptions, Num = ConvOption 1=adc1(HBLS), 2=adc2(HBHS)(requires 1 first)";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_FREQ_NUM {
    __Comment = "0 = All IF Freqs, Num = FreqNum 1..100.";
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
__OperatorVariable SCA_MEAS_IFFREQ_CALMODE {
    __Comment = "Override Task IFFRreq CalMode 0=No, 1=CalMode, 2=VerifyMode.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}



__OperatorVariable VECTOR_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = Port.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_SELECTED_PAIRED_PORT {
    __Comment = "0 = All PairedPorts, Num = PairedPort.";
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
__OperatorVariable VECTOR_RF_ENABLE_PLOT_INCIDENT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_DIG {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_UNWRAP_PHASE {
    __Comment = "TRUE = Enable UnwrapPhase, FALSE = Disable UnwrapPhase";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable PlotSave";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable VECTOR_RF_ENABLE_PLOT_FILE_COUNTER {
    __Comment = "TRUE = Run counter suffix added to plot data file, FALSE = No suffix added";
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
__OperatorVariable SWEPT_RF_ENABLE_PLOT_INCIDENT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_DIG {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_UNWRAP_PHASE {
    __Comment = "TRUE = Enable UnwrapPhase, FALSE = Disable UnwrapPhase";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable PlotSave";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable SWEPT_RF_ENABLE_PLOT_FILE_COUNTER {
    __Comment = "TRUE = Run counter suffix added to plot data file, FALSE = No suffix added";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}



__OperatorVariable RF32_AWG_PLOT_ENABLE {
    __Comment = "TRUE = Plot the Result of the AWG Calibration";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
