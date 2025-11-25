Unison:SyntaxRevision7.000000;
__Shmoo Plot1 {
    __Comment = "Plot Comment";
    __Title = "Plot Title";
    __Axis = Plot1_Axis1;
    __Axis = Axis1;
    __Axis = Plot1_Axis3;
    __TestSpace {
        __TestGroupEnable = __True;
        __TestGroup = Continuity;
        __ByPin = __False;
    }
}
__Axis Plot1_Axis1 {
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "TPins"; }
        __Start = __Expression { __String = "10uA"; }
        __Stop = __Expression { __String = "100uA"; }
        __SendTo "force";
    }
}
__Axis Plot1_Axis3 {
    __NumberSteps = __Expression { __String = "5"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "TPins"; }
        __Start = __Expression { __String = "1V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "pwt_levels1.Voh.lv_norm";
    }
}
__Shmoo Plot2 {
    __Comment = "Plot2 Comment";
    __Title = "Plot2 Title";
    __Axis = Axis2;
    __Axis = Plot2_Axis2;
    __TestSpace {
        __TestGroupEnable = __False;
        __ByPin = __False;
    }
}
__Axis Plot2_Axis2 {
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "TPins"; }
        __Start = __Expression { __String = "10uA"; }
        __Stop = __Expression { __String = "100uA"; }
        __SendTo "force";
    }
}
