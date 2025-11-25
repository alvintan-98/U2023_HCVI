Unison-UDS:SyntaxRevision6.310000;

/**********************************************************************************/
/* Global Options / Opvars                                    */
/**********************************************************************************/

__OperatorVariable FACTORY_MODE {
    __Comment = "TRUE = Enable tests that require equipment only available in the factory.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable EXPANDED_DATALOG {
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
/* Setup CharParams / Opvars                                                       */
/**********************************************************************************/

__OperatorVariable CONTINUE_ON_SETUP_FAIL {
    __Comment = "TRUE = Continue Tests when the Setup Task fails.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DCV_TRACE {
    __Comment = "For all Tasks in Group, TRUE = Send DCV Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_TRACE {
    __Comment = "TRUE = Sets RF32_DEBUG_INFO and RF32_DEBUG_TRACE.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

/**********************************************************************************/
/* Task CharParams / Opvars                                                                  */
/**********************************************************************************/

__OperatorVariable DO_SERIAL_MEASURE {
    __Comment = "For all Tasks in Group, TRUE = Where possible do measurements serially vs parallel.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}









__OperatorVariable SCA_MEAS_RF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = PortNum 9..16.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_RF_SELECTED_LEVEL {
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
__OperatorVariable SCA_MEAS_RF_LEVEL_BELOW_MAX {
    __Comment = "Measurement Input Level Below the Max Path Level in dB";
    __Expression = __Expression { __String = "3.0"; }
    __UserMode = Production;
}



__OperatorVariable SCA_MEAS_IF_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = PortNum 9..16.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IF_SELECTED_FILTER {
    __Comment = "0=All Filters, Filter Num 1=50MHz,2=200MHz,3=Bypass.";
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
    __Expression = __Expression { __String = "FALSE"; }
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


__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_PORT {
    __Comment = "0 = All Ports, Num = PortNum 9..16.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable SCA_MEAS_IFFREQ_SELECTED_FLTR {
    __Comment = "0 = All combinations, Num = Filter 1=50MHz, 2=200MHz, 3=800MHz.";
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
    __Expression = __Expression { __String = "FALSE"; }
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

