Unison:U1.0:S4.3;
__TestProg MyProgram {
    __ParamCheck = 0;
    __AdapterBoard = Site5;
    __Flow = OldFlow_0;
    __BinMap = __BinMap {
        __Bin evDefaultBin = 0;
        __Bin evResetBin = 0;
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
    __SearchPaths {
      "$CUSTOMER_DIR/unison/ltx/methods";
      "$CUSTOMER_DIR/unison/ltx/libraries";
      "$CUSTOMER_DIR/unison/ltx/code_templates";
      "$CUSTOMER_DIR/unison/site/methods";
      "$CUSTOMER_DIR/unison/site/libraries";
      "$CUSTOMER_DIR/unison/site/code_templates";
      "./";
    }
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow OldFlow_0 {
    OnStart = SubFlowInstance_0;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow SubFlowInstance_0 {
    __Node MySubFlow_17 {
        __XCoord = (395,145);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = MySubFlow;
    }
    __StartNode = MySubFlow_17;
}
__SubFlow MySubFlow {
    __Node FlowNode_8 {
        __XCoord = (354,137);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __TestGroup TestGroup_0 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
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
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "2"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "4"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
                __ResultsProcessing RP10 {
                    __EnableExpression = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "9"; }
                    __Comment = "Bad ResultsProcessing function.";
                }
                __ResultsProcessing RP4 {
                    __Name = resultsProcessingNoTestFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function that returns TM_NOTEST.";
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __ArrayOf = myIntArrayOfIn;
                        __ArrayOf = myIntArrayOfOut;
                        __Row MyRow {
                            myFloatArrayOfIn = __Expression { __String = "0.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "0"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                        __Row MyOtherRow {
                            myFloatArrayOfIn = __Expression { __String = "1.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "1"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup TestGroup_1 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000010";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_0;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing RP1_1 {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
            }
        }
    }
    __TestGroup TestGroup_2 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000020";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_0;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
                __ResultsProcessing RP1 {
                    __EnableExpression = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "9"; }
                    __Comment = "Bad ResultsProcessing function.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
            }
        }
    }
    __StartNode = FlowNode_8;
    __PortConnections {
        FlowNode_8 __Port[0] = TestGroup_0;
        TestGroup_0 __Port[0] = TestGroup_1;
        TestGroup_0 __Port[1] = TestGroup_1;
        TestGroup_1 __Port[0] = TestGroup_2;
        TestGroup_1 __Port[1] = TestGroup_2;
    }
    __TestGroup ResultsProcessingCellTest {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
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
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "2"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "4"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __ArrayOf = myIntArrayOfIn;
                        __ArrayOf = myIntArrayOfOut;
                        __Row MyRow {
                            myFloatArrayOfIn = __Expression { __String = "0.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "0"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                        __Row MyOtherRow {
                            myFloatArrayOfIn = __Expression { __String = "1.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "1"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                    }
                }
            }
        }
    }
}
__Flow OldFlow_1 {
    OnStart = SubFlowInstance_1;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow SubFlowInstance_1 {
    __Node MySubFlow_20 {
        __XCoord = (395,145);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = MySubFlow_1;
    }
    __StartNode = MySubFlow_20;
}
__SubFlow MySubFlow_1 {
    __Node FlowNode_10 {
        __XCoord = (354,137);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __TestGroup TestGroup_10 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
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
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "1"; }
                            RpResults = __Expression { __String = "#"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Result = __Expression { __String = "#"; }
                            Value = __Expression { __String = "#"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "7"; }
                            RpResults = __Expression { __String = "#"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Result = __Expression { __String = "#"; }
                            Value = __Expression { __String = "#"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunctionWithOutputParameter;
                    myFloat = __Expression { __String = "4.0"; }
                    myInt = __Expression { __String = "..Value"; }
                    __Comment = "Good ResultsProcessing function with output parameter.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "..outputFloat.RP1"; }
                    myInt = __Expression { __String = "..Value.MyRow"; }
                    __Comment = "Good ResultsProcessing function with input from output parameter.";
                }
                __ResultsProcessing RP3 {
                    __Name = resultsProcessingFunctionWithTmResultInputParameter;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    inputResult = __Expression { __String = "..Result.RP2"; }
                    __Comment = "Good ResultsProcessing function with input from ResultsProcessing result.";
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __ArrayOf = myIntArrayOfIn;
                        __ArrayOf = myIntArrayOfOut;
                        __Row MyRow {
                            myFloatArrayOfIn = __Expression { __String = "0.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "0"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                        __Row MyOtherRow {
                            myFloatArrayOfIn = __Expression { __String = "1.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "1"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup TestGroup_11 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000010";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_10;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
            }
        }
    }
    __TestGroup TestGroup_12 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000020";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_10;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
                __ResultsProcessing RP1 {
                    __EnableExpression = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "9"; }
                    __Comment = "Bad ResultsProcessing function.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
            }
        }
    }
    __StartNode = FlowNode_10;
    __PortConnections {
        FlowNode_10 __Port[0] = TestGroup_10;
        TestGroup_10 __Port[0] = TestGroup_11;
        TestGroup_10 __Port[1] = TestGroup_11;
        TestGroup_11 __Port[0] = TestGroup_12;
        TestGroup_11 __Port[1] = TestGroup_12;
    }
}
__Flow OldFlow_2 {
    OnStart = SubFlowInstance_2;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow SubFlowInstance_2 {
    __Node MySubFlow_30 {
        __XCoord = (395,145);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = MySubFlow_2;
    }
    __StartNode = MySubFlow_30;
}
__SubFlow MySubFlow_2 {
    __Node FlowNode_20 {
        __XCoord = (354,137);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __TestGroup TestGroup_20 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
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
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "1"; }
                            RpResults = __Expression { __String = "#"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Result = __Expression { __String = "#"; }
                            Value = __Expression { __String = "#"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "7"; }
                            RpResults = __Expression { __String = "#"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Result = __Expression { __String = "#"; }
                            Value = __Expression { __String = "#"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunctionWithOutputParameter;
                    myFloat = __Expression { __String = "4.0"; }
                    myInt = __Expression { __String = "..Value"; }
                    __Comment = "Good ResultsProcessing function with output parameter.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "..outputFloat.RP1"; }
                    myInt = __Expression { __String = "..Value.MyRow"; }
                    __Comment = "Good ResultsProcessing function with input from output parameter.";
                }
                __ResultsProcessing RP3 {
                    __Name = resultsProcessingFunctionWithTmResultInputParameter;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    inputResult = __Expression { __String = "..Result.RP2"; }
                    __Comment = "Good ResultsProcessing function with input from ResultsProcessing result.";
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __ArrayOf = myIntArrayOfIn;
                        __ArrayOf = myIntArrayOfOut;
                        __Row MyRow {
                            myFloatArrayOfIn = __Expression { __String = "0.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "0"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                        __Row MyOtherRow {
                            myFloatArrayOfIn = __Expression { __String = "1.0"; }
                            myFloatArrayOfOut = __Expression { __String = "#"; }
                            myIntArrayOfIn = __Expression { __String = "1"; }
                            myIntArrayOfOut = __Expression { __String = "#"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup TestGroup_21 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000010";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_20;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
            }
        }
    }
    __TestGroup TestGroup_22 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000020";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_20;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
                __ResultsProcessing RP1 {
                    __EnableExpression = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "9"; }
                    __Comment = "Bad ResultsProcessing function.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
            }
        }
    }
    __StartNode = FlowNode_20;
    __PortConnections {
        FlowNode_20 __Port[0] = TestGroup_20;
        TestGroup_20 __Port[0] = TestGroup_21;
        TestGroup_20 __Port[1] = TestGroup_21;
        TestGroup_21 __Port[0] = TestGroup_22;
        TestGroup_21 __Port[1] = TestGroup_22;
    }
}
__Flow OldFlow_3 {
    OnStart = SubFlowInstance_3;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow SubFlowInstance_3 {
    __Node MySubFlow_40 {
        __XCoord = (395,145);
        __Port[0] {
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = MySubFlow_3;
    }
    __StartNode = MySubFlow_40;
}
__SubFlow MySubFlow_3 {
    __Node FlowNode_30 {
        __XCoord = (354,137);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __TestGroup TestGroup_30 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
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
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "1"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "7"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunctionWithOutputParameter;
                    myFloat = __Expression { __String = "4.0"; }
                    myInt = __Expression { __String = "..Value"; }
                    __Comment = "Good ResultsProcessing function with output parameter.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "..outputFloat.RP1"; }
                    myInt = __Expression { __String = "..Value.MyRow"; }
                    __Comment = "Good ResultsProcessing function with input from output parameter.";
                }
                __ResultsProcessing RP3 {
                    __Name = resultsProcessingFunctionWithTmResultInputParameter;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    inputResult = __Expression { __String = "..Result.RP2"; }
                    __Comment = "Good ResultsProcessing function with input from ResultsProcessing result.";
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                    __ArrayOfGroup {
                        __ArrayOf = myFloatArrayOfIn;
                        __ArrayOf = myFloatArrayOfOut;
                        __ArrayOf = myIntArrayOfIn;
                        __ArrayOf = myIntArrayOfOut;
                        __Row MyRow {
                            myFloatArrayOfIn = __Expression { __String = "0.0"; }
                            myIntArrayOfIn = __Expression { __String = "0"; }
                        }
                        __Row MyOtherRow {
                            myFloatArrayOfIn = __Expression { __String = "1.0"; }
                            myIntArrayOfIn = __Expression { __String = "1"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup TestGroup_31 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000010";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_30;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
            }
        }
    }
    __TestGroup TestGroup_32 {
        __XCoord = (478,259);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000020";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGroup_30;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
                __ResultsProcessing {
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MultArrayOf;
                }
                __ResultsProcessing RP1 {
                    __EnableExpression = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "9"; }
                    __Comment = "Bad ResultsProcessing function.";
                }
                __ResultsProcessing RP2 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "Good ResultsProcessing function.";
                }
            }
        }
    }
    __StartNode = FlowNode_30;
    __PortConnections {
        FlowNode_30 __Port[0] = TestGroup_30;
        TestGroup_30 __Port[0] = TestGroup_31;
        TestGroup_30 __Port[1] = TestGroup_31;
        TestGroup_31 __Port[0] = TestGroup_32;
        TestGroup_31 __Port[1] = TestGroup_32;
    }
}
__DeviceSetup wake_up_routine {
    __Row SR1 {
        __Task = Vref;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "0.44V"; __Type = V; }
    }
    __Row SR2 {
        __Task = Vref;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "0.33V"; __Type = V; }
    }
    __Row SR3 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_0"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
    __Row SR4 {
        __Task = Vref;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "2V"; __Type = V; }
    }
    __Row SR5 {
        __Task = Rlv;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __Type = Ohm; }
    }
}
__DeviceSetup DeviceSetup_0 {
    __Row DS1 {
        __Task = DriveState;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "DS_DriveState:Off"; __Type = DS_DriveState:; }
    }
    __Row DS2 {
        __Task = DriveMode;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "DS_DriveMode:Pattern"; __Type = DS_DriveMode:; }
    }
    __Row DS3 {
        __Task = Vref;
        __Pins = __Expression { __String = "A_in"; __Type = PIN; }
        __Value = __Expression { __String = "1.5V"; __Type = V; }
    }
    __Row DS0 {
        __Task = FunctionCall;
        __Value = __Expression { __String = "&MyFunctionCall"; __Type = EXPR_OBJECT_REF<FunctionCall>; }
    }
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_14 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_14;
}
