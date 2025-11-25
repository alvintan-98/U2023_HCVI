Unison-UDS:SyntaxRevision6.430000;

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
    __Comment = "TRUE = Overwrite and Add to the current REDDRAGONCalibration file.";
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
__OperatorVariable UseIncrementalFFF {
    __Comment = "TRUE = load SERVICE_RFCALCFG file. do not load User FFF files.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable UseDefaultFFF {
    __Comment = "TRUE = load DEFAULT_RFCALCFG file plus Diagnostic Frequencies. Do not load User Frequencies.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
