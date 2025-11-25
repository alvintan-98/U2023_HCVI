Unison:SyntaxRevision7.000000;
__TestProg TestProg {
    __Flow = MainFlow;
    __AdapterBoard = Simple;
}
__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__AdapterBoard Simple {
	__Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; }
	}
	__Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup AllPins {
	__Group = __Expression { __String = "P000+P001"; }
}
__Spec DCSpec {
    __Category DCCat1 {
        vil = "0V";
        vih = "3V";
        vol = "1V";
        voh = "Site(2V, 2.1V)";
        iol = "4mA";
        ioh = "-4mA";
    }
    __ParamGlobals {
            vil { __Type = V; }
            vih { __Type = V; }
            vol { __Type = V; }
            voh { __Type = V; }
            iol { __Type = A; }
            ioh { __Type = A; }
    }
}
__Mask DCMask {
    vil = Typ;
    vih = Typ;
    vol = Typ;
    voh = Typ;
    iol = Typ;
    ioh = Typ;
}
__SubFlow StartFlow {
    __TestGroup TestGroup1 {
        __XCoord = (480,100);
        __Port[0] {
            __PortPosition = 360;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "52000000";
        __Exec = __Test {
            __Entry[0] = LevelsExpr;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block0;
                __TestMethod {
                    __Name = ExecFunctionExpr;
                    Param = __Expression { __String = "LevelsExpr.Voh.Levels1"; }
                }
            }
        }
    }
    __StartNode = TestGroup1;
}
__Flow MainFlow {
    OnStart = StartFlow;
}
__Levels LevelsExpr {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = Levels1;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    }
}
__Axis AxisExpr {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllPins"; }
        __Start = __Expression { __String = "1V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "voh";
    }
}
__Shmoo ShmooExpr {
    __Title = "Title Expr";
    __Axis = AxisExpr;
    __TestSpace {
        __TestGroupEnable = __False;
        __ByPin = __False;
        __Algorithm = "SCAN";
    }
}
