Unison-UDS:SyntaxRevision6.310000;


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

/**********************************************************************************/
/* Temporary Opvar until Characterization Parameters are editable in the TestTool */
/*                    TODO: Remove these later                                    */
/**********************************************************************************/
__OperatorVariable CHARACTERIZATION_OPVARS_BELOW {
    __Comment = "Will be removed when characterization parameters are editable in TestTool.";
    __Expression = __Expression { }
    __UserMode = Production;
}
__OperatorVariable CONTINUE_ON_CHECK_SETUP_FAIL {
    __Comment = "TRUE = Continue Checker Tests on RF32CheckSetup fail.";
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


__OperatorVariable MODULE_CONTROLLER_RF_ENABLE_ALL_TESTS {
    __Comment = "TRUE = Enable, FALSE = Allow Selected Sub-tests";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable MODULE_CONTROLLER_RF_ENABLE_SCB_BUS_TEST {
    __Comment = "TRUE = Enable SCB Address and Data Bus Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable MODULE_CONTROLLER_RF_ENABLE_SERIAL_BUS_TEST {
    __Comment = "TRUE = Enable FPGA to CPLD Serial Bus Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable MODULE_CONTROLLER_RF_SERIAL_BUS_TEST_NUM_CYCLES {
    __Comment = "Number of Test Cycles, Min = 1, Max = 1000000.";
    __Expression = __Expression { __String = "100"; }
    __UserMode = Production;
}
__OperatorVariable MODULE_CONTROLLER_RF_ENABLE_MONITORS_TEST {
    __Comment = "TRUE = Enable Temp and Voltage Monitors Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable GENERATORS_RF_ENABLE_SELF_TEST {
    __Comment = "TRUE = Enable Self-Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable AWG_TO_GENERATOR_RF_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable AWG_TO_GENERATOR_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable Plot Save";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable AWG_TO_GENERATOR_RF_GENERATOR_LEVEL {
    __Comment = "Generator Level, Min = -40.0dBm, Max = 0.0dBm.";
    __Expression = __Expression { __String = "-30.0"; }
    __UserMode = Production;
}
__OperatorVariable AWG_TO_GENERATOR_RF_MODULATION_FREQ_KHZ {
    __Comment = "Modulation Freq, Min = 10KHz, Max = 100KHz.";
    __Expression = __Expression { __String = "50.0"; }
    __UserMode = Production;
}
__OperatorVariable AWG_TO_GENERATOR_RF_QUADRATURE_PHASE_FINE_ADJ {
    __Comment = "QuadraturePhaseAdj, Min = -0.1rad, Max = 0.1rad.";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}
__OperatorVariable DISTRIBUTION_MODULE_RF_SELECTED_MODULE {
    __Comment = "0 = All Modules, 1=MuxA, 2=MuxB, 3=LOMux.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable DISTRIBUTION_MODULE_RF_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DISTRIBUTION_MODULE_RF_ENABLE_PLOT_SAVE {
    __Comment = "TRUE = Enable Plot Save, FALSE = Disable Plot Save";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DISTRIBUTION_MODULE_RF_ENABLE_ALL_DSA_CODES {
    __Comment = "TRUE = Enable All DSA Codes (0.25dB/Step), FALSE = DSA Steps on Major Carry (0.25,0.5,...,8.0,16.0dB)";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


/**********************************************************************************/
/*  			Port Module OpVars 					  */
/*                    TODO: Remove these later                                    */
/**********************************************************************************/
__OperatorVariable PORT_MODULE_ENABLE_ALL_TESTS {
    __Comment = "TRUE = Enable Extended Frequencies and Plot";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}



__OperatorVariable PORT_MODULE_RF_ENABLE_EXTENDED_CHECK {
    __Comment = "TRUE = Enable Extended Frequencies and Plot";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


__OperatorVariable PORT_MODULE_RF_TEST_FREQUENCY {
    __Comment = "1.0e9 = Test at 1Ghz";
    __Expression = __Expression { __String = "1.0e9"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_CHECK_CPLD {
    __Comment = "TRUE = Enable CPLD Check";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}




__OperatorVariable PORT_MODULE_MONITOR_VOLTAGES {
    __Comment = "TRUE = Enable Check Monitor voltages";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_INPUT_CIRCUIT {
    __Comment = "TRUE = Enable Input Circuit Check";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_RECEIVE_CIRCUIT {
    __Comment = "TRUE = Enable Receive Circuit Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_IF {
    __Comment = "TRUE = Enable IF Circuit Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_LO {
    __Comment = "TRUE = Enable LO Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_NOISE {
    __Comment = "TRUE = Enable Noise Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


__OperatorVariable PORT_MODULE_ISOLATION {
    __Comment = "TRUE = Enable Isolation Test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}





__OperatorVariable PORT_MODULE_FILTER_VALUE {
    __Comment = "RF32 IF Filter Value";
    __Expression = __Expression { __String = "1e6"; }
    __UserMode = Production;
}

__OperatorVariable PORT_MODULE_DIPLEXER_VALUE {
    __Comment = "RF32 IF Diplexer Value";
    __Expression = __Expression { __String = "7e6"; }
    __UserMode = Production;
}


__OperatorVariable PORT_MODULE_FREQUENCY_START {
    __Comment = "Port Module Frequency Start";
    __Expression = __Expression { __String = "100e6"; }
    __UserMode = Production;
}


__OperatorVariable PORT_MODULE_FREQUENCY_STOP {
    __Comment = "Port Module Frequency Stop";
    __Expression = __Expression { __String = "8e9"; }
    __UserMode = Production;
}


__OperatorVariable PORT_MODULE_FREQUENCY_STEPSIZE {
    __Comment = "Port Module Frequency Step Size";
    __Expression = __Expression { __String = "100e6"; }
    __UserMode = Production;
}


__OperatorVariable PortModule_CheckInterConnect {
    __Comment = "FALSE = Enable RF32 Cable Inter Connects";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

 
__OperatorVariable PORT_MODULE_CALIBRATE_PA {
    __Comment = "True = Calibrate PA and LO DigiPots";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}



__OperatorVariable DUTIO_RF_ENABLE_EXTENDED_CHECK {
    __Comment = "TRUE = Enable Extended Frequencies and Plot";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


__OperatorVariable DUTIO_RF_USE_LB_PowerSensor {
    __Comment = "FALSE = True= Use LB Power Sensor, False = Use Digitizer";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable DUTIO_RF_RF32_PIN {
    __Comment = "All: Test all source Pins of enter RF pin eg Slot228_RF_1 ";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}

/**********************************************************************************/
/*  			DIGHB OpVars 					          */
/**********************************************************************************/
__OperatorVariable DIGHB_FILTERS_SELECTED_FILTER {
    __Comment = "0 = All Filters, 1 = ByPass, 2 = 150MHz, 3 = 300MHz.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable DIGHB_SAMPLES_SELECTED_DIG_OPTION {
    __Comment = "0 = All DigOptions, Num = DigOption 1-6.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable DIGHB_SAMPLES_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable DIGHB_FILTERS_SELECTED_DIG_OPTION {
    __Comment = "0 = All DigOptions, Num = DigOption 1-6.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable DIGHB_FILTERS_ENABLE_PLOT {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable CHECK_AWGCONNECT_SELECTED_PORT {
    __Comment = "Port";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_SOURCE_LEVEL {
    __Comment = "dBm";
    __Expression = __Expression { __String = "-15.0"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_ENABLE_PLOTS {
    __Comment = "Enable Plots";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_MEAS_PATH_INDEX {
    __Comment = "Measure Path Index";
    __Expression = __Expression { __String = "4"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_AVERAGEUTPS {
    __Comment = "Average number of UTPs";
    __Expression = __Expression { __String = "64"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_TIME_SKEW_RESOLUTION {
    __Comment = "PicoSeconds";
    __Expression = __Expression { __String = "10.0"; }
    __UserMode = Production;
}
__OperatorVariable CHECK_AWGCONNECT_PHASE_SKEW_RESOLUTION {
    __Comment = "Degrees";
    __Expression = __Expression { __String = "0.05"; }
    __UserMode = Production;
}__OperatorVariable CHECK_AWGCONNECT_AMPLITUDE_SKEW_RESOLUTION {
    __Comment = "Percent";
    __Expression = __Expression { __String = "0.1"; }
    __UserMode = Production;
}




