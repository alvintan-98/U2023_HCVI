Unison:SyntaxRevision2023.1;
__SubFlow DianaSubFlow {
    __TestGroup DianaUTest3 {
        __XCoord = (-1,-1);
        __Port[0] {
        }
        __Port[1] {
        }
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = NewBlockTitle;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __Result = __Expression { __String = "TM_RESULT:TM_TIMEOUT"; __Mode = Output; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = MyArithFunc;
                    arg1 = __Expression { __String = "40"; }
                }
            }
            __Block[1] = {
                __Title = DianaBlock2;
                __TestMethod {
                    __Name = MyTestMethod;
                    MyInt = __Expression { __String = "100"; }
                    MyFuncCall = __Expression { __String = "&MyArithFuncCall"; }
                }
            }
            __Block[2] = {
                __Title = DianaArrBlock;
                __TestMethod {
                    __Name = IntArrayFunc;
                    iarr = __Expression { __String = "IntArray(1,2,3,4,5,6,7,8,9,10)"; }
                }
            }
            __Block[3] = {
                __Title = DianaArrOfBlock;
                __TestMethod {
                    __Name = ArrayOfTimesTen;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __Row  {
                            myFloatArrayOfIn = __Expression { __String = "10.0"; }
                        }
                        __Row  {
                            myFloatArrayOfIn = __Expression { __String = "10.0"; }
                        }
                        __Row  {
                            myFloatArrayOfIn = __Expression { __String = "20.0"; }
                        }
                        __Row  {
                            myFloatArrayOfIn = __Expression { __String = "100.0"; }
                        }
                    }
                }
            }
            __Block[4] = {
                __Title = DianaArrOfBlock2;
                __TestMethod {
                    __Name = MultipleArrayOfGroups2;
                    __ArrayOfGroup {
                        __ArrayOf = intArray1;
                        __ArrayOf = intArray2;
                        __Row newint1 {
                            intArray1 = __Expression { __String = "1"; }
                            intArray2 = __Expression { __String = "2"; }
                        }
                        __Row int2 {
                            intArray1 = __Expression { __String = "111"; }
                            intArray2 = __Expression { __String = "222"; }
                        }
                        __Row int3 {
                            intArray1 = __Expression { __String = "11"; }
                            intArray2 = __Expression { __String = "22"; }
                        }
                    }
                    simpleInt = __Expression { __String = "3"; }
                    __ArrayOfGroup {
                        __ArrayOf = stringArray1;
                        __ArrayOf = stringArray2;
                        __Row  {
                            stringArray1 = __Expression { __String = "'string1'"; }
                            stringArray2 = __Expression { __String = "'string2'"; }
                        }
                    }
                    simpleString = __Expression { __String = "'mySimpleString'"; }
                }
            }
            __Block[5] = {
                __Title = TmResultFuncBlock;
                __Value = __Expression { __String = "TM_RESULT:TM_FAIL"; __Mode = Output; }
                __TestMethod {
                    __Name = MyScopedEnumFunc;
                }
            }
        }
    }
}
