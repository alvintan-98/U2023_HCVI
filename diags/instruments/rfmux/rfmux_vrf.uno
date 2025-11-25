Unison-UDS:U1.0c:S5.3;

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

