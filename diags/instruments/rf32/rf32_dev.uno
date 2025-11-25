Unison-UDS:U1.0b:S5.1;

__OperatorVariable TEST_OPVAR {
    __Comment = "";
    __Expression = __Expression { __String = "9"; }
    __UserMode = Production;
}
__OperatorVariable TEST_OPVAR_BOOL {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TEST_OPVAR_STR {
    __Comment = "";
    __Expression = __Expression { __String = "'Hello'"; }
    __UserMode = Production;
}
__OperatorVariable FactoryMode {
    __Comment = "TRUE = Enable tests that require equipment only available in the factory.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ExpandedDatalog {
    __Comment = "TRUE = Expanded the Datalog to include diagnostic information.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ForceFullCal {
    __Comment = "TRUE = Devibrate everything whether it needs it or not.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ResumeCal {
    __Comment = "TRUE = Resume the previous interupted Dev.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable RF32_ENABLE_HB_STEP3 {
    __Comment = "TRUE = Step3(EnableConverter2). FALSE = Step2(HSB Equiv.).";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

