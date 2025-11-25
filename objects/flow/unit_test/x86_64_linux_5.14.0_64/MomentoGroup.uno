Unison:SyntaxRevision6.310000;

__SubFlow StartFlow {
    __TestGroup FirstTest {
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
        __TestID = "1000000";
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
    __TestGroup SecondTest {
        __XCoord = (172,74);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "2000000";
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
    __TestGroup ThirdTest_3 {
        __XCoord = (473,62);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "3000000";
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
    __TestGroup FlowNode_4 {
        __XCoord = (605,67);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "4000000";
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
    __Node Pass_Node {
        __XCoord = (718,154);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_Node {
        __XCoord = (337,477);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __Node MySubFlow_91 {
        __XCoord = (329,223);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __Exec = MySubFlow;
    }
    __Node FlowNode_79 {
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
        __PortSelect = "";
    }
    __StartNode = FirstTest;
    __PortConnections {
        FirstTest __Port[0] = SecondTest;
        FirstTest __Port[1] = Fail_Node;
        SecondTest __Port[0] = FlowNode_79;
        SecondTest __Port[1] = Fail_Node;
        ThirdTest_3 __Port[0] = FlowNode_4;
        ThirdTest_3 __Port[1] = Fail_Node;
        FlowNode_4 __Port[0] = Pass_Node;
        FlowNode_4 __Port[1] = Fail_Node;
        FlowNode_79 __Port[0] = ThirdTest_3;
        FlowNode_79 __Port[1] = MySubFlow_91;
    }
}

__BinMap SimpleBins {
    __Bin Pass = 1;
    __Bin Fail = 2;
    __Bin evResetBin = 0;
}
__Bin Pass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow MySubFlow {
    __TestGroup TestGroup_12 {
        __XCoord = (339,152);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "18000000";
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
    __TestGroup TestGroup_13 {
        __XCoord = (523,156);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "19000000";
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
    __Node Fail2_90 {
        __XCoord = (367,336);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail2;
    }
    __PortConnections {
        TestGroup_12 __Port[0] = TestGroup_13;
        TestGroup_12 __Port[1] = Fail2_90;
        TestGroup_13 __Port[1] = Fail2_90;
    }
}

__Bin Pass2 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail2 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}


__Spec DianaSpec {
    __Category cat1 {
        p1 = "5";
        p2 = "6";
    }
    __Category  {
        p1 = "7";
        p2 = "8";
    }
    __ParamGlobals {
            p1 { __Type = SCALAR; }
            p2 { __Type = SCALAR; }
    }
}
