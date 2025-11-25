Unison:SyntaxRevision7.000000;
__Plot Plot1 {
    __Comment = "Plot Comment";
    __Title = "Plot Title";
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "20"; }
        __ExpressionVariance {
            __PinGroup = __Expression { __String = "TPins"; }
            __Start = __Expression { __String = "10uA"; }
            __Stop = __Expression { __String = "100uA"; }
            __SendTo "force";
        }
    }
    __Axis = Axis1;
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "5"; }
        __ExpressionVariance {
            __PinGroup = __Expression { __String = "TPins"; }
            __Start = __Expression { __String = "1V"; }
            __Stop = __Expression { __String = "4V"; }
            __SendTo "pwt_levels1.Voh.lv_norm";
        }
    }
    __TestSpace {
        __TestObject = __True;
        __TestGroup = Continuity;
        __TestFailCount = __False;
        __DataSpace {
        	__DataGen = __Expression { }
        }
    }
}
__Plot Plot2 {
    __Comment = "Plot2 Comment";
    __Title = "Plot2 Title";
    __Axis = Axis2;
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "20"; }
        __ExpressionVariance {
            __PinGroup = __Expression { __String = "TPins"; }
            __Start = __Expression { __String = "10uA"; }
            __Stop = __Expression { __String = "100uA"; }
            __SendTo "force";
        }
    }
    __TestSpace {
        __DataSpace {
        	__DataGen = __Expression { }
        }
    }
}
