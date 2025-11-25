Unison-UDS:SyntaxRevision7.000000;

__OperatorVariable APP_TRACE {
    __Comment = "TRUE = Send APP Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable RF_TRACE {
    __Comment = "TRUE = Send RF Dump Info Trace statements to dataviewer.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable EXPANDED_DATALOG {
    __Comment = "TRUE = Expands Datalog to include diagnostic information.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}

__OperatorVariable RFGEN_SERIAL_NUM {
    __Comment = "Serial Number of the SGS100A External RF Gen";
    __Expression = __Expression { __String = "101346"; }
    __UserMode = Production;
}

__OperatorVariable DEBUG_MEAS_DELAY {
    __Comment = "Debug delay in seconds";
    __Expression = __Expression { __String = "0.0"; }
    __UserMode = Production;
}

