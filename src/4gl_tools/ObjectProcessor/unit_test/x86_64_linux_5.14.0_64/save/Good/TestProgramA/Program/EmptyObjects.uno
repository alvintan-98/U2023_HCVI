Unison:SyntaxRevision2023.1;

__AdapterBoard emptyAdapterBoard {
}
__AdapterBoard adapterBoardEmptySubObjects {
    __Pin { __Name = P00; __XCoord = (0,0); __Shape = 0; 
        __Connection[0] { }
    }
    __Pin { __Name = P01; __XCoord = (0,0); __Shape = 0; 
        __Connection[0] { }
    }
    __Pin { __Name = P02; __XCoord = (0,0); __Shape = 0; 
        __Connection[0] { }
    }
    __Background {
        __Data = (0);
    }
        __SerMap {
            __Name = Site_Map_Both;
            __Type = SerMapSitesOnly;
            __PinGroupMap[0]  {
                __PinGroup = __Expression { __String = "P00+P01+P02"; __Type = PIN; }
                __Pin[0] { 
                    __Name = P00;
                }
                __Pin[1] { 
                    __Name = P01;
                }
            }
        }
        __SerMap {
            __Name = SerMap_2;
            __Type = SerMapRef;
        }
}
__AliasMap emptyAliasMap {
}
__AliasMap aliasMapEmptySubObjects {
    __Group {
        __NumData = 1;
    }
    __Group {
        __NumData = 0;
    }
}
__Axis emptyAxis {
    __NumberSteps = __Expression { __String = "20"; }
}
__Axis axisEmptySubObjects {
    __NumberSteps = __Expression { __String = "200"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllBids"; }
    }
}
__Bin emptyBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__BinMap emptyBinMap {
}
__Breakpoint emptyBreakpoint {
}
__Calibration emptyCalibration {
}
__ExtInterface emptyExternalInterface {
}
__Flow emptyFlow {
    __LoopNotify = __False;
}
__Flow flowEmptySubObjects {
    OnUsr0 = __SubFlow {
    }
    __LoopNotify = __False;
}
__FormatSet emptyFormatSet {
}
__FormatSet formatSetEmptySubObjects {
    __Format NRZ {
        __NumData = 1;
        __EventNames              { Entry }
        __IOVariation IOUnidirect {  }
        __IOVariation IOBidirect  {  }
    }
}
__FunctionCall emptyFunctionCall {
}
__FunctionCall functionCallEmptySubObjects {
    __Function = FCall2;
    __ArrayOfGroup {
        __ArrayOf = Arg;
        __Row  {
        }
    }
}
__GraphicalDebug emptyGraphicalDebug {
}
__ImmediateMode emptyImmediateMode {
    __BuildPath = "";
    __Source = "";
}
__Levels emptyLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
}
__Levels levelsEmptySubObjects {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
    }
    __Column[2] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "AllBids"; }
    }
}
__LimitTable emptyLimitTable {
    __GBSetting = __Off;
}
__LimitTable limitTableEmptySubObjects {
    __GBSetting = __Off;
    __LimitDefault {
        __Limits[0] {
            __LowLimit = __Expression { __String = "120"; }
        }
    }
    __FileHeader {
        __DowngradingEnable = __True;
        __BinPriority = __ExecutionOrder;
        __QAKeepProductionPassBin = __True;
        __QALimitsRequired = __False;
        __QASampleAllSites = __False;
    }
    __LimitStruct 10 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "120"; }
            __Bin = LimitBin_1;
        }
        __QALimits {
            __HighLimit = __Expression { __String = "220"; }
        }
    }
    __Group "FirstGroup" {
        __LimitStruct 2 {
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "120"; }
            }
        }
    }
    __Group "SecondGroup" {
        __LimitStruct 5 {
            __Units = "S";
            __DlogText = "dlog message 2";
            __SimulateValue = __Expression { __String = "180"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "130"; }
                __HighLimit = __Expression { __String = "230"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 6 {
            __Units = "Hz";
            __Limits[0] {
                __LowLimit = __Expression { __String = "100"; }
                __HighLimit = __Expression { __String = "200"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 7 {
            __Units = "Hz";
            __SimulateValue = __Expression { __String = "190"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "140"; }
                __HighLimit = __Expression { __String = "240"; }
                __Bin = LimitBin_1;
            }
            __Limits[2] {
                __LowLimit = __Expression { __String = "141"; }
                __HighLimit = __Expression { __String = "241"; }
            }
            __QALimits {
                __LowLimit = __Expression { __String = "200"; }
                __HighLimit = __Expression { __String = "300"; }
            }
        }
    }
}
__Margin emptyMargin {
}
__Mask emptyMask {
}
__MemoryBitMap emptyMemoryBitMap {
}
__MemoryBitMap memoryBitMapEmptySubObjects {
    __Global {
        __Destination = 0:0;
    }
}
__MemoryDescriptor emptyMemoryDescriptor {
}
__MemoryDescriptor memoryDescriptorEmptySubObjects {
    __Bus X {
        __BusType Data;
    }
    __XYLookup {
        __Row 1 {
            __XAxis = __Expression { __String = "#*20+32"; __Mode = Output; }
        }
    }
    __DataAddress {
        __NumberAddress = 4;
    }
    __AddressTransform {
        __Row {
            __NumberAddress = 8;
        }
        __Column {
            __NumberAddress = 7;
        }
    }
    __Sector {
        __Size = 0:0;
        __Origin = 0:0;
    }
    __RedundantCell {
        __Size = 0:0;
        __Area = 0:0 , 0:0;
        __Modulo = 1:1;
    }
}
__OperatorVariable emptyOperatorVariable {
    __Comment = "";
    __Expression = __Expression { }
    __UserMode = Production;
}
__PatternDebug emptyPatternDebug {
}
__PatternSetup emptyPatternSetup {
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
    }
}
__PatternSetup patternSetupEmptySubObjects {
    __PatternList {
        __DefaultSourcePath = "../Patterns/PatternSource";
        __DefaultBinaryPath = "../Patterns/PatternBinary";
        __Row Pat_11 {
            __File = "Pat_11";
            __SubRow {
                __File = "Pat_11";
            }
        }
    }
    __PatternBurstList {
        __PatternBurst Burst_11 {
            __Row {
                __Pattern = Pat_11;
                __Action = __Expression { __Type = Burst:; }
            }
        }
        __PatternBurst Burst_12 {
        }
    }
    __Clocking {
        __Row TS01 {
        }
    }
}
__PinGroup emptyPinGroup {
}
__PinState emptyPinState {
        "**"
}
__PinType emptyPinType {
    __Type = NullPin;
}
__Shmoo emptyShmoo {
    __TestSpace {
        __TestGroupEnable = __False;
        __ByPin = __False;
    }
}
__Spec emptySpec {
}
__Spec specEmptySubObjects {
    __Category HV {
    }
    __ParamGlobals {
        param_13 { __Type = s; __Comment = "Comment test"; }
    }
}
__SubFlow emptySubFlow {
}
__SubFlow subFlowEmptySubObjects {
    __TestGroup TG_PWR_ON_CFG_TEST_704 {
        __XCoord = (-1,-1);
        __Port[0] {
        }
        __TestID = "1100000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = TGLevelMask;
            __Mask[2] = TGTimingMask;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = PWR_ON_CFG_TEST_NEW;
                }
            }
        }
    }
    __Node OPTIMIZE_CFG_CHECK_RPT1_failed_1308 {
        __XCoord = (136,430);
        __Port[0] {
            __PortPosition = 48;
        }
        __Port[2] {
            __PortPosition = 49;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
}
__SuspendState emptySuspendState {
}
__SuspendState suspendStateEmptySubObjects {
    __Entry[0] = __Levels {
        __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
        __Column[0] {
            __LevelsColumnType = __VIType;
        }
        __Column[2] {
            __LevelsColumnType = __VIType;
        }
    }
    __Entry[2] = __Levels {
        __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
        __Column[0] {
            __LevelsColumnType = __VIType;
        }
    }
}
__SyncTable emptySyncTable {
}
__SyncTable syncTableEmptySubObjects {
    __SyncRow Sync1 {
    }
}
__TestGroup emptyTestGroup {
    __XCoord = (-1,-1);
    __TestID = "";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __PortSelect = "0";
}
__TestGroup testGroupEmptySubObjects {
    __XCoord = (-1,-1);
    __Port[0] {
    }
    __Port[2] {
    }
    __TestID = "11000000";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
        __PortExpression[3] = __Expression { __String = "TRUE"; }
        __Block[0] = {
            __Title = Block1;
            __TestMethod {
                __Name = PWR_ON_CFG_TEST_NEW;
            }
        }
    }
}
__WaferDescriptor emptyWaferDescriptor {
    Indicator = Flat;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}
__WaveformCapture emptyWaveformCapture {
}
__WaveformCapture waveformCaptureEmptySubObjects {
    __Pins "AllPins" {
        __DriveEnable __True;
    }
}
__WaveformTable emptyWaveformTable {
}
__WaveformTable waveformTableEmptySubObjects {
    __Row WTR0 {
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, D1, D2 }
            __Events {
                __UnknownPrevious,
                ,
                
            }
        }
        __Compare {
            __EventNames { Entry, C1, C2 }
            __Events {
                __UnknownPrevious,
                ,
                
            }
        }
        __SubRow WTR0_0 {
            __Pins = __Expression { __String = "P00"; __Type = PIN; }
            __Drive {
                __Events {
                    __UnknownPrevious
                }
            }
            __Compare {
                __Events {
                    __UnknownPrevious
                }
            }
        }
    }
}
