Unison-UDS:SyntaxRevision6.430000;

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
__OperatorVariable PADPS1_TRACE {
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

__OperatorVariable SELECTED_CHAN {
    __Comment = "0 = All Padps1 Chan, Selectable Padps1 chans 1 thru 8.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable ENABLE_PLOTS {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
