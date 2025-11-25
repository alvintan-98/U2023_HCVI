Unison:SyntaxRevision6.310000;

__TestProg myTestProg {
        __AdapterBoard = Site16;
}

__PinType In_Type {
    __Type = DigitalPin;
}

// got this out of one of Ian's programs but had to change the tester channel numbers
// his were 1344 - 1359 and that doesn't work with an EX_FX1 sim
__AdapterBoard Site16 {
	__Pin { __Name = DummyPin; __Ppid = "15"; __XCoord = (120,120); __Shape = 16; __PinType = In_Type; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_1; __SlotChannel[3] = Slot16.DP_2; __SlotChannel[4] = Slot16.DP_3; __SlotChannel[5] = Slot16.DP_4; __SlotChannel[6] = Slot16.DP_5; __SlotChannel[7] = Slot16.DP_6; __SlotChannel[8] = Slot16.DP_7; __SlotChannel[9] = Slot16.DP_8; __SlotChannel[10] = Slot16.DP_9; __SlotChannel[11] = Slot16.DP_10; __SlotChannel[12] = Slot16.DP_11; __SlotChannel[13] = Slot16.DP_12; __SlotChannel[14] = Slot16.DP_13; __SlotChannel[15] = Slot16.DP_14; __SlotChannel[16] = Slot16.DP_15; }
	}
	__MaxSite = 16;
}


__PinType pwt_pt {
    __Type = DigitalPin;
}
/*
__AdapterBoard Site4 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; }
	}
	__MaxSite = 4;
}
*/
__SubFlow SubFlowForSyncTest {
    __TestGroup Node0 {
        __XCoord = (50,176);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "25000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node1 {
        __XCoord = (195,176);
        __Port[0] {
            __PortPosition = 57;
        }
        __Port[1] {
            __PortPosition = 91;
        }
        __Port[2] {
            __PortPosition = 132;
        }
        __InputPosition = 277;
        __TestID = "26000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "Site(.Result = TM_RESULT:TM_PASS, FALSE, FALSE, FALSE)"; }
            __PortExpression[1] = __Expression { __String = "Site(FALSE,.Result = TM_RESULT:TM_PASS, FALSE,  FALSE)"; }
            __PortExpression[2] = __Expression { __String = "TRUE"; }            __Entry[0] = MyFuncCall;
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node2 {
        __XCoord = (369,54);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 274;
        __TestID = "27000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node3 {
        __XCoord = (372,185);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 278;
        __TestID = "28000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node4 {
        __XCoord = (378,327);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "29000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node5 {
        __XCoord = (582,96);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "30000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node6 {
        __XCoord = (581,289);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 271;
        __TestID = "31000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node7 {
        __XCoord = (730,186);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 278;
        __TestID = "32000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Node8 {
        __XCoord = (916,185);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 284;
        __TestID = "33000000";
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __StartNode = Node0;
    __PortConnections {
        Node0 __Port[0] = Node1;
        Node1 __Port[0] = Node2;
        Node1 __Port[1] = Node3;
        Node1 __Port[2] = Node4;
        Node2 __Port[0] = Node5;
        Node3 __Port[0] = Node5;
        Node4 __Port[0] = Node6;
        Node5 __Port[0] = Node7;
        Node6 __Port[0] = Node7;
        Node7 __Port[0] = Node8;
    }
}

__FunctionCall MyFuncCall {
    __WrapCells = __True;
    __Function = MyOnLoadAddFunc;
    int1 = __Expression { __String = "5"; }
    int2 = __Expression { __String = "6"; }
}

__SubFlow NewSubFlowForSyncTest {
    __TestGroup NewNodeA {
        __XCoord = (582,96);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "30000000";
        __SyncPoint = __True;
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup NewNodeB {
        __XCoord = (582,96);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "30000000";
        __SyncPoint = __True;
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup NewNodeC {
        __XCoord = (582,96);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "30000000";
        __SyncPoint = __True;
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup NewNodeD {
        __XCoord = (582,96);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "30000000";
        __SyncPoint = __True;
        __Exec = __Test {
            __Entry[0] = MyFuncCall;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "0"; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = MakeReadyParamCheck;
                    DisplayInt1 = __Expression { __String = "TRUE"; }
                    MyInt1 = __Expression { __String = "-1"; }
                    DisplayFloat = __Expression { __String = "#"; __Mode = Output; }
                    MyFloat = __Expression { __String = "3"; }
                }
            }
        }
    }
    __StartNode = NewNodeA;
    __PortConnections {
        NewNodeA __Port[0] = NewNodeB;
        NewNodeB __Port[0] = NewNodeC;
        NewNodeC __Port[0] = NewNodeD;
        NewNodeD __Port[0] = NewNodeA;
    }
}

