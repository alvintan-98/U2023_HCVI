Unison:U1.0b:S5.1;

__TestProg CTestDlog {
    __AdapterBoard = OneToOne;
    __Flow = MainFlow;
    __DlogAllTestDescInfo = __True;
}
__PinType diag_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard OneToOne {
	__Pin { __Name = A00; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_32; }
	}
	__Pin { __Name = A01; __XCoord = (600,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_1; __SlotChannel[2] = Slot1.DP_33; }
	}
	__Pin { __Name = B00; __XCoord = (480,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_16; __SlotChannel[2] = Slot1.DP_48; }
	}
	__Pin { __Name = B01; __XCoord = (600,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_17; __SlotChannel[2] = Slot1.DP_49; }
	}
	__MaxSite = 2;
}
__BinMap MainBinMap {
    __Bin GoodDUT = 1;
    __Bin BadDUT = 2;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin GoodDUT {
    __Number = 1000;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BadDUT {
    __Number = 2000;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow MainFlow {
    OnStart = StartFlow;
    OnLoad = OnLoadFlow;
    OnReset = evDefaultReset;
    OnPowerDown = PowerDownFlow;
    OnInitFlow = InitFlow;
    __LoopNotify = __False;
}
__SubFlow StartFlow {
    __ConcurrentTestGroup CTest_1 {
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
            __Entry[0] = EntryFuncCTest;
            __Exit[0] = ExitFuncCTest;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section Section1 { 
                __TestGroup = UTest_0;
            } 
            __Section Section2 { 
                __TestGroup = UTest_1;
            } 
            __Execution { 
                __Phase = UTest_1.Block_0 1;
                __Phase = UTest_0.Block_0 1;
                __Phase = UTest_0.Block_0 3;
                __Phase = UTest_0.Block_1 1;
                __Phase = UTest_1.Block_0 3;
                __Phase = UTest_0.Block_1 3;
            }
        }
    }
    __Node GoodDUT_47 {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __Exec = GoodDUT;
    }
    __Node BadDUT_48 {
        __XCoord = (45,200);
        __InputPosition = 0;
        __TestID = "";
        __Exec = BadDUT;
    }
    __TestGroup UTest_0 {
        __TestID = "2000000";
        __Exec = __Test {
            __Entry[0] = EntryFunc0;
            __Exit[0] = ExitFunc0;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DlogTest;
                    MyFloat1 = __Expression { __String = "1.0"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DlogTest;
                    MyFloat1 = __Expression { __String = "2.0"; }
                }
            }
        }
    }
    __TestGroup UTest_1 {
        __TestID = "3000000";
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DlogTest2;
                    MyFloat2 = __Expression { __String = "0.0"; }
                }
            }
        }
    }
    __StartNode = CTest_1;
    __PortConnections {
        CTest_1 __Port[0] = GoodDUT_47;
        CTest_1 __Port[1] = BadDUT_48;
    }
}
__FunctionCall EntryFunc0 {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'EntryUTest0'"; }
}
__FunctionCall EntryFunc1 {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'EntryUTest1'"; }
}
__FunctionCall ExitFunc0 {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'ExitUTest0'"; }
}
__FunctionCall ExitFunc1 {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'ExitUTest1'"; }
}
__FunctionCall EntryFuncCTest {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'EntryCTest'"; }
}
__FunctionCall ExitFuncCTest {
    __Function = EntryExitDlog;
    str = __Expression { __String = "'ExitCTest'"; }
}
