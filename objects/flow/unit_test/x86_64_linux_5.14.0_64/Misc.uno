Unison:SyntaxRevision1903.8;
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
__SubFlow StartFlow {
    __TestGroup TestGroup_1 {
        __XCoord = (31,57);
        __Port[0] {
            __PortPosition = 83;
        }
        __Port[1] {
            __PortPosition = 125;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "Site(TRUE, TRUE, FALSE, FALSE)"; }
            __PortExpression[1] = __Expression { __String = "Site(FALSE, FALSE, TRUE, TRUE)"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "1"; }
                }
            }
        }
    }
    __Node GoodDUT_12 {
        __XCoord = (801,323);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __Node BadDUT_13 {
        __XCoord = (380,435);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail;
    }
    __TestGroup TestGroup_10 {
        __XCoord = (150,59);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 274;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __SyncPoint = __True;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "FALSE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "10"; }
                }
            }
        }
    }
    __TestGroup TestGroup_11 {
        __XCoord = (271,59);
        __Port[0] {
            __PortPosition = 65;
        }
        __Port[1] {
            __PortPosition = 101;
        }
        __Port[2] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "3000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "Site(TRUE, TRUE, FALSE, FALSE)"; }
            __PortExpression[1] = __Expression { __String = "Site(FALSE,FALSE,TRUE,FALSE)"; }
            __PortExpression[2] = __Expression { __String = "Site(FALSE,FALSE,FALSE,TRUE)"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "11"; }
                }
            }
        }
    }
    __TestGroup TestGroup_12 {
        __XCoord = (397,16);
        __Port[0] {
            __PortPosition = 92;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 275;
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc2;
                }
            }
        }
    }
    __TestGroup TestGroup_13 {
        __XCoord = (449,107);
        __Port[0] {
            __PortPosition = 165;
        }
        __Port[1] {
            __PortPosition = 199;
        }
        __InputPosition = 277;
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "13"; }
                }
            }
        }
    }
    __TestGroup TestGroup_14 {
        __XCoord = (527,212);
        __Port[0] {
            __PortPosition = 79;
        }
        __Port[1] {
            __PortPosition = 0;
        }
        __InputPosition = 271;
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __SyncPoint = __True;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "Site(FALSE,FALSE,TRUE,FALSE)"; }
            __PortExpression[1] = __Expression { __String = "Site(FALSE,FALSE,FALSE,TRUE)"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "14"; }
                }
            }
        }
    }
    __TestGroup TestGroup_15 {
        __XCoord = (644,167);
        __Port[0] {
            __PortPosition = 62;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 252;
        __TestID = "8000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "15"; }
                }
            }
        }
    }
    __TestGroup TestGroup_16 {
        __XCoord = (777,113);
        __Port[0] {
            __PortPosition = 166;
        }
        __Port[1] {
            __PortPosition = 197;
        }
        __InputPosition = 278;
        __TestID = "7000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __SyncPoint = __True;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = MyFunc;
                    FuncNum = __Expression { __String = "16"; }
                }
            }
        }
    }
    __StartNode = TestGroup_1;
    __PortConnections {
        TestGroup_1 __Port[0] = TestGroup_10;
        TestGroup_1 __Port[1] = TestGroup_10;
        TestGroup_10 __Port[0] = TestGroup_11;
        TestGroup_10 __Port[1] = BadDUT_13;
        TestGroup_11 __Port[0] = TestGroup_12;
        TestGroup_11 __Port[1] = TestGroup_13;
        TestGroup_11 __Port[2] = TestGroup_14;
        TestGroup_12 __Port[0] = TestGroup_16;
        TestGroup_12 __Port[1] = BadDUT_13;
        TestGroup_13 __Port[0] = TestGroup_14;
        TestGroup_13 __Port[1] = BadDUT_13;
        TestGroup_14 __Port[0] = TestGroup_15;
        TestGroup_14 __Port[1] = TestGroup_16;
        TestGroup_15 __Port[0] = TestGroup_16;
        TestGroup_15 __Port[1] = BadDUT_13;
        TestGroup_16 __Port[0] = GoodDUT_12;
        TestGroup_16 __Port[1] = BadDUT_13;
    }
}
__FunctionCall MySuspendCall14 {
    __Function = MySuspend;
    SusNum = __Expression { __String = "14"; }
}
__FunctionCall MySuspendCall11 {
    __Function = MySuspend;
    SusNum = __Expression { __String = "11"; }
}
__SuspendState SuspendState14 {
    __Entry[0] = MySuspendCall14;
}
__SuspendState SuspendState11 {
    __Entry[0] = MySuspendCall11;
}

__Mask VI_SpecMask {
    VDD = Typ;
    CatSelector = Meas;
}
__Spec VI_Spec {
    __Category Cat_1 {
        VDD = "100mV";
        CatSelector = "0";
    }
    __Category Cat_2 {
        __Inherit Cat_1;
        VDD = "80mV";
    }
    __Category Cat_3 {
        __Inherit Cat_1;
        VDD = "120mV";
    }
    __ParamGlobals {
            VDD { __Type = V; }
            CatSelector { __Type = SCALAR; }
    }
}
__SubFlow OnStart_S {
    __Node FlowNode_29 {
        __XCoord = (506,235);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __TestGroup SetCategory_T {
        __XCoord = (163,260);
        __Port[0] {
            __PortPosition = 1;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 91;
        __SpecPairs {
            VI_Spec = __Expression { __String = "CatSelector"; __Type = INTEGER; }
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = VI_SpecMask;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup StartCat_T {
        __XCoord = (278,392);
        __Port[0] {
            __PortPosition = 351;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 101;
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "0->CatSelector"; }
        }
    }
    __StartNode = StartCat_T;
    __PortConnections {
        SetCategory_T __Port[0] = FlowNode_29;
        StartCat_T __Port[0] = SetCategory_T;
    }
    __Background {
        __String = "Init CatSelector to 0";
        __Data = (0,0,370,425,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Select correct Spec Category";
        __Data = (0,0,24,221,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "DUT test flow to be executed for each category";
        __Data = (0,0,215,121,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
