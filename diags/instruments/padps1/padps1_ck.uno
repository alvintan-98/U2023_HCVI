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

/**********************************************************************************/
/* Task CharParams / Opvars                                                                  */
/**********************************************************************************/


__OperatorVariable ENABLE_PLOTS {
    __Comment = "TRUE = Enable Plotting, FALSE = Disable Plotting";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

/* For the PADPS1 compensation check */
__OperatorVariable ENABLE_GAIN_TEST {
    __Comment = "TRUE = Enable DC Gain Test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable ENABLE_RISE_TIME_TEST {
    __Comment = "TRUE = Enable Rise Time Test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

