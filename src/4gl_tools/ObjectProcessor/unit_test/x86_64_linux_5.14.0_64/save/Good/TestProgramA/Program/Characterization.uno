Unison:SyntaxRevision2023.1;

__Mask LevelMask {
    vref = Typ;
    v_diff = Typ;
}
__Spec LevelSpec {
    __Category LV {
        vref = "0V";
        v_diff = "0V";
    }
    __Category NV {
        vref = "1V";
        v_diff = "1V";
    }
    __Category HV {
        vref = "2V";
        v_diff = "2V";
    }
    __ParamGlobals {
        vref { __Type = V; }
        v_diff { __Type = V; }
    }
}
__Mask TimingMask {
    freq = Typ;
}
__Spec TimingSpec {
    __Category TimingSpec_all {
        freq = "4MHz";
    }
    __ParamGlobals {
        freq { __Type = Hz; }
    }
}

__Shmoo Shmoo1 {
    __Title = "This is the title";
    __Axis = vref_axis;
    __Axis = v_diff_axis;
    __TestSpace {
        __TestGroupEnable = __False;
        __ByPin = __True;
        __Algorithm = "SCAN";
        __Formatter = "ASCII_STDOUT";
    }
}

__Shmoo Shmoo2 {
    __Title = "This is a different title";
    __Axis = vref_axis;
    __Axis = v_diff_axis;
    __TestSpace {
        __TestGroupEnable = __False;
        __ByPin = __True;
        __Algorithm = "SERIAL_LINLIN_SEARCH";
        __Formatter = "ASCII_STDOUT";
    }
}

__Axis vref_axis {
    __NumberSteps = __Expression { __String = "25"; }
    __ExpressionVariance {
        __SendTo "vref";
    }
}
__Axis v_diff_axis {
    __Comment = "commenting";
    __Title = "This is the title";
    __NumberSteps = __Expression { __String = "200"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllBids"; }
        __Start = __Expression { __String = "0.6V"; }
        __Stop = __Expression { __String = "5.5V"; }
        __SendTo "v_diff", "v_diff";
    }
}
__Axis v_diff_axis_2 {
    __NumberSteps = __Expression { __String = "200"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllBids"; }
        __Start = __Expression { __String = "0.6V"; }
        __Stop = __Expression { __String = "5.5V"; }
    }
}
__Axis v_diff_axis_3 {
    __Comment = "commenting";
    __Title = "This is the title";
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0.6V"; }
        __Stop = __Expression { __String = "5.5V"; }
        __SendTo "v_diff", "v_diff";
    }
}
__Margin Margin1 {
    __Comment = "Comment string";
    __Row {
        __Shmoo = Shmoo1;
        __ShmooEnable = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    }
    __Row {
        __Shmoo = Shmoo2;
        __ShmooEnable = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    }
}
