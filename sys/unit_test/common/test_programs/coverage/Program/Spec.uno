Unison:SyntaxRevision1909.3;

__Spec SpecEverythingIsSameInOther_AB {
    __Comment = "A Spec object comment in AB";
    __Category Cat_01 {
        param_01 = "533.333333MHz";
        param_02 = "1 / (param_01)";
        param_03 = "1ns";
        param_04 = "2ns";
        param_05.Min = "0";
    }
    __Category Cat_02 {
        param_01 = "333.333333MHz";
        param_02 = "1 / (param_01)";
        param_03 = "2ns";
        param_04 = "3ns";
        param_05 = "1";
    }
    __Category Cat_03 {
        __Inherit Cat_02;
        param_04 = "4ns";
        param_07.Min = "'aa_string'";
        param_07.Typ = "'bb string'";
        param_07.Max = "'cc_string'";
        param_06.Min = "1";
        param_06.Typ = "2";
        param_06.Max = "3";
        param_05.Max = "2";
    }
    __ParamGlobals {
        param_01 { __Type = Hz; }
        param_02 { __Type = s; }
        param_03 { __Type = s; __MinConstraint = "1ns"; __MaxConstraint = "10ns"; __Comment = "comment for param_03"; }
        param_04 { __Type = s; }
        param_07 { __Type = STRING; }
        param_06 { __Type = SCALAR; }
        param_05 { __Type = SCALAR; }
    }
}
__Spec SpecNonExistingInOther_B {
    __Category Cat_21 {
        param_21.Min = "20";
        param_21.Typ = "21";
        param_21.Max = "22";
    }
    __Category Cat_22 {
        param_21.Min = "30";
        param_21.Typ = "31";
        param_21.Max = "32";
    }
    __Category Cat_23 {
        param_21.Min = "40";
        param_21.Typ = "41";
        param_21.Max = "42";
    }
    __ParamGlobals {
        param_21 { __Type = SCALAR; __MinConstraint = "15"; __MaxConstraint = "45"; __Comment = "comment for param_21"; }
        __BlankLine;
        param_22 { __Type = SCALAR; __MinConstraint = "15"; __MaxConstraint = "45"; __Comment = "comment for param_22"; }
    }
}
