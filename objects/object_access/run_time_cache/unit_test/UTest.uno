Unison:SyntaxRevision1909.3;

__FunctionCall MyArithFuncCall {
    __Function = MyArithFunc;
    arg1 = __Expression { __String = "50"; }
}

__SubFlow superFlow {
    __TestGroup UTestWithFuncCall {
        __XCoord = (200,77);
        __Port[0] {
            __PortPosition = 98;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = testBlock1;
                __TestMethod {
                    __Name = FunctionCallUser;
                    myFuncCall = __Expression { __String = "&MyArithFuncCall"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MyFunc2;
                    f1 = __Expression { __String = "5"; }
                    f2 = __Expression { __String = "6"; }
                    int1 = __Expression { __String = "7"; }
                    int2 = __Expression { __String = "8"; }
                }
            }
            __Block[2] = {
                __Title = ArrayOfBlock;
                __TestMethod {
                    __Name = GetArrayOfIntS1DElem;
                    __ArrayOfGroup {
                        __ArrayOf = myArrayOf;
                        __Row bob {
                            myArrayOf = __Expression { __String = "IntArray(1,2,3)"; }
                        }
                        __Row fred {
                            myArrayOf = __Expression { __String = "IntArray(4,5,6)"; }
                        }
                        __Row frank {
                            myArrayOf = __Expression { __String = "IntArray(1)"; }
                        }
                    }
                    index = __Expression { __String = "2"; }
                }
            }
            __Block[3] = {
                __Title = ArrayOfBlock2;
                __TestMethod {
                    __Name = GetArrayOfIntS1DElem;
                    __ArrayOfGroup {
                        __ArrayOf = myArrayOf;
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(1,2,3)"; }
                        }
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(4,5,6)"; }
                        }
                        __Row {
                            myArrayOf = __Expression { __String = "IntArray(1)"; }
                        }
                    }
                    index = __Expression { __String = "3"; }
                }
            }
        }
    }
    __Node bin1_56 {
        __XCoord = (420,233);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin1;
    }
    __Node bin2_57 {
        __XCoord = (209,229);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin2;
    }
    __Node UTestTmWithFCall_58 {
        __XCoord = (413,80);
        __Port[0] {
            __PortPosition = 95;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 263;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = UTestTmWithFCall;
    }
    __Node bin3_59 {
        __XCoord = (625,136);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = bin3;
    }
    __StartNode = UTestWithFuncCall;
    __PortConnections {
        UTestWithFuncCall __Port[0] = UTestTmWithFCall_58;
        UTestWithFuncCall __Port[1] = bin2_57;
        UTestTmWithFCall_58 __Port[0] = bin3_59;
        UTestTmWithFCall_58 __Port[1] = bin1_56;
    }
}
__LimitTable LimitTable_1 {
    __GBSetting = __Off;
    __LimitStruct 10 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0.0"; }
            __HighLimit = __Expression { __String = "1.0"; }
        }
    }
}
