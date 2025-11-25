Unison:SyntaxRevisionU1909.12;

__TestProg SimpleTestProg {
    __ParamCheck = 1;
    __AdapterBoard = Null_lb;
    __Flow = PassFlow;
    __BinMap = SimpleTestBinMap;
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __LimitTable = MyTable;
    __DatalogObject[0] {
        __Method = UnisonDatalog;
        __Format = ASCII;
        __Mode = __Immediate;
        __Type = __Production;
        __SamplingSize = 1;
        __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
        __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
        __Attribute ASCIIDatalogInColumns = __False;
        __Attribute ASCIIOptimizeForUnscaledValues = __False;
        __Attribute ASCIIShortSummary = __False;
        __Attribute ASCIISummaryOnly = __False;
        __Attribute ASCIIWaferSublotSummary = __True;
        __Attribute AppendPinName = __True;
        __Attribute EnableDebugText = __False;
        __Attribute EnableScan2007 = __False;
        __Attribute EnableVerbose = __False;
        __Attribute EnhancedFunctionalChars = __False;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __False;
    }
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x7fc019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
    __SearchPaths {
      "$CUSTOMER_DIR/unison/ltx/methods";
      "$CUSTOMER_DIR/unison/ltx/libraries";
      "$CUSTOMER_DIR/unison/site/methods";
      "$CUSTOMER_DIR/unison/site/libraries";
      "./";
    }
}

__Flow PassFlow {
    OnStart = PassSubFlow;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}

__SubFlow PassSubFlow {
    __TestGroup PassingTest {
        __XCoord = (437,59);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 181;
        }
        __InputPosition = 277;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __Result = __Expression { __String = "#"; __Mode = Output; }
                __TestMethod {
                    __Name = MyTMExecMethod;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = floatParam;
                        __ArrayOf = limitStructParam;
                        __ArrayOf = floatOutputParam;
                        __ArrayOf = outputParam;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row ER0 {
                            Enable = __Expression { __String = "TRUE"; }
                            floatParam = __Expression { __String = ".5V"; }
                            limitStructParam = __Expression { __String = "@10001"; }
                        }
                        __Row ER1 {
                            Enable = __Expression { __String = "TRUE"; }
                            floatParam = __Expression { __String = ".6V"; }
                            limitStructParam = __Expression { __String = "@10001"; }
                        }
                        __Row ER2 {
                            Enable = __Expression { __String = "TRUE"; }
                            floatParam = __Expression { __String = "1V"; }
                            limitStructParam = __Expression { __String = "@10001"; }
                        }
                        __Row ER3 {
                            Enable = __Expression { __String = "TRUE"; }
                            floatParam = __Expression { __String = ".2"; }
                            limitStructParam = __Expression { __String = "@10001"; }
                        }

                    }
                }
                __Setup = __DeviceSetup {
                    __Row DS0 {
                        __Task = Vih;
                        __Pins = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007"; __Type = PIN; }
                        __Value = __Expression { __String = "1V"; __Type = V; }
                    }
                    __Row DS1 {
                        __Task = Vil;
                        __Pins = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007"; __Type = PIN; }
                        __Value = __Expression { __String = "0V"; __Type = V; }
                    }
                    __Row DS2 {
                        __Task = FunctionCall;
                        __Value = __Expression { __String = "&DeviceSetupFC"; __Type = EXPR_OBJECT_REF<FunctionCall>; }
                    }
                }
                __ResultsProcessing RP0 {
                    __Name = MyFunctionCall;
                    param = __Expression { __String = "0.5"; }
                }
            }
        }
    }
    __Node FlowNode_0 {
        __XCoord = (633,85);
        __InputPosition = 275;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassBin;
    }
    __Node FlowNode_1 {
        __XCoord = (526,203);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailBin;
    }
    __StartNode = PassingTest;
    __PortConnections {
        PassingTest __Port[0] = FlowNode_0;
        PassingTest __Port[1] = FlowNode_1;
    }
}

__AdapterBoard Null_lb {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = null_pt; 
        __Connection[0] { }
    }
    __MaxSite = 4;
}

__PinType null_pt {
    __Type = NullPin;
}

__Bin evResetBin {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}

__SubFlow evDefaultReset {
    __Node FlowNode_9 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_9;
}

__BinMap SimpleTestBinMap {
    __Bin PassBin = 0;
    __Bin FailBin = 1;
    __Bin evDefaultBin = 0;
    __Bin evResetBin = 0;
}

__Bin evDefaultBin {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin PassBin {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin FailBin {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__PinType digital {
    __Type = DigitalPin;
}
__PinType ExecuteResultsProcessingRow {
    __Type = NullPin;
}
__GraphicalDebug a {
    __Row "DIGITAL_GX1" { 
    } 
    __Row "DIGITAL_GX1_256" { 
    } 
    __Row "VI_GX1_256" { 
    } 
    __Row "TMU_GX1_256" { 
    } 
    __Row "VI_GX1" { 
    } 
    __Row "TMU_GX1" { 
    } 
}
__PinType vi {
    __Type = VIPin;
}
__FunctionCall DeviceSetupFC {
    __Function = DeviceSetupFunctionCall;
    param = __Expression { __String = "'EntrySetup'"; }
}
__LimitTable MyTable {
    __CSVFile = "./Limits.csv";
    __GBSetting = __Off;
}
