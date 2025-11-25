Unison:SyntaxRevision1909.12;
__SubFlow NewSubFlow {
    __TestGroup FirstTest_0 {
        __XCoord = (62,92);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DianaSpec = __Expression { __String = "DianaSpec.cat1"; __Type = INTEGER; }
        }
        __TestID = "11000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Method1;
                __TestMethod {
                    __Name = FirstMethod;
                }
            }
        }
    }
    __TestGroup SecondTest_0 {
        __XCoord = (172,74);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "12000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Method2;
                __TestMethod {
                    __Name = SecondMethod;
                }
            }
        }
    }
    __TestGroup ThirdTest_3_0 {
        __XCoord = (473,62);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "13000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Method3;
                __TestMethod {
                    __Name = ThirdMethod;
                }
            }
        }
    }
    __TestGroup FlowNode_4_0 {
        __XCoord = (605,67);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "14000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Method3;
                __TestMethod {
                    __Name = ThirdMethod;
                }
            }
        }
    }
    __Node FlowNode_79_0 {
        __XCoord = (292,77);
        __Port[0] {
            __PortAction = "\'foo\'";
            __PortPosition = 86;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 274;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node Fail_69 {
        __XCoord = (337,477);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail;
    }
    __Node Pass_70 {
        __XCoord = (718,154);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __Node MySubFlow_0_71 {
        __XCoord = (329,223);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = MySubFlow_0;
    }
    __PortConnections {
        FirstTest_0 __Port[0] = SecondTest_0;
        FirstTest_0 __Port[1] = Fail_69;
        SecondTest_0 __Port[0] = FlowNode_79_0;
        SecondTest_0 __Port[1] = Fail_69;
        ThirdTest_3_0 __Port[0] = FlowNode_4_0;
        ThirdTest_3_0 __Port[1] = Fail_69;
        FlowNode_4_0 __Port[0] = Pass_70;
        FlowNode_4_0 __Port[1] = Fail_69;
        FlowNode_79_0 __Port[0] = ThirdTest_3_0;
        FlowNode_79_0 __Port[1] = MySubFlow_0_71;
    }
}
