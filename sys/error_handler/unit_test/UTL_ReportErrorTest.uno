Unison:SyntaxRevision1909.3;
__PinType TypeOne {
    __Type = DigitalPin;
}
__PinType TypeTwo {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "7.0V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
}
__PinType TypeThree {
    __Type = CBitPin;
}
__PinType TypeFour {
    __Type = DigitalPin;
    Min {
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "1V"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "4V"; }
    }
}

__PinType TypeFive {
    __Type = DigitalPin;
    Min {
        Vil = __Expression { __String = "-500mV"; }
        Vih = __Expression { __String = "500mV"; }
    }
    Max {
        Vil = __Expression { __String = "2.5V"; }
        Vih = __Expression { __String = "3.5V"; }
    }
}
__PinType TypeSix {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-3mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "4mA"; }
    }
}
__PinType TypeSeven {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-500mV"; }
    }
    Max {
        PinVoltage = __Expression { __String = "3.3V"; }
    }
}
__AdapterBoard Adapt {
    __Pin { __Name = PinOne; __Ppid = "1"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = PinTwo; __Ppid = "2"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = PinThree; __Ppid = "3"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = PinFour; __Ppid = "4"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = PinFive; __Ppid = "5"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = PinSix; __Ppid = "5"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = PinSeven; __Ppid = "5"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Background {
        __Data = (3,0,460,208,146,170,15,3,1,0,281,237,0,0,1,1);
    }
    __SyncToConfig = __True;
}
__PinGroup GroupOne {
    __Group = __Expression { __String = " PinOne"; }
}
__PinGroup GroupTwo {
    __Group = __Expression { __String = " PinTwo"; }
}
__PinGroup GroupThree {
    __Group = __Expression { __String = " PinThree"; }
}
__PinGroup GroupFour {
    __Group = __Expression { __String = " PinFour"; }
}
__PinGroup GroupOneTwo {
    __Group = __Expression { __String = " PinOne+PinTwo"; }
}
__PinGroup GroupThreeFour {
    __Group = __Expression { __String = " PinThree+PinFour"; }
}
__PinGroup GroupAll {
    __Group = __Expression { __String = " GroupOneTwo+GroupThreeFour"; }
}
__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    OnWaferStart = main_OnWaferStart;
    OnWaferEnd = main_OnWaferEnd;
    __LoopNotify = __False;
}
__Bin PassAll {
    __Number = 0;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__TestProg Simple {
    __ParamCheck = 0;
        __AdapterBoard = Adapt;
        __Flow = main;
        __BinMap = Simple_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = PinVarsHUTLib.utso;
   __Path = "./";
}
__Bin FailShorts {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__SubFlow main_OnStart {
    __Node main_OnStart_0_0 {
        __XCoord = (74,52);
        __Port[0] {
            __PortPosition = 3;
        }
        __InputPosition = 0;
        __TestID = "1";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_12 {
        __XCoord = (340,53);
        __Port[0] {
            __PortPosition = 3;
        }
        __Port[1] {
            __PortPosition = 7;
        }
        __InputPosition = 0;
        __TestID = "6";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node PassAll_13 {
        __XCoord = (490,105);
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassAll;
    }
    __Node FailShorts_14 {
        __XCoord = (256,239);
        __InputPosition = 0;
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailShorts;
    }
    __StartNode = main_OnStart_0_0;
    __PortConnections {
        main_OnStart_0_0 __Port[0] = FlowNode_12;
        FlowNode_12 __Port[0] = PassAll_13;
        FlowNode_12 __Port[1] = FailShorts_14;
    }
}
__SubFlow main_OnWaferStart {
    __Node main_OnWaferStart_0_1 {
        __XCoord = (395,72);
        __InputPosition = 0;
        __TestID = "3";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferStart_0_1;
}
__SubFlow main_OnWaferEnd {
    __Node main_OnWaferEnd_0_2 {
        __XCoord = (561,126);
        __TestID = "4";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferEnd_0_2;
}


__BinMap Simple_BM {
    __Bin PassAll = 1;
    __Bin FailShorts = 10;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_20 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_20;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
