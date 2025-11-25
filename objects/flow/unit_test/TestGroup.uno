Unison:U1.0:S4.2;
__TestProg FlowTest {
    __ParamCheck = 0;
    __AdapterBoard = SimpleAdapter;
    __Flow = MainFlow;
    __BinMap = SimpleBins;
}
__AdapterBoard SimpleAdapter {
	__Pin { __Name = Data0; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_10; __SlotChannel[3] = Slot18.DP_4; __SlotChannel[4] = Slot18.DP_14; }
	}
	__Pin { __Name = Data1; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot16.DP_11; __SlotChannel[3] = Slot18.DP_5; __SlotChannel[4] = Slot18.DP_15; }
	}
	__Pin { __Name = Data2; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot16.DP_12; __SlotChannel[3] = Slot18.DP_6; __SlotChannel[4] = Slot15.DP_0; }
	}
	__Pin { __Name = Data3; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot16.DP_13; __SlotChannel[3] = Slot18.DP_7; __SlotChannel[4] = Slot15.DP_1; }
	}
	__Pin { __Name = Vcc; __XCoord = (0,0); __Shape = 0; __PinType = PowerPin; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_4; __SlotChannel[2] = Slot2.VI_5; __SlotChannel[3] = Slot2.VI_6; __SlotChannel[4] = Slot2.VI_7; }
	}
	__MaxSite = 4;
}
__PinGroup All_Pins {
	__Group = __Expression { __String = "Data0+Data1+Data2+Data3"; }
}
__PinType DigitalPin {
__Type = DigitalPin;
    __Mux = __False;
}
__PinType PowerPin {
__Type = VIPin;
}
__Flow MainFlow {
    OnStart = StartFlow;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow StartFlow {
    __Node FlowNode_1 {
        __XCoord = (117,71);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = FirstTest;
    }
    __Node FlowNode_2 {
        __XCoord = (247,79);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "2000000";
        __Exec = SecondTest;
    }
    __Node ThirdTest_3 {
        __XCoord = (400,80);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "3000000";
        __Exec = ThirdTest;
    }
    __Node FlowNode_4 {
        __XCoord = (500,80);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 190;
        }
        __InputPosition = 267;
        __TestID = "4000000";
        __Exec = ThirdTest;
    }
    __Node Pass_Node {
        __XCoord = (404,144);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __Node Fail_Node {
        __XCoord = (169,229);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = FlowNode_1;
    __PortConnections {
        FlowNode_1 __Port[0] = FlowNode_2;
        FlowNode_1 __Port[1] = Fail_Node;
        FlowNode_2 __Port[0] = ThirdTest_3;
        FlowNode_2 __Port[1] = Fail_Node;
        ThirdTest_3 __Port[0] = FlowNode_4;
        ThirdTest_3 __Port[1] = Fail_Node;
        FlowNode_4 __Port[0] = Pass_Node;
        FlowNode_4 __Port[1] = Fail_Node;
    }
}
__Test FirstTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Method1;
        __TestMethod {
            __Name = FirstMethod;
        }
    }
}
__Test SecondTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Method2;
        __TestMethod {
            __Name = SecondMethod;
        }
    }
}
__Test ThirdTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __Block[0] = {
        __Title = Method3;
        __TestMethod {
            __Name = ThirdMethod;
        }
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
__SubFlow CTestFlow {
    __ConcurrentTestGroup CTest_1 {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID[0] = "1000000";
        __TestID[1] = "2000000";
        __TestID[2] = "3000000";
        __TestID[3] = "4000000";
        __Exec = __ConcurrentTest {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section section1 { 
                __Test = UTest_0;
            } 
            __Section section2 { 
                __Test = UTest_1;
            } 
            __AutoBasePeriod = __True;
            __Execution { 
                __Phase = UTest_1.Block_0 1;
                __Phase = UTest_1.Block_0 3;
                __Phase = UTest_0.Block_0 1;
                __Phase = UTest_0.Block_0 3;
            }
        }
    }
    __TestGroup UTest_0 {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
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
    __TestGroup UTest_1 {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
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
    __Node GoodDUT_47 {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __Node BadDUT_48 {
        __XCoord = (45,200);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __StartNode = CTest_1;
    __PortConnections {
        CTest_1 __Port[0] = GoodDUT_47;
        CTest_1 __Port[1] = BadDUT_48;
    }
}
