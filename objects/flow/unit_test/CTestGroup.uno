Unison:U1.0:S5.3;
__SubFlow Start {
    __Node CTestNode {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __Exec = CTestNewFlow;
    }
}
__SubFlow CTestNewFlow {
    __ConcurrentTestGroup CTestNew {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section section1 { 
                __TestGroup = UTestA;
            } 
            __Section section2 { 
                __TestGroup = UTestB;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = UTestA.Block_0 1;
                __Phase = UTestA.Block_0 3;
                __Phase = UTestA.Block_1 1;
                __Phase = UTestA.Block_1 3;
                __Phase = UTestB.Block_0 1;
                __Phase = UTestB.Block_0 3;
            }
        }
    }
    __TestGroup UTestA {
        __XCoord = (20,20);
        __TestID = "5000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = FirstMethod;
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = SecondMethod;
                }
            }
        }
    }
    __TestGroup UTestB {
        __XCoord = (20,120);
        __TestID = "6000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = ThirdMethod;
                }
            }
        }
    }
    __Node GoodDUT {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __Node BadDUT {
        __XCoord = (45,200);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = CTestNew;
    __PortConnections {
        CTestNew __Port[0] = GoodDUT;
        CTestNew __Port[1] = BadDUT;
    }
}
