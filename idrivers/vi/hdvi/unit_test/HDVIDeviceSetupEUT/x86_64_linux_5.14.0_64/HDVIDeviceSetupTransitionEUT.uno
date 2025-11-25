Unison:SyntaxRevisionU1909.12;

__OperatorVariable Verbose {
    __Comment = "To display the detail information. Verbose level 0 - 10";
    __Expression = __Expression { __String = "2"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable NegativeSetVoltageTransitionTest  {
    __Comment = "Enables/Disables this test.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable NegativeSetCurrentTransitionTest  {
    __Comment = "Enables/Disables this test.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable SetVoltageTransitionTest  {
    __Comment = "Enables/Disables this test.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable SetCurrentTransitionTest  {
    __Comment = "Enables/Disables this test.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable VmModeTest  {
    __Comment = "Enables/Disables this test.";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__PinType ViPinType1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
     Min {
        PinCurrent = __Expression { __String = "-0.128A"; }
        PinVoltage = __Expression { __String = "-6V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.128A"; }
        PinVoltage = __Expression { __String = "6V"; }
    }
}

__PinType ViPinType2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__AdapterBoard my_lb {
	__Pin { __Name = p1; __XCoord = (0,0); __Shape = 16; __PinType = ViPinType1; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot1.VI_3; }
	}
	__Pin { __Name = p2; __XCoord = (100,0); __Shape = 16; __PinType = ViPinType2; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot1.VI_4; }
	}
	__Pin { __Name = p3; __XCoord = (200,0); __Shape = 16; __PinType = ViPinType2; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_5; __SlotChannel[2] = @Slot1.VI_5; }
	}
	__Pin { __Name = p4; __XCoord = (300,0); __Shape = 16; __PinType = ViPinType2; 
		__Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_6; __SlotChannel[2] = @Slot1.VI_6; }
	}
	__MaxSite = 2;
    __SyncToConfig = __True;
}

__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow main_OnStart {
}
__SubFlow evDefaultReset {
    __Node evResetBin_6 {
        __XCoord = (-1,-1);
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_6;
}
__TestProg Dps1xDeviceSetup {
    __ParamCheck = 0;
    __AdapterBoard = my_lb;
    __Flow = main;
    __BinMap = Simple_BM;
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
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
    __Cache = HDVIDeviceSetupTransitionLIB.utso;
    __Path = "./";
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}

__BinMap Simple_BM {
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}