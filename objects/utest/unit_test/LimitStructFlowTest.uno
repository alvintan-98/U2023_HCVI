Unison:SyntaxRevision7.000000;

__SubFlow MyOnStart {
    __TestGroup Test_1 {
        __XCoord = (100,100);
        __Port[0] {
            __PortPosition = 170;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LimitStructMethod;
                    MyLimitIn = __Expression { __String = "@10"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = LimitStructMethod;
                    MyLimitIn = __Expression { __String = "@100"; }
                }
            }
        }
    }
    __TestGroup Test_2 {
        __XCoord = (350,100);
        __Port[0] {
            __PortPosition = 170;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 355;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyLimitStructFunc;
                    in = __Expression { __String = "@20"; }
                }
            }
        }
    }
    __TestGroup Test_3 {
        __XCoord = (500,100);
        __Port[0] {
            __PortPosition = 170;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 0;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LimitStructArrayOfMethod;
                    __ArrayOfGroup {
                        __ArrayOf = MyArrayOfObjectSIn;
                        __ArrayOf = MyArrayOfObjectSOut;
                        __Row Tag1 {
                            MyArrayOfObjectSIn = __Expression { __String = "&LimitStruct_100"; }
                        }
                    }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = LimitStructArrayOfMethod;
                    __ArrayOfGroup {
                        __ArrayOf = MyArrayOfObjectSIn;
                        __ArrayOf = MyArrayOfObjectSOut;
                        __Row Tag2 {
                            MyArrayOfObjectSIn = __Expression { __String = "&LimitStruct_10"; }
                        }
                        __Row Tag3 {
                        }
                    }
                }
            }
        }
    }
    __StartNode = Test_1;
}
