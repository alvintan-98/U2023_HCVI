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

__OperatorVariable RF_CONNECTIONS_SELECTED_RF_PORT {
    __Comment = "0 = All RF Ports, Selectable RF Ports 9 thru 16.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable RF_CONNECTIONS_ENABLE_FREQ_DOMAIN_PLOTS {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF_CONNECTIONS_ENABLE_FREQ_RESPONSE_PLOTS {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable IF_SELECTED_HMM_PORT {
    __Comment = "0 = All HMM Ports, Selectable HMM Ports 1 thru 8.";
    __Expression = __Expression { __String = "0"; }
    __UserMode = Production;
}
__OperatorVariable IF_FILTER_ENABLE_PLOTS {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}








