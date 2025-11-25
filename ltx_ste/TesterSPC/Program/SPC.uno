Unison:SyntaxRevision6.310000;
__OperatorVariable AdapterLength {
    __Comment = "";
    __Expression = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500, 0*200pS,0*100ps)"; }
    __UserMode = Production;
}
__OperatorVariable BoardWireLength {
    __Comment = "";
    __Expression = __Expression { __String = "0ps"; }
    __UserMode = Production;
}
__OperatorVariable CheckForAdapter {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable DebugPrintPinInfo {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable EnableDriveLeft {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable EnableDriveRight {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable EnableNormCompare {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable EnableNormDrive {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Enable_TG1 {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Enable_TG2 {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Enable_TG3 {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Enable_TG4 {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable LogFailsOnly {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable LogToLogTool {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable OldPinsToTest {
    __Comment = "";
    __Expression = __Expression { __String = "if(strcmp(evConfig.AdapterName,'MSRF_EX_HF_ADAPTER')=0,Pair64DigitalPinsOf(PinOfChannel (0, 1023)),Pair16DigitalPinsOf(PinOfChannel (0, 1023)))"; }
    __UserMode = Production;
}
__OperatorVariable PinOffset {
    __Comment = "";
    __Expression = __Expression { __String = "16"; }
    __UserMode = Production;
}
__OperatorVariable PrintToDataLog {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable UseDebugSearch {
    __Comment = "";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__Calibration TesterSPC_DMD_VLSI_Norm_Cal {
}
__Axis A_LineLength_Axis_Search {
    __FinderFilter = "";
    __NumberSteps = __Expression { __String = "1024/2"; }
    __ParameterVariance {
        __Param LineLength;
        __Start = __Expression { __String = "RisingEdgeDelta.Min*0+Per/32"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Max*0+Per/8*5"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
}

__Axis R_LineLength_Axis_Search {
    __NumberSteps = __Expression { __String = "1024"; }
    __ParameterVariance {
        __Param LineLength;
        __Start = __Expression { __String = "-3.2nS"; __Type = s; }
        __Stop = __Expression { __String = "3.2nS"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
}

__Axis VOH_Dummy {
    __NumberSteps = __Expression { __String = "0"; }
    __ParameterVariance {
        __Param VOH;
        __Start = __Expression { __String = "1V"; __Type = V; }
        __Stop = __Expression { __String = "1V"; __Type = V; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
}

__Mask ACMASK {
    PW = Typ;
    Per = Typ;
    EdgeTime = Typ;
    LineLength = Typ;
    WireLength = Max;
    RelativeStrobe = Typ;
    MaxTime = Typ;
    MinTime = Typ;
    MaxPeriodSteps = Max;
    MaxEdgeSteps = Typ;
    PerTimeStep = Typ;
    EdgeTimeStep = Typ;
    StrobeTime = Typ;
    TestTimeEstimate_With_No_Fails = Typ;
    Per3 = Typ;
    LB_Length = Typ;
    Tzero = Typ;
    HalfPer = Typ;
    T1 = Typ;
    T2 = Typ;
    T3 = Typ;
    Per1 = Typ;
    Per2 = Typ;
    Per4 = Typ;
    Per5 = Typ;
    Per6 = Typ;
    Per7 = Typ;
    Per8 = Typ;
    NumPerLt15ns = Typ;
    NumPerGtEq15ns = Typ;
    NumPerRemaining = Typ;
    TestTimeEstimateInMinutes = Typ;
}

__Mask DCMASK {
    VOL = Min;
    VIH = Typ;
    VIL = Typ;
    VOH = Max;
    V50 = Typ;
    VREF = Typ;
    IOL = Typ;
    IOH = Typ;
}

__PatternGroup PG0 {
    __SignalHeader SIG2;
}

__PatternGroup PG3 {
    __SignalHeader SIG2;
}

__PatternGroup SimplePG {
    __SignalHeader SIG2;
}

__PatternGroup PG4 {
    __SignalHeader SIG2;
}

__PatternMap DefaultPatternMap {
    __DefaultSourcePath = "../Patterns/PatternSource";
    __DefaultBinaryPath = "../Patterns/PatternBinary";
    __Pattern Pat3 {
        __File "Pat3";
        __Group "PG3";
    }
    __Pattern Pat4 {
        __File "Pat4";
        __Group "PG4";
    }
    __Pattern CompareLeftDriveRight {
        __File "CompareLeftDriveRight";
        __Group "SimplePG";
    }
    __Pattern CompareRightDriveLeft {
        __File "CompareRightDriveLeft";
        __Group "SimplePG";
    }
    __Pattern TRNG_CompareLeftDriveRight {
        __File "TRNG_CompareLeftDriveRight";
        __Group "SimplePG";
    }
    __Pattern TRNG_CompareRightDriveLeft {
        __File "TRNG_CompareRightDriveLeft";
        __Group "SimplePG";
    }
}

__PatternSequence PatSeq3 {
    __Thread[0] = TG1_HIGH_Rise_TH;
    __Thread[1] = TG2_HIGH_Rise_TH;
    __Thread[2] = TG3_HIGH_Rise_TH;
    __Thread[3] = TG4_HIGH_Rise_TH;
    __Thread[4] = TG1_LOW_Fall_TH;
    __Thread[5] = TG2_LOW_Fall_TH;
    __Thread[6] = TG3_LOW_Fall_TH;
    __Thread[7] = TG4_LOW_Fall_TH;
    __Thread[8] = TG1_DATA_Fall_TH;
    __Thread[9] = TG1_DATA_Rise_TH;
    __Thread[10] = TG2_DATA_Fall_TH;
    __Thread[11] = TG2_DATA_Rise_TH;
    __Thread[12] = TG3_DATA_Fall_TH;
    __Thread[13] = TG3_DATA_Rise_TH;
    __Thread[14] = TG4_DATA_Fall_TH;
    __Thread[15] = TG4_DATA_Rise_TH;
    __Thread[16] = TG1_DATANOT_Fall_TH;
    __Thread[17] = TG1_DATANOT_Rise_TH;
    __Thread[18] = TG2_DATANOT_Fall_TH;
    __Thread[19] = TG2_DATANOT_Rise_TH;
    __Thread[20] = TG3_DATANOT_Fall_TH;
    __Thread[21] = TG3_DATANOT_Rise_TH;
    __Thread[22] = TG4_DATANOT_Fall_TH;
    __Thread[23] = TG4_DATANOT_Rise_TH;
    __Thread[24] = TG1_HIGHIFONE_Rise_TH;
    __Thread[25] = TG2_HIGHIFONE_Rise_TH;
    __Thread[26] = TG3_HIGHIFONE_Rise_TH;
    __Thread[27] = TG4_HIGHIFONE_Rise_TH;
    __Thread[28] = TG1_LOWIFZERO_Fall_TH;
    __Thread[29] = TG2_LOWIFZERO_Fall_TH;
    __Thread[30] = TG3_LOWIFZERO_Fall_TH;
    __Thread[31] = TG4_LOWIFZERO_Fall_TH;
    __Zipper = __Zipper {
        __Row { PG3, TS0 = { PG3__PG3 } }
    }
    __PinModes {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Direction = __Expression { __String = "Dir:Bidirect"; __Type = Dir:; }
            __Term = __Expression { __String = "Term:NoLoad"; __Type = Term:; }
        }
    }
}
__PatternSequence SimplePatSeq {
    __Thread[0] = TG1_CompareLeftDriveRight_TH;
    __Thread[1] = TG2_CompareLeftDriveRight_TH;
    __Thread[2] = TG3_CompareLeftDriveRight_TH;
    __Thread[3] = TG4_CompareLeftDriveRight_TH;
    __Thread[4] = TG1_CompareRightDriveLeft_TH;
    __Thread[5] = TG2_CompareRightDriveLeft_TH;
    __Thread[6] = TG3_CompareRightDriveLeft_TH;
    __Thread[7] = TG4_CompareRightDriveLeft_TH;
    __Thread[8] = TRNG_CompareLeftDriveRight_TH;
    __Thread[9] = TRNG_8K_CompareLeftDriveRight_TH;
    __Thread[10] = TRNG_CompareRightDriveLeft_TH;
    __Thread[11] = TRNG_8K_CompareRightDriveLeft_TH;
    __Thread[12] = TG1_CompareLeftDriveRightPureClock_TH;
    __Thread[13] = TG1_CompareRightDriveLeftPureClock_TH;
    __Thread[14] = TG2_CompareLeftDriveRightPureClock_TH;
    __Thread[15] = TG2_CompareRightDriveLeftPureClock_TH;
    __Thread[16] = TG3_CompareLeftDriveRightPureClock_TH;
    __Thread[17] = TG3_CompareRightDriveLeftPureClock_TH;
    __Thread[18] = TG4_CompareLeftDriveRightPureClock_TH;
    __Thread[19] = TG4_CompareRightDriveLeftPureClock_TH;
    __Zipper = __Zipper {
        __Row { SimplePG, TS0 = { SimplePG__SimplePG } }
    }
    __PinModes {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Normal"; __Type = Drv:; }
            __Term = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
    }
}

__PatternSequence PatSeq4 {
    __Thread[0] = TG12_CwValid_Pass_TH;
    __Thread[1] = TG34_CwValid_Pass_TH;
    __Thread[2] = TG12_CwFloat_Pass_TH;
    __Thread[3] = TG34_CwFloat_Pass_TH;
    __Thread[4] = TG12_CwLow_Pass_TH;
    __Thread[5] = TG34_CwLow_Pass_TH;
    __Thread[6] = TG12_CwHigh_Pass_TH;
    __Thread[7] = TG34_CwHigh_Pass_TH;
    __Thread[8] = TG2_CmpFloat_Pass_TH;
    __Thread[9] = TG4_CmpFloat_Pass_TH;
    __Thread[10] = TG2_CmpLow_Pass_TH;
    __Thread[11] = TG4_CmpLow_Pass_TH;
    __Thread[12] = TG2_CmpHigh_Pass_TH;
    __Thread[13] = TG4_CmpHigh_Pass_TH;
    __Thread[14] = TG12_WinCloseLow_Pass_TH;
    __Thread[15] = TG34_WinCloseLow_Pass_TH;
    __Thread[16] = TG12_WinCloseHigh_Pass_TH;
    __Thread[17] = TG34_WinCloseHigh_Pass_TH;
    __Thread[18] = TG2_CmpLowHold_Pass_TH;
    __Thread[19] = TG4_CmpLowHold_Pass_TH;
    __Thread[20] = TG2_CmpHighHold_Pass_TH;
    __Thread[21] = TG4_CmpHighHold_Pass_TH;
    __Thread[22] = TG12_CwLow_Pass_MX20C_TH;
    __Thread[23] = TG34_CwLow_Pass_MX20C_TH;
    __Thread[24] = TG2_CmpLow_Pass_MX20C_TH;
    __Thread[25] = TG4_CmpLow_Pass_MX20C_TH;
    __Zipper = __Zipper {
        __Row { PG4, TS0 = { PG4__PG4 } }
    }
    __PinModes {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Direction = __Expression { __String = "Dir:Bidirect"; __Type = Dir:; }
            __Term = __Expression { __String = "Term:Normal"; __Type = Term:; }
        }
    }
}

__PinGroup AllLeft {
	__Group = __Expression { __String = "L0000+L0001+L0002+L0003{+LP04+LP05+LP06+LP07+LP08+LP09+LP10+LP11+LP12+LP13+LP14+LP15}"; }
}

__PinGroup AllRight {
	__Group = __Expression { __String = "R0000+R0001+R0002+R0003{+RP04+RP05+RP06+RP07+RP08+RP09+RP10+RP11+RP12+RP13+RP14+RP15}"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "L0000+R0000+L0001+R0001+L0002+R0002+L0003+R0003+L0004+R0004+L0005+R0005+L0006+R0006+L0007+R0007
    +L0008+R0008+L0009+R0009+L0010+R0010+L0011+R0011+L0012+R0012+L0013+R0013+L0014+R0014+L0015+R0015
    +L0016+R0016+L0017+R0017+L0018+R0018+L0019+R0019+L0020+R0020+L0021+R0021+L0022+R0022+L0023+R0023
    +L0024+R0024+L0025+R0025+L0026+R0026+L0027+R0027+L0028+R0028+L0029+R0029+L0030+R0030+L0031+R0031
    +L0032+R0032+L0033+R0033+L0034+R0034+L0035+R0035+L0036+R0036+L0037+R0037+L0038+R0038+L0039+R0039
    +L0040+R0040+L0041+R0041+L0042+R0042+L0043+R0043+L0044+R0044+L0045+R0045+L0046+R0046+L0047+R0047"; }
}

__PinType ByDir {
    __Type = DigitalPin;
    __Direction = Bidirect;
    __Termination = NoTermination;
}

__SignalHeader SIG2 {
    __Signals {
        L0000 R0000 L0001 R0001 L0002 R0002 L0003 R0003 L0004 R0004 L0005 R0005 L0006 R0006 L0007
        R0007 L0008 R0008 L0009 R0009 L0010 R0010 L0011 R0011 L0012 R0012 L0013 R0013 L0014 R0014 L0015
        R0015 L0016 R0016 L0017 R0017 L0018 R0018 L0019 R0019 L0020 R0020 L0021 R0021 L0022 R0022 L0023
        R0023 L0024 R0024 L0025 R0025 L0026 R0026 L0027 R0027 L0028 R0028 L0029 R0029 L0030 R0030 L0031
        R0031 L0032 R0032 L0033 R0033 L0034 R0034 L0035 R0035 L0036 R0036 L0037 R0037 L0038 R0038 L0039
        R0039 L0040 R0040 L0041 R0041 L0042 R0042 L0043 R0043 L0044 R0044 L0045 R0045 L0046 R0046 L0047
        R0047
    }
}

__Spec ACSPEC {
    __Category EasyFunc {
        Per.Min = "Per2";
        Per.Typ = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6,Per7,Per8)";
        Per.Max = "GetCounter(0)*1nS";
        HalfPer = "Per/2";
        PerTimeStep = ".1nS";
        PW = "50nS";
        StrobeTime = "select(GetCounter(0)+1,select(GetCounter(2)+1,0nS,11.11nS,26nS),select(GetCounter(2)+1,0nS,1.4nS,7.9nS),select(GetCounter(2)+1,0nS,4.5nS,9nS),select(GetCounter(2)+1,0nS,12nS,30nS),select(GetCounter(2)+1,0nS,50nS,50.01nS),select(GetCounter(2)+1,0nS,100nS,107.11nS))";
        EdgeTime = "0*select(GetCounter(0)+1,select(GetCounter(1)+1,0nS,11.11nS,26nS),select(GetCounter(1)+1,0nS,1.4nS,7.9nS),select(GetCounter(1)+1,0nS,4.5nS,9nS),select(GetCounter(1)+1,0nS,12nS,30nS),select(GetCounter(1)+1,0nS,50nS,50.01nS),select(GetCounter(1)+1,0nS,100nS,107.11nS))";
        EdgeTimeStep = "6.25pS";
        LineLength = "Per/4";
        RelativeStrobe = "LineLength+WireLength";
        WireLength.Typ = "BoardWireLength";
        WireLength.Max = "Per/8";
        MaxTime = "60nS";
        MinTime = "-60nS";
        MaxEdgeSteps.Min = "1";
        MaxEdgeSteps.Typ = "if(DibPartNumber=1491 OR DibPartNumber=1500,3,1)";
        MaxEdgeSteps.Max = "30";
        MaxPeriodSteps.Min = "1";
        MaxPeriodSteps.Typ = "6";
        MaxPeriodSteps.Max = "8";
        NumPerLt15ns = "if(Per1<15ns,1,0)+if(Per2<15ns,1,0)+if(Per3<15ns,1,0)+if(Per4<15ns,1,0)+if(Per5<15ns,1,0)+if(Per6<15ns,1,0)+if(Per7<15ns,1,0)+if(Per8<15ns,1,0)";
        NumPerGtEq15ns = "if(Per1<15ns,0,1)+if(Per2<15ns,0,1)+if(Per3<15ns,0,1)+if(Per4<15ns,0,1)+if(Per5<15ns,0,1)+if(Per6<15ns,0,1)+if(Per7<15ns,0,1)+if(Per8<15ns,0,1)
";
        NumPerRemaining = "MaxPeriodSteps-NumPerLt15ns";
        TestTimeEstimate_With_No_Fails.Min = "NumberSitesActive*(if(Per<15ns,4.7s,1.2s))";
        TestTimeEstimate_With_No_Fails.Typ = "MaxEdgeSteps*(if(Enable_TG1,1,0)+if(Enable_TG2,1,0)+if(Enable_TG3,1,0)+if(Enable_TG4,1,0))*NumberSitesActive*(NumPerLt15ns*4.7s+NumPerRemaining*1.2s)";
        TestTimeEstimate_With_No_Fails.Max = "TestProgData.evExecTime";
        TestTimeEstimateInMinutes.Typ = "TestTimeEstimate_With_No_Fails/60s";
        TestTimeEstimateInMinutes.Max = "TestTimeEstimate_With_No_Fails.Max/60s";
        Per3 = "if(DibPartNumber=1491 OR DibPartNumber=1500,13ns,13ns)";
        LB_Length = "AdapterLength";
        Tzero = "0s";
        T1 = "1ns";
        T2 = "2.25ns";
        T3 = "3.5ns";
        Per1 = "18.75ns*0+14.999ns*0+20ns*0+if(DibPartNumber=1491 OR DibPartNumber=1500,12ns,12ns)";
        Per2 = "14.999ns*0+18.75ns*0+if(DibPartNumber=1491 OR DibPartNumber=1500,12.6ns,12.6ns)";
        Per4 = "14.999ns*0+18.75ns*0+if(DibPartNumber=1491 OR DibPartNumber=1500,20ns,20ns)";
        Per5 = "if(DibPartNumber=1491 OR DibPartNumber=1500,27.6ns,27.6ns)";
        Per6 = "if(DibPartNumber=1491 OR DibPartNumber=1500,39.8ns,39.8ns)";
        Per7 = "if(DibPartNumber=1491 OR DibPartNumber=1500,51ns,51ns)";
        Per8 = "100ns";
    }
    __ParamGlobals {
            Per { __Type = s; }
            HalfPer { __Type = s; }
            PerTimeStep { __Type = s; }
            PW { __Type = s; }
            StrobeTime { __Type = s; }
            EdgeTime { __Type = s; }
            EdgeTimeStep { __Type = s; }
            LineLength { __Type = s; }
            RelativeStrobe { __Type = s; }
            WireLength { __Type = s; }
            MaxTime { __Type = s; }
            MinTime { __Type = s; }
            MaxEdgeSteps { __Type = SCALAR; }
            MaxPeriodSteps { __Type = SCALAR; }
            NumPerLt15ns { __Type = SCALAR; }
            NumPerGtEq15ns { __Type = SCALAR; }
            NumPerRemaining { __Type = SCALAR; }
            TestTimeEstimate_With_No_Fails { __Type = s; }
            TestTimeEstimateInMinutes { __Type = SCALAR; }
            Per3 { __Type = s; }
            LB_Length { __Type = s; }
            Tzero { __Type = s; }
            T1 { __Type = s; __Comment = "time buffer"; }
            T2 { __Type = s; __Comment = "time buffer"; }
            T3 { __Type = s; __Comment = "time buffer"; }
            Per1 { __Type = s; }
            Per2 { __Type = s; }
            Per4 { __Type = s; }
            Per5 { __Type = s; }
            Per6 { __Type = s; }
            Per7 { __Type = s; }
            Per8 { __Type = s; }
    }
}
__Spec DutSpecificSpec {
    __Category DriveRight {
        PinsToTest.Min = "L0000+L0001+L0002+L0003";
        PinsToTest.Typ = "L0000+L0001+L0002+L0003+L0004+L0005+L0006+L0007+L0008+L0009+L0010+L0011+L0012+L0013+L0014+L0015+L0016+L0017+L0018+L0019+L0020+L0021+L0022+L0023+L0024+L0025+L0026+L0027+L0028+L0029+L0030+L0031+L0032+L0033+L0034+L0035+L0036+L0037+L0038+L0039+L0040+L0041+L0042+L0043+L0044+L0045+L0046+L0047";
        PinsToDrive.Min = "R0000+R0001+R0002+R0003";
        PinsToDrive.Typ = "R0000+R0001+R0002+R0003+R0004+R0005+R0006+R0007+R0008+R0009+R0010+R0011+R0012+R0013+R0014+R0015+R0016+R0017+R0018+R0019+R0020+R0021+R0022+R0023+R0024+R0025+R0026+R0027+R0028+R0029+R0030+R0031+R0032+R0033+R0034+R0035+R0036+R0037+R0038+R0039+R0040+R0041+R0042+R0043+R0044+R0045+R0046+R0047";
        NumberSitesActive = "if(SiteEnabled(1),1,0)+if(SiteEnabled(2),1,0)+if(SiteEnabled(3),1,0)+if(SiteEnabled(4),1,0)+if(SiteEnabled(5),1,0)+if(SiteEnabled(6),1,0)+if(SiteEnabled(7),1,0)+if(SiteEnabled(8),1,0)+if(SiteEnabled(9),1,0)+if(SiteEnabled(10),1,0)+if(SiteEnabled(11),1,0)+if(SiteEnabled(12),1,0)";
        SitesActiveString = "LTXCapps::SitesActive()";
        NumTestPins = "NumPins(PinsToTest)";
        ArrayIndexNumTestPins = "NumTestPins-1";
        DataBaseIndex.Min = "10+DataBaseIndex.Typ";
        DataBaseIndex.Typ = "0";
        DataBaseIndex.Max = "20+DataBaseIndex.Typ";
        NumSteps = "256*if(UseDebugSearch,32,1)";
        DebugLevel = "0+2*0";
        TotalPossibleFailCount.Typ = "1792";
        TotalPossibleFailCount.Max = "4097";
        TargetFailCount.Min = "round(TotalPossibleFailCount/4,1)";
        TargetFailCount.Typ = "round(TotalPossibleFailCount/2,1)";
        TargetFailCount.Max = "round(TotalPossibleFailCount.Max/2,1)";
        FailCountTolerance = "0.95";
        MaxRes = "1ps";
        MinValueOffset.Min = "1ns";
        MinValueOffset.Typ = "1.5ns";
        MinValueOffset.Max = "3ns";
        MaxValueOffset.Min = "1ns";
        MaxValueOffset.Typ = "2ns";
        MaxValueOffset.Max = "2.5ns";
        BooleanA = "FALSE";
        BooleanB = "FALSE";
        BooleanC = "FALSE";
        BooleanD = "FALSE";
        BooleanE = "FALSE";
        BooleanF = "FALSE";
        ResetToZeroBool = "BooleanB";
        ResetToZeroBoolTRNG = "BooleanD";
        RowResultsValid = "Array(TRUE,TRUE,TRUE,TRUE)";
        OneOrMoreRowResultsValid = "RowResultsValid[0] OR RowResultsValid[1] OR RowResultsValid[2] OR RowResultsValid[3]";
        TG1_Thread.Typ = "'TG1_CompareLeftDriveRight_TH'";
        TG1_Thread.Max = "'TG1_CompareLeftDriveRightPureClock_TH'";
        TG2_Thread.Typ = "'TG2_CompareLeftDriveRight_TH'";
        TG2_Thread.Max = "'TG2_CompareLeftDriveRightPureClock_TH'";
        TG3_Thread.Typ = "'TG3_CompareLeftDriveRight_TH'";
        TG3_Thread.Max = "'TG3_CompareLeftDriveRightPureClock_TH'";
        TG4_Thread.Typ = "'TG4_CompareLeftDriveRight_TH'";
        TG4_Thread.Max = "'TG4_CompareLeftDriveRightPureClock_TH'";
        TRNG_Thread = "'TRNG_8K_CompareLeftDriveRight_TH'";
        InsideLoopString = "'inside loop number,GetCounter(1)'";
        Per1_String = "'18.75ns'";
        Per2_String = "'sometime'";
        Per3_String = "'once upon a time'";
        Per4_String = "'next time'";
        Per5_String = "'time and again'";
        Per6_String = "'deja vu'";
        Per_String = "select(GetCounter(0)+1,Per1_String,Per2_String,Per3_String,Per4_String,Per5_String,Per6_String)";
        RowComment1.Min = "strcat('DriveRight, Inside Loop ',InsideLoopString,', OverAll Running Tally, Drive to Compare')";
        RowComment1.Typ = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG1_DRIVE_TO_COMPARE')";
        RowComment2 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG2_DRIVE_TO_COMPARE')";
        RowComment3 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG3_DRIVE_TO_COMPARE')";
        RowComment4 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG4_DRIVE_TO_COMPARE')";
        RowComment5 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        RowComment6.Min = "strcat('DriveRight, Inside Loop ',InsideLoopString,', TRNG, OverAll Running Tally, Search Algorithms')";
        RowComment6.Typ = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearSearch')";
        RowComment7 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseBinaryFineLinearSearch')";
        RowComment8 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseLinearFineLinear')";
        RowComment9 = "strcat('DriveRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearFailToPassSearch ')";
        RowComment10 = "'TG1 OutputSearch Event Results'";
        ResultsArray0 = "Array(0,1,2,3,4)";
        ResultsArray1 = "Array(0,1,2,3,4)";
        ResultsArray2 = "Array(0,1,2,3,4)";
        ResultsArray3 = "Array(0,1,2,3,4)";
        ResultsArray4 = "Array(0,1,2,3,4)";
        ResultsArray5 = "Array(0,1,2,3,4)";
        ResultsArray6 = "Array(0,1,2,3,4)";
        ResultsArray7 = "Array(0,1,2,3,4)";
        ResultsArray8 = "Array(0,1,2,3,4)";
        ResultsArray9 = "Array(0,1,2,3,4)";
        ResultsArray10 = "Array(0,1,2,3,4)";
        ResultsArray11 = "SimpleArray(96,0.123)*1s";
        ResultsArray12 = "SimpleArray(96,0.123)*1s";
        ResultsArray13 = "SimpleArray(96,0.123)*1s";
        ResultsArray14 = "SimpleArray(96,0.123)*1s";
        ResultsArray15 = "SimpleArray(96,0.123)*1s";
        ResultsArray16 = "SimpleArray(96,0.123)*1s";
        ResultsArray17 = "SimpleArray(96,0.123)*1s";
        ResultsArray18 = "SimpleArray(96,0.123)*1s";
        ResultsArray19 = "SimpleArray(96,0.123)*1s";
        ResultsArray20 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray1 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray2 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray3 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray4 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray5 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray6 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray7 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray8 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray9 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray10 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray11 = "SimpleArray(96,0.123)*1s";
        SitesMergedArray12 = "SimpleArray(96,0.123)*1s";
        MeanResults13.Min = "mean(ResultsArray13[0..3])";
        MeanResults13.Typ = "mean(ResultsArray13[0..47])";
        MeanResults13.Max = "mean(ResultsArray13[0..95])";
        MeanResults14.Min = "mean(ResultsArray14[0..3])";
        MeanResults14.Typ = "mean(ResultsArray14[0..47])";
        MeanResults14.Max = "mean(ResultsArray14[0..95])";
        MeanResults15.Min = "mean(ResultsArray15[0..3])";
        MeanResults15.Typ = "mean(ResultsArray15[0..47])";
        MeanResults15.Max = "mean(ResultsArray15[0..95])";
        MeanResults16.Min = "mean(ResultsArray16[0..3])";
        MeanResults16.Typ = "mean(ResultsArray16[0..47])";
        MeanResults16.Max = "mean(ResultsArray16[0..95])";
        TestNumberMeasDriveEdges = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e4+10*GetCounter(1)";
        TestNumberTRNG = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e5+10*GetCounter(1)";
        SpecNameLH_StrobeEvent = "'LH_StrobeEvent'";
        SpecNameTG1_DriveEvent = "'TG1_DriveEvent'";
        SpecNameTG2_DriveEvent = "'TG2_DriveEvent'";
        SpecNameTG3_DriveEvent = "'TG3_DriveEvent'";
        SpecNameTG4_DriveEvent = "'TG4_DriveEvent'";
        LH_StrobeEvent = "Per/16*if(DibPartNumber=1491 OR DibPartNumber=1500,15,11+4)";
        LH_StrobeEvent2 = "LH_StrobeEvent";
        lh_StrobeEvent = "SimplePG__SimplePG.Simple_LOWIFZERO.D1-(WireLength+LineLength-HalfPer)";
        LineLengthCorrectionArray = "0ns{(ResultsArray11-fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right))/Per*1ns*0}";
        TG1_DriveEvent = "if(DibPartNumber = 1491 OR DibPartNumber = 1500,Per/2,Per/8*5)";
        TG2_DriveEvent.Typ = "if(DibPartNumber = 1491 OR DibPartNumber = 1500,Per/2,Per/8*6)";
        TG2_DriveEvent.Max = "TG1_DriveEvent";
        TG3_DriveEvent.Typ = "Per/10*if(DibPartNumber=1491 OR DibPartNumber=1500,7,7)";
        TG3_DriveEvent.Max = "TG1_DriveEvent";
        TG4_DriveEvent.Typ = "Per/100*if(DibPartNumber=1491 OR DibPartNumber=1500,94,90)";
        TG4_DriveEvent.Max = "TG1_DriveEvent";
        RisingEdgeDelta.Min = "Per/100*10";
        RisingEdgeDelta.Max = "Per/32*31";
        RisingEdgeDeltaTG1 = "fabs(SimplePG__SimplePG.DriveTG1.D1-SimplePG__SimplePG.Stb_LH_Rising.C1)*-1";
        RisingEdgeDeltaTG2 = "fabs(SimplePG__SimplePG.DriveTG2.D2-SimplePG__SimplePG.Stb_LH_Rising.C1)*-1";
        RisingEdgeDeltaTG3 = "fabs(SimplePG__SimplePG.DriveTG3.D3-SimplePG__SimplePG.Stb_LH_Rising.C1)*-1";
        RisingEdgeDeltaTG4 = "fabs(SimplePG__SimplePG.DriveTG4_Lo.D4-SimplePG__SimplePG.Stb_LH_Rising.C1)*-1";
        FallingEdgeDeltaTG1 = "fabs(SimplePG__SimplePG.DriveTG1.D1-SimplePG__SimplePG.Stb_lh_Falling.C1)*-1";
        FallingEdgeDeltaTG2 = "fabs(SimplePG__SimplePG.DriveTG2.D2-SimplePG__SimplePG.Stb_lh_Falling.C1)*-1";
        FallingEdgeDeltaTG3 = "fabs(SimplePG__SimplePG.DriveTG3.D3-SimplePG__SimplePG.Stb_lh_Falling.C1)*-1";
        FallingEdgeDeltaTG4 = "fabs(SimplePG__SimplePG.DriveTG4_Lo.D4-SimplePG__SimplePG.Stb_lh_Falling.C1)*-1";
        SpcNumBins = "256";
        SpcBinValue = "12.5e-12*0+(SpcMaxValue-SpcMinValue)/SpcNumBins";
        SpcMinValue = "{-((SpcNumBins / 2) * SpcBinValue)}-2.25e-9+750e-12";
        SpcMaxValue = "SpcMinValue*-1";
        SpcPercentIncr.Typ = "1*(if(SiteEnabled(1),1,0)+if(SiteEnabled(2),1,0)+if(SiteEnabled(3),1,0)+if(SiteEnabled(4),1,0)+if(SiteEnabled(5),1,0)+if(SiteEnabled(6),1,0))";
        SpcPercentIncr.Max = "round(OverAllMax/256,1)";
        SpcBinIncr = "16";
        SpcUSL = "SpcMaxValue";
        SpcLSL = "SpcMinValue";
        OverAllMax = "0";
    }
    __Category DriveLeft {
        __Inherit DriveRight;
        PinsToTest.Min = "R0000+R0001+R0002+R0003";
        PinsToTest.Typ = "R0000+R0001+R0002+R0003+R0004+R0005+R0006+R0007+R0008+R0009+R0010+R0011+R0012+R0013+R0014+R0015+R0016+R0017+R0018+R0019+R0020+R0021+R0022+R0023+R0024+R0025+R0026+R0027+R0028+R0029+R0030+R0031+R0032+R0033+R0034+R0035+R0036+R0037+R0038+R0039+R0040+R0041+R0042+R0043+R0044+R0045+R0046+R0047";
        PinsToDrive.Min = "L0000+L0001+L0002+L0003";
        PinsToDrive.Typ = "L0000+L0001+L0002+L0003+L0004+L0005+L0006+L0007+L0008+L0009+L0010+L0011+L0012+L0013+L0014+L0015+L0016+L0017+L0018+L0019+L0020+L0021+L0022+L0023+L0024+L0025+L0026+L0027+L0028+L0029+L0030+L0031+L0032+L0033+L0034+L0035+L0036+L0037+L0038+L0039+L0040+L0041+L0042+L0043+L0044+L0045+L0046+L0047";
        DataBaseIndex.Typ = "1";
        ResetToZeroBool = "BooleanC";
        ResetToZeroBoolTRNG = "BooleanE";
        TG1_Thread.Typ = "'TG1_CompareRightDriveLeft_TH'";
        TG1_Thread.Max = "'TG1_CompareRightDriveLeftPureClock_TH'";
        TG2_Thread.Typ = "'TG2_CompareRightDriveLeft_TH'";
        TG2_Thread.Max = "'TG2_CompareRightDriveLeftPureClock_TH'";
        TG3_Thread.Typ = "'TG3_CompareRightDriveLeft_TH'";
        TG3_Thread.Max = "'TG3_CompareRightDriveLeftPureClock_TH'";
        TG4_Thread.Typ = "'TG4_CompareRightDriveLeft_TH'";
        TG4_Thread.Max = "'TG4_CompareRightDriveLeftPureClock_TH'";
        TRNG_Thread = "'TRNG_8K_CompareRightDriveLeft_TH'";
        RowComment1.Min = "strcat('DriveLeft, Inside Loop ',InsideLoopString,', OverAll Running Tally, Drive to Compare')";
        RowComment1.Typ = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG1_DRIVE_TO_COMPARE')";
        RowComment2 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG2_DRIVE_TO_COMPARE')";
        RowComment3 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG3_DRIVE_TO_COMPARE')";
        RowComment4 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG4_DRIVE_TO_COMPARE')";
        RowComment5 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        RowComment6.Min = "strcat('DriveLeft, Inside Loop ',InsideLoopString,', TRNG, OverAll Running Tally, Search Algorithms')";
        RowComment6.Typ = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearSearch')";
        RowComment7 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseBinaryFineLinearSearch')";
        RowComment8 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseLinearFineLinear')";
        RowComment9 = "strcat('DriveLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearFailToPassSearch ')";
        TestNumberMeasDriveEdges = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e4+50+10*GetCounter(1)";
        TestNumberTRNG = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e5+50+10*GetCounter(1)";
        LineLengthCorrectionArray = "0ns{(ResultsArray12-fabs(TG1_DriveEvent.Typ.TRNG_Left-LH_StrobeEvent.Typ.TRNG_Left))/Per*1ns*0}";
    }
    __Category CompareRight {
        __Inherit DriveRight;
        PinsToTest.Min = "R0000+R0001+R0002+R0003";
        PinsToTest.Typ = "R0000+R0001+R0002+R0003+R0004+R0005+R0006+R0007+R0008+R0009+R0010+R0011+R0012+R0013+R0014+R0015+R0016+R0017+R0018+R0019+R0020+R0021+R0022+R0023+R0024+R0025+R0026+R0027+R0028+R0029+R0030+R0031+R0032+R0033+R0034+R0035+R0036+R0037+R0038+R0039+R0040+R0041+R0042+R0043+R0044+R0045+R0046+R0047";
        PinsToDrive.Min = "L0000+L0001+L0002+L0003";
        PinsToDrive.Typ = "L0000+L0001+L0002+L0003+L0004+L0005+L0006+L0007+L0008+L0009+L0010+L0011+L0012+L0013+L0014+L0015+L0016+L0017+L0018+L0019+L0020+L0021+L0022+L0023+L0024+L0025+L0026+L0027+L0028+L0029+L0030+L0031+L0032+L0033+L0034+L0035+L0036+L0037+L0038+L0039+L0040+L0041+L0042+L0043+L0044+L0045+L0046+L0047";
        DataBaseIndex.Typ = "2";
        TG1_Thread.Typ = "'TG1_CompareRightDriveLeft_TH'";
        TG1_Thread.Max = "'TG1_CompareRightDriveLeftPureClock_TH'";
        TG2_Thread.Typ = "'TG2_CompareRightDriveLeft_TH'";
        TG2_Thread.Max = "'TG2_CompareRightDriveLeftPureClock_TH'";
        TG3_Thread.Typ = "'TG3_CompareRightDriveLeft_TH'";
        TG3_Thread.Max = "'TG3_CompareRightDriveLeftPureClock_TH'";
        TG4_Thread.Typ = "'TG4_CompareRightDriveLeft_TH'";
        TG4_Thread.Max = "'TG4_CompareRightDriveLeftPureClock_TH'";
        TRNG_Thread = "'TRNG_8K_CompareRightDriveLeft_TH'";
        RowComment1.Min = "strcat('CompareRight, Inside Loop ',InsideLoopString,', OverAll Running Tally, Drive to Compare')";
        RowComment1.Typ = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG1_DRIVE_TO_COMPARE')";
        RowComment2 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG2_DRIVE_TO_COMPARE')";
        RowComment3 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG3_DRIVE_TO_COMPARE')";
        RowComment4 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TG4_DRIVE_TO_COMPARE')";
        RowComment5 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        RowComment6.Min = "strcat('CompareRight, Inside Loop ',InsideLoopString,', TRNG, OverAll Running Tally, Search Algorithms')";
        RowComment6.Typ = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearSearch')";
        RowComment7 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseBinaryFineLinearSearch')";
        RowComment8 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseLinearFineLinear')";
        RowComment9 = "strcat('CompareRight, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearFailToPassSearch ')";
        TestNumberMeasDriveEdges = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e4+300+10*GetCounter(1)";
        LH_StrobeEvent.Max = "Per*0.9";
        LineLengthCorrectionArray = "0ns{(ResultsArray12-fabs(TG1_DriveEvent.Typ.TRNG_Left-LH_StrobeEvent.Typ.TRNG_Left))/Per*1ns*0}";
        TG1_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG1_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG2_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG2_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG3_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG3_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG4_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG4_DriveEvent.Typ = "Per/100*if(DibPartNumber=1491 OR DibPartNumber=1500,94,if(Per<25ns,84,76))";
        TG4_DriveEvent.Max = "LH_StrobeEvent+3ns";
    }
    __Category CompareLeft {
        __Inherit DriveLeft;
        PinsToTest.Min = "L0000+L0001+L0002+L0003";
        PinsToTest.Typ = "L0000+L0001+L0002+L0003+L0004+L0005+L0006+L0007+L0008+L0009+L0010+L0011+L0012+L0013+L0014+L0015+L0016+L0017+L0018+L0019+L0020+L0021+L0022+L0023+L0024+L0025+L0026+L0027+L0028+L0029+L0030+L0031+L0032+L0033+L0034+L0035+L0036+L0037+L0038+L0039+L0040+L0041+L0042+L0043+L0044+L0045+L0046+L0047";
        PinsToDrive.Min = "R0000+R0001+R0002+R0003";
        PinsToDrive.Typ = "R0000+R0001+R0002+R0003+R0004+R0005+R0006+R0007+R0008+R0009+R0010+R0011+R0012+R0013+R0014+R0015+R0016+R0017+R0018+R0019+R0020+R0021+R0022+R0023+R0024+R0025+R0026+R0027+R0028+R0029+R0030+R0031+R0032+R0033+R0034+R0035+R0036+R0037+R0038+R0039+R0040+R0041+R0042+R0043+R0044+R0045+R0046+R0047";
        DataBaseIndex.Typ = "3";
        TG1_Thread.Typ = "'TG1_CompareLeftDriveRight_TH'";
        TG1_Thread.Max = "'TG1_CompareLeftDriveRightPureClock_TH'";
        TG2_Thread.Typ = "'TG2_CompareLeftDriveRight_TH'";
        TG2_Thread.Max = "'TG2_CompareLeftDriveRightPureClock_TH'";
        TG3_Thread.Typ = "'TG3_CompareLeftDriveRight_TH'";
        TG3_Thread.Max = "'TG3_CompareLeftDriveRightPureClock_TH'";
        TG4_Thread.Typ = "'TG4_CompareLeftDriveRight_TH'";
        TG4_Thread.Max = "'TG4_CompareLeftDriveRightPureClock_TH'";
        TRNG_Thread = "'TRNG_8K_CompareLeftDriveRight_TH'";
        RowComment1.Min = "strcat('CompareLeft, Inside Loop ',InsideLoopString,', OverAll Running Tally, Drive to Compare')";
        RowComment1.Typ = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG1_DRIVE_TO_COMPARE')";
        RowComment2 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG2_DRIVE_TO_COMPARE')";
        RowComment3 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG3_DRIVE_TO_COMPARE')";
        RowComment4 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TG4_DRIVE_TO_COMPARE')";
        RowComment5 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        RowComment6.Min = "strcat('CompareLeft, Inside Loop ',InsideLoopString,', TRNG, OverAll Running Tally, Search Algorithms')";
        RowComment6.Typ = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearSearch')";
        RowComment7 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseBinaryFineLinearSearch')";
        RowComment8 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_CoarseLinearFineLinear')";
        RowComment9 = "strcat('CompareLeft, ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_LinearFailToPassSearch ')";
        TestNumberMeasDriveEdges = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)/1ns*1e4+350+10*GetCounter(1)";
        LineLengthCorrectionArray = "0ns{(ResultsArray11-fabs(TG1_DriveEvent.Typ.TRNG_Right-LH_StrobeEvent.Typ.TRNG_Right)-LineLength*0)/Per*1ns*0}";
        TG1_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG1_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG2_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG2_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG3_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG3_DriveEvent.Max = "LH_StrobeEvent+3ns";
        TG4_DriveEvent.Min = "LH_StrobeEvent-1ns";
        TG4_DriveEvent.Max = "LH_StrobeEvent+3ns";
    }
    __Category FunctionalCheck {
        __Inherit DriveRight;
        DataBaseIndex.Typ = "4";
        LH_StrobeEvent = "Per/10*9";
        TG1_DriveEvent = "Per/4";
        TG2_DriveEvent.Typ = "Per/2";
        TG3_DriveEvent.Typ = "Per/2";
        TG4_DriveEvent.Typ = "Per/100*76";
    }
    __Category TRNG_Right {
        __Inherit DriveRight;
        DataBaseIndex.Typ = "5";
        RowComment5 = "strcat('DriveRight, LineLength Error for Per ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        TestNumberTRNG = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)*1e5/1ns+500+10*GetCounter(1)";
        LineLengthCorrectionArray = "ResultsArray11-fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right)";
    }
    __Category TRNG_Left {
        __Inherit DriveLeft;
        DataBaseIndex.Typ = "6";
        RowComment5 = "strcat('DriveLeft, LineLength Error for Per ',Per_String,', InsideLoop ',InsideLoopString,', TRNG_BinarySearch')";
        TestNumberTRNG = "select(GetCounter(0)+1,Per1,Per2,Per3,Per4,Per5,Per6)*1e5/1ns+550+10*GetCounter(1)";
        LineLengthCorrectionArray = "ResultsArray12-(TG1_DriveEvent.Typ.TRNG_Left-LH_StrobeEvent.Typ.TRNG_Left+RisingEdgeDeltaTG1.Typ.TRNG_Left*0)";
    }
    __ParamGlobals {
            PinsToTest { __Type = PIN; }
            PinsToDrive { __Type = PIN; }
            NumberSitesActive { __Type = SCALAR; }
            SitesActiveString { __Type = STRING; }
            NumTestPins { __Type = INTEGER; }
            ArrayIndexNumTestPins { __Type = SCALAR; }
            DataBaseIndex { __Type = SCALAR; }
            NumSteps { __Type = SCALAR; __Comment = "Max Number of possible steps for binary search"; }
            DebugLevel { __Type = SCALAR; __Comment = "0, do nothing, 1 print out final transistion status, 2 print out results from each search step"; }
            TotalPossibleFailCount { __Type = SCALAR; }
            TargetFailCount { __Type = SCALAR; }
            FailCountTolerance { __Type = SCALAR; __Comment = "Confidence Level for fail count target"; }
            MaxRes { __Type = s; __Comment = "fail safe parameter so you are not stuck in an infinite loop for the edge search"; }
            MinValueOffset { __Type = s; }
            MaxValueOffset { __Type = s; }
            BooleanA { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            BooleanB { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            BooleanC { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            BooleanD { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            BooleanE { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            BooleanF { __Type = BOOLEAN; __Comment = "General Purpose boolean"; }
            ResetToZeroBool { __Type = BOOLEAN; __Comment = "Boolean for reseting stat variables to zero for new test run"; }
            ResetToZeroBoolTRNG { __Type = BOOLEAN; __Comment = "Boolean for reseting stat variables to zero for new test run"; }
            RowResultsValid { __Type = BOOLEAN[INTEGER]; }
            OneOrMoreRowResultsValid { __Type = BOOLEAN; }
            TG1_Thread { __Type = STRING; }
            TG2_Thread { __Type = STRING; }
            TG3_Thread { __Type = STRING; }
            TG4_Thread { __Type = STRING; }
            TRNG_Thread { __Type = STRING; }
            InsideLoopString { __Type = STRING; }
            Per1_String { __Type = STRING; }
            Per2_String { __Type = STRING; }
            Per3_String { __Type = STRING; }
            Per4_String { __Type = STRING; }
            Per5_String { __Type = STRING; }
            Per6_String { __Type = STRING; }
            Per_String { __Type = STRING; }
            RowComment1 { __Type = STRING; }
            RowComment2 { __Type = STRING; }
            RowComment3 { __Type = STRING; }
            RowComment4 { __Type = STRING; }
            RowComment5 { __Type = STRING; }
            RowComment6 { __Type = STRING; }
            RowComment7 { __Type = STRING; }
            RowComment8 { __Type = STRING; }
            RowComment9 { __Type = STRING; }
            RowComment10 { __Type = STRING; }
            ResultsArray0 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray1 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray2 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray3 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray4 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray5 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray6 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray7 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray8 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray9 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray10 { __Type = SCALAR[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray11 { __Type = s[SCALAR]; __Comment = "Use Once to hold LineLengthCorrectionArray values"; }
            ResultsArray12 { __Type = s[SCALAR]; __Comment = "Use Once to hold LineLengthCorrectionArray values"; }
            ResultsArray13 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray14 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray15 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray16 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray17 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray18 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray19 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            ResultsArray20 { __Type = s[INTEGER]; __Comment = "GeneralPurposeArray"; }
            SitesMergedArray1 { __Type = s[INTEGER]; __Comment = "Data from all sites merged to scalar array"; }
            SitesMergedArray2 { __Type = s[INTEGER]; __Comment = "Data from all sites merged to scalar array"; }
            SitesMergedArray3 { __Type = s[INTEGER]; __Comment = "Data from all sites merged to scalar array"; }
            SitesMergedArray4 { __Type = s[INTEGER]; __Comment = "Data from all sites merged to scalar array"; }
            SitesMergedArray5 { __Type = s[INTEGER]; }
            SitesMergedArray6 { __Type = s[INTEGER]; }
            SitesMergedArray7 { __Type = s[INTEGER]; }
            SitesMergedArray8 { __Type = s[INTEGER]; }
            SitesMergedArray9 { __Type = s[INTEGER]; }
            SitesMergedArray10 { __Type = s[INTEGER]; }
            SitesMergedArray11 { __Type = s[INTEGER]; }
            SitesMergedArray12 { __Type = s[INTEGER]; }
            MeanResults13 { __Type = s; __Comment = "Mask should match PinsToTest"; }
            MeanResults14 { __Type = s; __Comment = "Mask should match PinsToTest"; }
            MeanResults15 { __Type = s; __Comment = "Mask should match PinsToTest"; }
            MeanResults16 { __Type = s; __Comment = "Mask should match PinsToTest"; }
            TestNumberMeasDriveEdges { __Type = SCALAR; }
            TestNumberTRNG { __Type = SCALAR; }
            SpecNameLH_StrobeEvent { __Type = STRING; }
            SpecNameTG1_DriveEvent { __Type = STRING; }
            SpecNameTG2_DriveEvent { __Type = STRING; }
            SpecNameTG3_DriveEvent { __Type = STRING; }
            SpecNameTG4_DriveEvent { __Type = STRING; }
            LH_StrobeEvent { __Type = s; }
            LH_StrobeEvent2 { __Type = s; }
            lh_StrobeEvent { __Type = s; }
            LineLengthCorrectionArray { __Type = s[SCALAR]; }
            TG1_DriveEvent { __Type = s; }
            TG2_DriveEvent { __Type = s; }
            TG3_DriveEvent { __Type = s; }
            TG4_DriveEvent { __Type = s; }
            RisingEdgeDelta { __Type = s; __Comment = "Start and Stop for LineLength axis parameter"; }
            RisingEdgeDeltaTG1 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            RisingEdgeDeltaTG2 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            RisingEdgeDeltaTG3 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            RisingEdgeDeltaTG4 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            FallingEdgeDeltaTG1 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            FallingEdgeDeltaTG2 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            FallingEdgeDeltaTG3 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            FallingEdgeDeltaTG4 { __Type = s; __Comment = "LineLength: delta between data drive starting point and compare strobe"; }
            SpcNumBins { __Type = SCALAR; }
            SpcBinValue { __Type = SCALAR; }
            SpcMinValue { __Type = SCALAR; }
            SpcMaxValue { __Type = SCALAR; }
            SpcPercentIncr { __Type = SCALAR; __Comment = "spacing on the y-axis of printed histogram"; }
            SpcBinIncr { __Type = SCALAR; __Comment = "spacing on the x-axis of the printed histogram"; }
            SpcUSL { __Type = SCALAR; }
            SpcLSL { __Type = SCALAR; }
            OverAllMax { __Type = SCALAR; }
    }
}

__Spec DCSPEC {
    __Category FuncLev {
        VOH.Min = "V50-(VIH-VIL)/4";
        VOH.Typ = "V50+(VIH-VIL)/10";
        VOH.Max = "V50-(VIH-VIL)/4";
        VOL.Min = "V50+(VIH-VIL)/4";
        VOL.Typ = "V50-(VIH-VIL)/10";
        VOL.Max = "V50+(VIH-VIL)/4";
        VIH.Min = "2V";
        VIH.Typ = "3V";
        VIH.Max = "4V";
        VIL = "0V";
        V50 = "VIL+(VIH-VIL)/2";
        VREF = "V50";
        IOL = "2mA*2.5";
        IOH = "-2mA*2.5";
    }
    __Category EdgeSearchLev {
        __Inherit FuncLev;
        VOH.Max = "V50*(1.06667*0+1.0025)";
        VOL.Min = "V50*0.975";
        VIH.Typ = "3V+300mV";
        VIL = "0V-200mV";
    }
    __ParamGlobals {
            VOH { __Type = V; }
            VOL { __Type = V; }
            VIH { __Type = V; }
            VIL { __Type = V; }
            V50 { __Type = V; }
            VREF { __Type = V; }
            IOL { __Type = A; }
            IOH { __Type = A; }
    }
}

__SubFlow My_loadFlow {
    __TestGroup OnLoadInitializationStuff {
        __XCoord = (84,55);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
        }
        __TestID = "\'11\'";
        __SyncPoint = __True;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "TG1_DriveEvent.Typ->TG1_DriveEvent"; }
            __Block[0] = {
                __Title = InitializePerStringVariables;
                __TestMethod {
                    __Name = LTXCapps::mFloatToString;
                    __ArrayOfGroup {
                        __ArrayOf = A_num;
                        __ArrayOf = Units;
                        __ArrayOf = OutString;
                        __Row  {
                            A_num = __Expression { __String = "Per1"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per1_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "Per2"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per2_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "Per3"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per3_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "Per4"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per4_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "Per5"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per5_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "Per6"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per6_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "GetCounter(1)"; }
                            OutString = __Expression { __String = "#->InsideLoopString"; __Mode = Output; }
                        }
                    }
                }
            }
        }
    }
    __StartNode = OnLoadInitializationStuff;
}

__SubFlow unDefaultReset {
    __Node evResetBin_109 {
        __XCoord = (192,38);
        __InputPosition = 255;
        __TestID = "\'4\'";
        __Exec = evResetBin;
    }
    __TestGroup ResetTheCounters {
        __XCoord = (62,26);
        __Port[0] {
            __PortPosition = 87;
        }
        __InputPosition = 264;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
        }
        __TestID = "\'9\'";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = ResetTheCounters;
    __PortConnections {
        ResetTheCounters __Port[0] = evResetBin_109;
    }
}

__SubFlow CheckAdapterBoard_OnLoad {
    __TestGroup FindAdapterBoard {
        __XCoord = (103,86);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 0;
        __TestID = "2000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = FindAdapterBoard;
}

__Thread TG12_WinCloseHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_WinCloseHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_WinCloseHigh_Pass_Stop"; }
    }
}

__Thread TG12_WinCloseLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_WinCloseLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_WinCloseLow_Pass_Stop"; }
    }
}

__Thread TG12_CwFloat_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwFloat_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwFloat_Pass_Stop"; }
    }
}

__Thread TG12_CwHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwHigh_Pass_Stop"; }
    }
}

__Thread TG12_CwLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwLow_Pass_Stop"; }
    }
}

__Thread TG12_CwValid_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwValid_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwValid_Pass_Stop"; }
    }
}

__Thread TG1_DATANOT_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATANOT_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATANOT_Fall_Stop"; }
    }
}

__Thread TG1_DATANOT_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATANOT_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATANOT_Rise_Stop"; }
    }
}

__Thread TG1_DATA_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATA_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATA_Fall_Stop"; }
    }
}

__Thread TG1_DATA_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATA_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_DATA_Rise_Stop"; }
    }
}

__Thread TG1_HIGHIFONE_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_HIGHIFONE_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_HIGHIFONE_Rise_Stop"; }
    }
}

__Thread TG1_HIGH_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_HIGH_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_HIGH_Rise_Stop"; }
    }
}

__Thread TG1_LOWIFZERO_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_LOWIFZERO_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_LOWIFZERO_Fall_Stop"; }
    }
}

__Thread TG1_LOW_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_LOW_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG1_LOW_Fall_Stop"; }
    }
}

__Thread TG2_CmpFloat_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpFloat_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpFloat_Pass_Stop"; }
    }
}

__Thread TG2_CmpHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpHigh_Pass_Stop"; }
    }
}

__Thread TG2_CmpLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLow_Pass_Stop"; }
    }
}

__Thread TG2_DATANOT_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATANOT_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATANOT_Fall_Stop"; }
    }
}

__Thread TG2_DATANOT_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATANOT_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATANOT_Rise_Stop"; }
    }
}

__Thread TG2_DATA_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATA_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATA_Fall_Stop"; }
    }
}

__Thread TG2_DATA_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATA_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_DATA_Rise_Stop"; }
    }
}

__Thread TG2_HIGHIFONE_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_HIGHIFONE_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_HIGHIFONE_Rise_Stop"; }
    }
}

__Thread TG2_HIGH_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_HIGH_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_HIGH_Rise_Stop"; }
    }
}

__Thread TG2_LOWIFZERO_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_LOWIFZERO_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_LOWIFZERO_Fall_Stop"; }
    }
}

__Thread TG2_LOW_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_LOW_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG2_LOW_Fall_Stop"; }
    }
}

__Thread TG34_WinCloseHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_WinCloseHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_WinCloseHigh_Pass_Stop"; }
    }
}

__Thread TG34_WinCloseLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_WinCloseLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_WinCloseLow_Pass_Stop"; }
    }
}

__Thread TG34_CwFloat_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwFloat_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwFloat_Pass_Stop"; }
    }
}

__Thread TG34_CwHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwHigh_Pass_Stop"; }
    }
}

__Thread TG34_CwLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwLow_Pass_Stop"; }
    }
}

__Thread TG34_CwValid_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwValid_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwValid_Pass_Stop"; }
    }
}

__Thread TG3_DATANOT_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATANOT_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATANOT_Fall_Stop"; }
    }
}

__Thread TG3_DATANOT_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATANOT_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATANOT_Rise_Stop"; }
    }
}

__Thread TG3_DATA_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATA_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATA_Fall_Stop"; }
    }
}

__Thread TG3_DATA_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATA_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_DATA_Rise_Stop"; }
    }
}

__Thread TG3_HIGHIFONE_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_HIGHIFONE_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_HIGHIFONE_Rise_Stop"; }
    }
}

__Thread TG3_HIGH_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_HIGH_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_HIGH_Rise_Stop"; }
    }
}

__Thread TG3_LOWIFZERO_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_LOWIFZERO_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_LOWIFZERO_Fall_Stop"; }
    }
}

__Thread TG3_LOW_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_LOW_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG3_LOW_Fall_Stop"; }
    }
}

__Thread TG4_CmpFloat_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpFloat_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpFloat_Pass_Stop"; }
    }
}

__Thread TG4_CmpHigh_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpHigh_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpHigh_Pass_Stop"; }
    }
}

__Thread TG4_CmpLow_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLow_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLow_Pass_Stop"; }
    }
}

__Thread TG4_DATANOT_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATANOT_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATANOT_Fall_Stop"; }
    }
}

__Thread TG4_DATANOT_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATANOT_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATANOT_Rise_Stop"; }
    }
}

__Thread TG4_DATA_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATA_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATA_Fall_Stop"; }
    }
}

__Thread TG4_DATA_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATA_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_DATA_Rise_Stop"; }
    }
}

__Thread TG4_HIGHIFONE_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_HIGHIFONE_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_HIGHIFONE_Rise_Stop"; }
    }
}

__Thread TG4_HIGH_Rise_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_HIGH_Rise_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_HIGH_Rise_Stop"; }
    }
}

__Thread TG4_LOWIFZERO_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_LOWIFZERO_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_LOWIFZERO_Fall_Stop"; }
    }
}

__Thread TG4_LOW_Fall_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_LOW_Fall_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat3.TG4_LOW_Fall_Stop"; }
    }
}

__Thread TG2_CmpLowHold_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLowHold_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLowHold_Pass_Stop"; }
    }
}

__Thread TG4_CmpLowHold_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLowHold_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLowHold_Pass_Stop"; }
    }
}

__Thread TG2_CmpHighHold_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpHighHold_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpHighHold_Pass_Stop"; }
    }
}

__Thread TG4_CmpHighHold_Pass_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpHighHold_Pass_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpHighHold_Pass_Stop"; }
    }
}

__Thread TG12_CwLow_Pass_MX20C_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwLow_Pass_MX20C_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG12_CwLow_Pass_MX20C_Stop"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
    }
}

__Thread TG2_CmpLow_Pass_MX20C_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLow_Pass_MX20C_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG2_CmpLow_Pass_MX20C_Stop"; }
    }
}

__Thread TG34_CwLow_Pass_MX20C_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwLow_Pass_MX20C_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG34_CwLow_Pass_MX20C_Stop"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
    }
}

__Thread TG4_CmpLow_Pass_MX20C_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLow_Pass_MX20C_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "Pat4.TG4_CmpLow_Pass_MX20C_Stop"; }
    }
}
__Thread TG1_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG1_CompareLeftDriveRight_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG1_CompareLeftDriveRight_Stop"; }
    }
}
__Thread TG2_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG2_CompareLeftDriveRight_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG2_CompareLeftDriveRight_Stop"; }
    }
}
__Thread TG3_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG3_CompareLeftDriveRight_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG3_CompareLeftDriveRight_Stop"; }
    }
}
__Thread TG4_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG4_CompareLeftDriveRight_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG4_CompareLeftDriveRight_Stop"; }
    }
}
__Thread TG1_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG1_CompareRightDriveLeft_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG1_CompareRightDriveLeft_Stop"; }
    }
}
__Thread TG2_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG2_CompareRightDriveLeft_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG2_CompareRightDriveLeft_Stop"; }
    }
}
__Thread TG3_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG3_CompareRightDriveLeft_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG3_CompareRightDriveLeft_Stop"; }
    }
}
__Thread TG4_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG4_CompareRightDriveLeft_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG4_CompareRightDriveLeft_Stop"; }
    }
}
__Thread TG1_CompareRightDriveLeftPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG1_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG1_PureClock_Stop"; }
    }
}
__Thread TG1_CompareLeftDriveRightPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG1_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG1_PureClock_Stop"; }
    }
}
__Thread TG2_CompareRightDriveLeftPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG2_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG2_PureClock_Stop"; }
    }
}
__Thread TG2_CompareLeftDriveRightPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG2_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG2_PureClock_Stop"; }
    }
}
__Thread TG3_CompareRightDriveLeftPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG3_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG3_PureClock_Stop"; }
    }
}
__Thread TG3_CompareLeftDriveRightPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG3_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG3_PureClock_Stop"; }
    }
}
__Thread TG4_CompareRightDriveLeftPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG4_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareRightDriveLeft.TG4_PureClock_Stop"; }
    }
}
__Thread TG4_CompareLeftDriveRightPureClock_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG4_PureClock_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "CompareLeftDriveRight.TG4_PureClock_Stop"; }
    }
}

__WaveformTable PG0 PG0 {
    __Cell "AllPins" 0/1 HFDrive {
        __Data 6/7;
    }
    __Cell "AllPins" L/H/. HFComp {
        __Data 0/1/2;
    }
}

__WaveformTable PG3 PG3 {
    __Period "Per";
    __Cell "AllPins" o DoNothing {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { }
        }
    }
    __Cell "AllPins" 0/1 Drive0v {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "0nS"; __DriveData @ "0nS"; }
        }
    }
    __Cell "AllPins" x OFF_0nS {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
    }
    __Cell "AllPins" A HIGH_TG1 {
        __Data 7;
        __Drive {
            __Waveform { __DriveHigh @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" B HIGH_TG2 {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" C HIGH_TG3 {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" D HIGH_TG4 {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" E TG1_OFF {
        __Data 7;
        __Drive {
            __Waveform { __DriveOff @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" F TG2_OFF {
        __Data 7;
        __Drive {
            __Waveform { __DriveOff @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" G TG3_OFF {
        __Data 7;
        __Drive {
            __Waveform { __DriveOff @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" J TG4_OFF {
        __Data 7;
        __Drive {
            __Waveform { __DriveOff @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" K TG1_ON {
        __Data 7;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" M TG2_ON {
        __Data 7;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" N TG3_ON {
        __Data 7;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" P TG4_ON {
        __Data 7;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" Q TG1_LOW {
        __Data 7;
        __Drive {
            __Waveform { __DriveLowIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" R TG2_LOW {
        __Data 7;
        __Drive {
            __Waveform { __DriveLowIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" S TG3_LOW {
        __Data 7;
        __Drive {
            __Waveform { __DriveLowIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" T TG4_LOW {
        __Data 7;
        __Drive {
            __Waveform { __DriveLowIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" ,/U TG1_DATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" %/V TG2_DATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" =/W TG3_DATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" -/Y TG4_DATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 2/a TG1_ONDATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 3/b TG2_ONDATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 4/c TG3_ONDATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 5/d TG4_ONDATA {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 6/e TG1_DATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNotIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 7/f TG2_DATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNotIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 8/g TG3_DATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNotIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 9/j TG4_DATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNotIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" i/k TG1_ONDATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNot @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" ;/m TG2_ONDATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNot @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" >/n TG3_ONDATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNot @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" </p TG4_ONDATANOT {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveDataNot @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" q TG1_HIGHIFONE {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOnAndOne @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" r TG2_HIGHIFONE {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOnAndOne @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" s TG3_HIGHIFONE {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOnAndOne @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" t TG4_HIGHIFONE {
        __Data 7;
        __Drive {
            __Waveform { __DriveHighIfOnAndOne @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" u TG1_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" v TG2_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" w TG3_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" y TG4_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveDataIfOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" ./: DriveOffWave {
        __Data 6/7;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveData @ "0nS"; __DriveOff @ "2nS"; }
        }
    }
    __Cell "AllPins" L/H Stb_LH {
        __Data 0/1;
        __Drive {
            __EntryState __DriveOff;
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareData @ TG4_LOWIFZERO.D1 -> Per + "LineLength+WireLength"; }
        }
    }
    __Cell "AllPins" z/Z Stb_Off {
        __Data 4/5;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
        __Compare {
            __Waveform { __CompareFloat @ TG4_LOWIFZERO.D1 -> Per + "LineLength+WireLength"; }
        }
    }
}

__WaveformTable SimplePG SimplePG {
    __Period "Per";
    __Cell "AllPins" o DoNothing {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { }
        }
    }
    __Cell "AllPins" y Simple_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 0/1 DriveTG1 {
        __Data 6/7;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveData @ "TG1_DriveEvent"; }
        }
    }
    __Cell "AllPins" 2/3 DriveTG2 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "TG2_DriveEvent/32*14"; __DriveData @ "TG2_DriveEvent"; }
        }
    }
    __Cell "AllPins" 4/5 DriveTG3 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "Tzero"; __DriveDataNot @ "TG3_DriveEvent/2"; __DriveData @ "TG3_DriveEvent"; }
        }
    }
    __Cell "AllPins" 6 DriveTG4_Lo {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { __DriveHigh @ "TG4_DriveEvent/128*31"; __DriveLow @ "TG4_DriveEvent/64*31"; __DriveHigh @ "TG4_DriveEvent/64*47"; __DriveLow @ "TG4_DriveEvent"; }
        }
    }
    __Cell "AllPins" 7 DriveTG4_Hi {
        __Data 6;
        __Drive {
            __EntryState __DriveHigh;
            __Waveform { __DriveLow @ "SimplePG__SimplePG.DriveTG4_Lo.D1"; __DriveHigh @ "SimplePG__SimplePG.DriveTG4_Lo.D2"; __DriveLow @ "SimplePG__SimplePG.DriveTG4_Lo.D3"; __DriveHigh @ "SimplePG__SimplePG.DriveTG4_Lo.D4"; }
        }
    }
    __Cell "AllPins" x OFF_0nS {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
    }
    __Cell "AllPins" L/H Stb_LH_Rising {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ "LH_StrobeEvent"; }
        }
    }
    __Cell "AllPins" z/Z Stb_Off {
        __Data 4/5;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareFloat @ Simple_LOWIFZERO.D1 -> HalfPer + "LineLength+WireLength"; }
        }
    }
    __Cell "AllPins" l/h Stb_lh_Falling {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ "lh_StrobeEvent"; }
        }
    }
}

__WaveformTable PG4 PG4 {
    __Period "Per";
    __Cell "AllPins" o DoNothing {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { }
        }
    }
    __Cell "AllPins" x/X X_nodelay {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
    }
    __Cell "AllPins" d/u DriveAt0nS {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "0nS"; __DriveData @ "0nS"; }
        }
    }
    __Cell "AllPins" 0/1 Drive0v {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "0nS"; __DriveData @ Stb_TG12_CwValid_Pass.C1 -> Per + "-WireLength-LineLength"; }
        }
    }
    __Cell "AllPins" ./: DriveOffWave {
        __Data 6/7;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveData @ "0nS"; __DriveOff @ Stb_TG12_CwValid_Pass.C1 -> Per + "-WireLength-LineLength"; }
        }
    }
    __Cell "AllPins" A Stb_TG12_CwValid_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenFloatNot @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" B Stb_TG34_CwValid_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenFloatNot @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" C Stb_TG12_CwFloat_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenFloat @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" D Stb_TG34_CwFloat_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenFloat @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" E Stb_TG12_CwLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenLow @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" F Stb_TG34_CwLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenLow @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" G Stb_TG12_CwHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenHigh @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" H Stb_TG34_CwHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenHigh @ "StrobeTime"; __CompareClose @ C1 -> "3nS"; }
        }
    }
    __Cell "AllPins" I Stb_TG2_CmpFloat_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareFloat @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" J Stb_TG4_CmpFloat_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareFloat @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" K Stb_TG2_CmpLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareLow @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" L Stb_TG4_CmpLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareLow @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" M Stb_TG2_CmpHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareHigh @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" N Stb_TG4_CmpHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareHigh @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" P Stb_TG12_WinCloseLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenLow @ C2 -> "-3nS"; __CompareClose @ "StrobeTime + Per"; }
        }
    }
    __Cell "AllPins" Q Stb_TG34_WinCloseLow_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenLow @ C2 -> "-3nS"; __CompareClose @ "StrobeTime + Per"; }
        }
    }
    __Cell "AllPins" R Stb_TG12_WinCloseHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenHigh @ C2 -> "-3nS"; __CompareClose @ "StrobeTime + Per"; }
        }
    }
    __Cell "AllPins" S Stb_TG34_WinCloseHigh_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareOpenHigh @ Stb_TG34_WinCloseLow_Pass.C2 -> "-3nS"; __CompareClose @ "StrobeTime + Per"; }
        }
    }
    __Cell "AllPins" T Stb_TG2_CmpLowHold_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareLowHold @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" U Stb_TG4_CmpLowHold_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareLowHold @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" V Stb_TG2_CmpHighHold_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareHighHold @ "StrobeTime"; }
        }
    }
    __Cell "AllPins" W Stb_TG4_CmpHighHold_Pass {
        __Data 1;
        __Drive {
            __Waveform { }
        }
        __Compare {
            __Waveform { __CompareHighHold @ "StrobeTime"; }
        }
    }
}
__WaveformCapture UpperHalfFourPairsOfPins_wf {
  __Stop "16";
  __Resolution "625pS*4";
  __Pins "R0044+L0044" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
  __Pins "R0045+L0045" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
  __Pins "R0046+L0046`" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
  __Pins "R0047+L0047" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
}
__WaveformCapture debug_wf {
  __Start "1";
  __Stop "16";
  __Resolution "1ns";
  __Pins "PinsToTest" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
  __Pins "PinsToDrive" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
}
__SubFlow MeasDriveEdges_SubFlow {
    __TestGroup MeasDriveEdges_87 {
        __XCoord = (289,214);
        __Port[0] {
            __PortPosition = 358;
        }
        __InputPosition = 344;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.DriveRight"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "TestNumberMeasDriveEdges.Typ.DriveRight";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = SimplePatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanA -> BooleanA"; }
                __GlobalResult = __Expression { __String = "if( if(Enable_TG1,RowResultsValid[0],TRUE) AND if(Enable_TG2,RowResultsValid[1],TRUE) AND  if(Enable_TG3,RowResultsValid[2],TRUE) AND  if(Enable_TG4,RowResultsValid[3],TRUE), TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL)"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Debug_TG1_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND LTXCapps::ConnectedToTester()"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG4_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&A_DriveEvent_Margin"; }
                }
            }
            __Block[1] = {
                __Title = All_4_TG_Events;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "NOT UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mFasterEdgeSearch;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SearchAlgorithm;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = SearchAxisName;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TestPinMeasurements;
                        __ArrayOf = SearchStatus;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG1_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,4ns)"; }
                            MaxValue = __Expression { __String = "TG1_DriveEvent + 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG2_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,4ns)"; }
                            MaxValue = __Expression { __String = "TG2_DriveEvent + 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG3_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,3.5ns)"; }
                            MaxValue = __Expression { __String = "TG3_DriveEvent + if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,3.5ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEventTG4_Axis'"; }
                            MinValue = __Expression { __String = "TG4_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,1ns)"; }
                            MaxValue = __Expression { __String = "TG4_DriveEvent + if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,3.5ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[2] = {
                __Title = DebugBinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mBinaryEdgeSearch;
                    DebugLevel = __Expression { __String = "DebugLevel"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SpecParameterName;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = TargetValue;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TargetFailCount;
                        __ArrayOf = MeasuredResults;
                        __ArrayOf = NumSearchSteps;
                        __ArrayOf = FinalFailCount;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG1_DriveEvent"; }
                            MinValue = __Expression { __String = "TG1_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG1_DriveEvent+MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG2_DriveEvent"; }
                            MinValue = __Expression { __String = "TG2_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG2_DriveEvent+MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG3_DriveEvent"; }
                            MinValue = __Expression { __String = "TG3_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG3_DriveEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG4_DriveEvent"; }
                            MinValue = __Expression { __String = "TG4_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG4_DriveEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500,TargetFailCount,TargetFailCount.Max)"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                    FailCountTolerance = __Expression { __String = "FailCountTolerance"; }
                    MaxRes = __Expression { __String = "MaxRes"; }
                }
            }
            __Block[3] = {
                __Title = TG1_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG1 "; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG1_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = TG2_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG2"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG2_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = TG3_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG3"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG3_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = TG4_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG4"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = "&A_DriveEventTG4_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG4_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = CheckThatResultsAreValid;
                __Value = __Expression { __String = "#->RowResultsValid"; __Mode = Output; }
                __TestMethod {
                    __Name = LTXCapps::mAllValuesValid;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = "ResultsArray13"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = "ResultsArray14"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = "ResultsArray15"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = "ResultsArray16"; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = TG1_StatsAnalysis;
                __EnableExpression = __Expression { __String = "Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex.Max"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    USL = __Expression { __String = "1.5*TG1_DriveEvent"; }
                    LSL = __Expression { __String = "-1.5*TG1_DriveEvent"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 AND RowResultsValid[0]"; }
                            RowComment = __Expression { __String = "RowComment10"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13"; }
                            RowMean = __Expression { __String = "#->ResultsArray0[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray0[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray0[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray0[3]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[9] = {
                __Title = DebugPrintOutResults_1;
                __TestMethod {
                    __Name = LTXCapps::mPrintPinsAndValues;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = Pins;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[0] AND Enable_TG1 OR (DebugPrintPinInfo AND Enable_TG1)"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[1]  AND Enable_TG2 OR (DebugPrintPinInfo AND Enable_TG2)"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[2] AND Enable_TG3 OR (DebugPrintPinInfo AND Enable_TG3)"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[3] AND Enable_TG4 OR (DebugPrintPinInfo AND Enable_TG4)"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                        }
                    }
                }
            }
            __Block[10] = {
                __Title = RunningAnalysis;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    HistogramArray = __Expression { __String = "if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray18,#->ResultsArray17)"; __Mode = Output; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray1[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray1[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray1[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray1[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray1[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray2[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray2[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray2[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray2[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray2[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray3[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray3[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray3[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray3[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray3[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray4[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray4[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray4[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray4[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray4[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[11] = {
                __Title = PrintToLogFile;
                __EnableExpression = __Expression { __String = ".RunningAnalysis.Enable"; }
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1"; }
                            Mean = __Expression { __String = "ResultsArray1[0]"; }
                            Min = __Expression { __String = "ResultsArray1[1]"; }
                            Max = __Expression { __String = "ResultsArray1[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray1[3]"; }
                            Cpk = __Expression { __String = "ResultsArray1[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment2"; }
                            Mean = __Expression { __String = "ResultsArray2[0]"; }
                            Min = __Expression { __String = "ResultsArray2[1]"; }
                            Max = __Expression { __String = "ResultsArray2[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray2[3]"; }
                            Cpk = __Expression { __String = "ResultsArray2[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment3"; }
                            Mean = __Expression { __String = "ResultsArray3[0]"; }
                            Min = __Expression { __String = "ResultsArray3[1]"; }
                            Max = __Expression { __String = "ResultsArray3[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray3[3]"; }
                            Cpk = __Expression { __String = "ResultsArray3[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment4"; }
                            Mean = __Expression { __String = "ResultsArray4[0]"; }
                            Min = __Expression { __String = "ResultsArray4[1]"; }
                            Max = __Expression { __String = "ResultsArray4[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray4[3]"; }
                            Cpk = __Expression { __String = "ResultsArray4[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "((RowResultsValid[0] AND Enable_TG1) OR (RowResultsValid[1] AND Enable_TG2) OR (RowResultsValid[2] AND Enable_TG3) OR (RowResultsValid[3] AND Enable_TG4))"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[12] = {
                __Title = DumpPinDataToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mLogDataDump;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = Pins;
                        __ArrayOf = PreFix;
                        __ArrayOf = PostFix;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment1,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment2,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment3,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment4,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                        }
                    }
                }
            }
            __Block[13] = {
                __Title = PrintMiscTG1InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG1 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG1_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG1_DriveEvent-MeanResults13"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[14] = {
                __Title = PrintMiscTG2InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[1] AND Enable_TG2"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG2 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG2_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG2_DriveEvent-MeanResults14"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[15] = {
                __Title = PrintMiscTG3InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG3 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG3_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG3_DriveEvent-MeanResults15"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[16] = {
                __Title = PrintMiscTG4InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG4 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG4_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG4_DriveEvent-MeanResults16"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[17] = {
                __Title = PrintSpacer;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[18] = {
                __Title = ConsolidateTheData;
                __TestMethod {
                    __Name = LTXCapps::mConcatArrays;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SrcArray;
                        __ArrayOf = DestArray;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            SrcArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray5"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray5"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SrcArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray5"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray5"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SrcArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray5"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray5"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SrcArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray5"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray5"; __Mode = Output; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup MeasDriveEdges_88 {
        __XCoord = (522,202);
        __Port[0] {
            __PortPosition = 85;
        }
        __InputPosition = 357;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.DriveLeft"; __Type = INTEGER; }
        }
        __TestID = "TestNumberMeasDriveEdges.Typ.DriveLeft";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = SimplePatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanA -> BooleanA"; }
                __GlobalResult = __Expression { __String = "if( if(Enable_TG1,RowResultsValid[0],TRUE) AND if(Enable_TG2,RowResultsValid[1],TRUE) AND  if(Enable_TG3,RowResultsValid[2],TRUE) AND  if(Enable_TG4,RowResultsValid[3],TRUE), TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL)"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Debug_TG1_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND LTXCapps::ConnectedToTester()"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG4_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&A_DriveEvent_Margin"; }
                }
            }
            __Block[1] = {
                __Title = All_4_TG_Events;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "NOT UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mFasterEdgeSearch;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SearchAlgorithm;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = SearchAxisName;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TestPinMeasurements;
                        __ArrayOf = SearchStatus;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG1_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,5ns)"; }
                            MaxValue = __Expression { __String = "TG1_DriveEvent + 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG2_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,5ns)"; }
                            MaxValue = __Expression { __String = "TG2_DriveEvent + 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEvent_Axis'"; }
                            MinValue = __Expression { __String = "TG3_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,3.5ns)"; }
                            MaxValue = __Expression { __String = "TG3_DriveEvent + if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,4ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_DriveEventTG4_Axis'"; }
                            MinValue = __Expression { __String = "TG4_DriveEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,1nS,1ns)"; }
                            MaxValue = __Expression { __String = "TG4_DriveEvent + if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,3.5ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[2] = {
                __Title = DebugBinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mBinaryEdgeSearch;
                    DebugLevel = __Expression { __String = "DebugLevel"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SpecParameterName;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = TargetValue;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TargetFailCount;
                        __ArrayOf = MeasuredResults;
                        __ArrayOf = NumSearchSteps;
                        __ArrayOf = FinalFailCount;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG1_DriveEvent"; }
                            MinValue = __Expression { __String = "TG1_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG1_DriveEvent+MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG2_DriveEvent"; }
                            MinValue = __Expression { __String = "TG2_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG2_DriveEvent+MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG3_DriveEvent"; }
                            MinValue = __Expression { __String = "TG3_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG3_DriveEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SpecParameterName = __Expression { __String = "SpecNameLH_StrobeEvent"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "EmptyPinGroup"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "TG4_DriveEvent"; }
                            MinValue = __Expression { __String = "TG4_DriveEvent-MinValueOffset"; }
                            MaxValue = __Expression { __String = "TG4_DriveEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500,TargetFailCount,TargetFailCount.Max)"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                    FailCountTolerance = __Expression { __String = "FailCountTolerance"; }
                    MaxRes = __Expression { __String = "MaxRes"; }
                }
            }
            __Block[3] = {
                __Title = TG1_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG1 "; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG1_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = TG2_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG2"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG2_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = TG3_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG3"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = "&A_DriveEvent_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG3_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = TG4_DRIVE_TO_COMPARE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG4"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = "&A_DriveEventTG4_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TG4_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = CheckThatResultsAreValid;
                __Value = __Expression { __String = "#->RowResultsValid"; __Mode = Output; }
                __TestMethod {
                    __Name = LTXCapps::mAllValuesValid;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = "ResultsArray13"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = "ResultsArray14"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = "ResultsArray15"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = "ResultsArray16"; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = TG1_StatsAnalysis;
                __EnableExpression = __Expression { __String = "Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex.Max"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    USL = __Expression { __String = "1.5*TG1_DriveEvent"; }
                    LSL = __Expression { __String = "-1.5*TG1_DriveEvent"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 AND RowResultsValid[0]"; }
                            RowComment = __Expression { __String = "RowComment10"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13"; }
                            RowMean = __Expression { __String = "#->ResultsArray0[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray0[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray0[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray0[3]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[9] = {
                __Title = DebugPrintOutResults_1;
                __TestMethod {
                    __Name = LTXCapps::mPrintPinsAndValues;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = Pins;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[0] AND Enable_TG1 OR (DebugPrintPinInfo AND Enable_TG1)"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[1]  AND Enable_TG2 OR (DebugPrintPinInfo AND Enable_TG2)"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[2] AND Enable_TG3 OR (DebugPrintPinInfo AND Enable_TG3)"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[3] AND Enable_TG4 OR (DebugPrintPinInfo AND Enable_TG4)"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                        }
                    }
                }
            }
            __Block[10] = {
                __Title = RunningAnalysis;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    HistogramArray = __Expression { __String = "if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray18,#->ResultsArray17)"; __Mode = Output; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray1[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray1[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray1[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray1[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray1[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray2[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray2[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray2[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray2[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray2[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray3[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray3[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray3[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray3[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray3[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray4[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray4[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray4[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray4[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray4[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[11] = {
                __Title = PrintToLogFile;
                __EnableExpression = __Expression { __String = ".RunningAnalysis.Enable"; }
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1"; }
                            Mean = __Expression { __String = "ResultsArray1[0]"; }
                            Min = __Expression { __String = "ResultsArray1[1]"; }
                            Max = __Expression { __String = "ResultsArray1[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray1[3]"; }
                            Cpk = __Expression { __String = "ResultsArray1[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment2"; }
                            Mean = __Expression { __String = "ResultsArray2[0]"; }
                            Min = __Expression { __String = "ResultsArray2[1]"; }
                            Max = __Expression { __String = "ResultsArray2[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray2[3]"; }
                            Cpk = __Expression { __String = "ResultsArray2[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment3"; }
                            Mean = __Expression { __String = "ResultsArray3[0]"; }
                            Min = __Expression { __String = "ResultsArray3[1]"; }
                            Max = __Expression { __String = "ResultsArray3[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray3[3]"; }
                            Cpk = __Expression { __String = "ResultsArray3[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment4"; }
                            Mean = __Expression { __String = "ResultsArray4[0]"; }
                            Min = __Expression { __String = "ResultsArray4[1]"; }
                            Max = __Expression { __String = "ResultsArray4[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray4[3]"; }
                            Cpk = __Expression { __String = "ResultsArray4[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "((RowResultsValid[0] AND Enable_TG1) OR (RowResultsValid[1] AND Enable_TG2) OR (RowResultsValid[2] AND Enable_TG3) OR (RowResultsValid[3] AND Enable_TG4))"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[12] = {
                __Title = DumpPinDataToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mLogDataDump;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = Pins;
                        __ArrayOf = PreFix;
                        __ArrayOf = PostFix;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment1,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment2,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment3,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment4,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                        }
                    }
                }
            }
            __Block[13] = {
                __Title = PrintMiscTG1InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG1 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG1_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG1_DriveEvent-MeanResults13"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[14] = {
                __Title = PrintMiscTG2InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[1] AND Enable_TG2"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG2 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG2_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG2_DriveEvent-MeanResults14"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[15] = {
                __Title = PrintMiscTG3InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG3 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG3_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG3_DriveEvent-MeanResults15"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[16] = {
                __Title = PrintMiscTG4InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG4 Expected drive data edge placement value : '"; }
                            Variable = __Expression { __String = "TG4_DriveEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Drive Data Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "TG4_DriveEvent-MeanResults16"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[17] = {
                __Title = PrintSpacer;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[18] = {
                __Title = ConsolidateTheData;
                __TestMethod {
                    __Name = LTXCapps::mConcatArrays;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SrcArray;
                        __ArrayOf = DestArray;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            SrcArray = __Expression { __String = "ResultsArray13-(TG1_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray6"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray6"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SrcArray = __Expression { __String = "ResultsArray14-(TG2_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray6"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray6"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SrcArray = __Expression { __String = "ResultsArray15-(TG3_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray6"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray6"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SrcArray = __Expression { __String = "ResultsArray16-(TG4_DriveEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray6"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray6"; __Mode = Output; }
                        }
                    }
                }
            }
        }
    }
    __Node FlowNode_84 {
        __XCoord = (894,255);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __TestGroup PortAction_MeasDriveEdges_83 {
        __XCoord = (781,112);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 303;
        __TestID = "11000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "BooleanA"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "GetCounter(1)"; }
            __PortAction[1] = __Expression { __String = "IncCounter(9)"; }
        }
    }
    __TestGroup SetBooleanA_87 {
        __XCoord = (73,70);
        __Port[0] {
            __PortPosition = 117;
        }
        __InputPosition = 0;
        __TestID = "12000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "TRUE->BooleanA"; }
        }
    }
    __Node Fail_87 {
        __XCoord = (742,263);
        __InputPosition = 2;
        __TestID = "";
        __Exec = Fail;
    }
    __Node FlowNode_116 {
        __XCoord = (199,93);
        __Port[0] {
            __PortPosition = 92;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 287;
        __TestID = "";
        __PortSelect = "EnableDriveRight";
    }
    __Node FlowNode_117 {
        __XCoord = (385,96);
        __Port[0] {
            __PortPosition = 93;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 274;
        __TestID = "";
        __PortSelect = "EnableDriveLeft AND BooleanA";
    }
    __StartNode = SetBooleanA_87;
    __PortConnections {
        MeasDriveEdges_87 __Port[0] = FlowNode_117;
        MeasDriveEdges_88 __Port[0] = PortAction_MeasDriveEdges_83;
        PortAction_MeasDriveEdges_83 __Port[0] = FlowNode_84;
        PortAction_MeasDriveEdges_83 __Port[1] = Fail_87;
        SetBooleanA_87 __Port[0] = FlowNode_116;
        FlowNode_116 __Port[0] = FlowNode_117;
        FlowNode_116 __Port[1] = MeasDriveEdges_87;
        FlowNode_117 __Port[0] = PortAction_MeasDriveEdges_83;
        FlowNode_117 __Port[1] = MeasDriveEdges_88;
    }
    __Background {
        __String = "DriveRightCompareLeft";
        __Data = (0,0,244,301,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "DriveLeftCompareRight";
        __Data = (0,0,477,282,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "BooleanA tracks MeasDriveEdges Result";
        __Data = (0,0,0,25,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
__Mask DutSpecificMask {
    PinsToTest = Typ;
    PinsToDrive = Typ;
    BooleanA = Meas;
    TG1_Thread = Typ;
    TG2_Thread = Typ;
    TG3_Thread = Typ;
    TG4_Thread = Typ;
    RowComment1 = Typ;
    RowComment3 = Typ;
    RowComment4 = Typ;
    RowComment2 = Typ;
    RowComment5 = Typ;
    RowComment6 = Typ;
    BooleanB = Meas;
    RowComment7 = Typ;
    RowComment8 = Typ;
    ResultsArray1 = Meas;
    ResultsArray3 = Meas;
    ResultsArray2 = Meas;
    ResultsArray4 = Meas;
    ResultsArray5 = Meas;
    TestNumberMeasDriveEdges = Typ;
    RisingEdgeDeltaTG1 = Typ;
    RisingEdgeDeltaTG2 = Typ;
    RisingEdgeDeltaTG3 = Typ;
    RisingEdgeDeltaTG4 = Typ;
    FallingEdgeDeltaTG1 = Typ;
    FallingEdgeDeltaTG3 = Typ;
    FallingEdgeDeltaTG2 = Typ;
    FallingEdgeDeltaTG4 = Typ;
    BooleanC = Meas;
    ResetToZeroBool = Typ;
    BooleanD = Meas;
    TRNG_Thread = Typ;
    TestNumberTRNG = Typ;
    RowComment9 = Typ;
    BooleanE = Meas;
    ResetToZeroBoolTRNG = Typ;
    BooleanF = Meas;
    ResultsArray6 = Meas;
    ResultsArray7 = Meas;
    ResultsArray8 = Meas;
    ResultsArray9 = Meas;
    ResultsArray10 = Meas;
    ResultsArray11 = Meas;
    LH_StrobeEvent = Typ;
    TG1_DriveEvent = Typ;
    TG2_DriveEvent = Typ;
    TG3_DriveEvent = Typ;
    TG4_DriveEvent = Typ;
    lh_StrobeEvent = Typ;
    LineLengthCorrectionArray = Typ;
    ResultsArray12 = Meas;
    DataBaseIndex = Typ;
    Per1_String = Meas;
    Per2_String = Meas;
    Per3_String = Meas;
    Per4_String = Meas;
    Per5_String = Meas;
    Per6_String = Meas;
    InsideLoopString = Meas;
    Per_String = Meas;
    ResultsArray13 = Meas;
    ResultsArray14 = Meas;
    ResultsArray15 = Meas;
    ResultsArray16 = Meas;
    ResultsArray17 = Meas;
    ResultsArray18 = Meas;
    RowComment10 = Typ;
    ResultsArray0 = Meas;
    SpcNumBins = Typ;
    SpcBinValue = Typ;
    SpcMinValue = Typ;
    SpcMaxValue = Typ;
    SpcPercentIncr = Typ;
    SpcBinIncr = Typ;
    SpcUSL = Typ;
    SpcLSL = Typ;
    ResultsArray19 = Meas;
    ResultsArray20 = Meas;
    LH_StrobeEvent2 = Typ;
    NumTestPins = Typ;
    ArrayIndexNumTestPins = Typ;
    RowResultsValid = Meas;
    NumSteps = Typ;
    SpecNameLH_StrobeEvent = Typ;
    SpecNameTG1_DriveEvent = Typ;
    SpecNameTG2_DriveEvent = Typ;
    SpecNameTG3_DriveEvent = Typ;
    SpecNameTG4_DriveEvent = Typ;
    DebugLevel = Typ;
    MeanResults13 = Typ;
    MeanResults14 = Typ;
    MeanResults15 = Typ;
    MeanResults16 = Typ;
    SitesActiveString = Meas;
    SitesMergedArray1 = Meas;
    SitesMergedArray2 = Meas;
    SitesMergedArray3 = Meas;
    SitesMergedArray4 = Meas;
    OverAllMax = Meas;
    NumberSitesActive = Typ;
    TotalPossibleFailCount = Typ;
    TargetFailCount = Typ;
    FailCountTolerance = Typ;
    MaxRes = Typ;
    SitesMergedArray5 = Meas;
    SitesMergedArray6 = Meas;
    SitesMergedArray7 = Meas;
    SitesMergedArray8 = Meas;
    SitesMergedArray9 = Meas;
    SitesMergedArray10 = Meas;
    SitesMergedArray11 = Meas;
    SitesMergedArray12 = Meas;
    MinValueOffset = Min;
    MaxValueOffset = Min;
}
__ApplicationLibrary CommonStatisticsLibrary {
   __LibraryPath = "../Libraries/AppsLib";
   __BuildPath = "../Libraries/AppsLib";
   __LibraryType = __Debug;
   __Source = "../Libraries/AppsLib/CommonStatistics.cpp";
   __IncludePath = "./lib/AppsLib";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/include";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/methods/LTXCCoreMethods";
   __IncludePath = "/usr/include";
   __Include = "CommonStatistics.h";
   __CompilerFlags = "-g";
   __DependsOnLibrary = "libLTXCCoreMethods.un.so";
}
__ApplicationLibrary AUT_Library {
   __LibraryPath = "../Libraries/AppsLib";
   __BuildPath = "../Libraries/AppsLib";
   __LibraryType = __Debug;
   __Source = "../Libraries/AppsLib/mySearchRoutines.cpp";
   __Source = "../Libraries/AppsLib/AUTCommonLibrary.cpp";
   __Source = "../Libraries/AppsLib/AppsMath.cpp";
   __Source = "../Libraries/AppsLib/file_functions.cpp";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/methods/LTXCCoreMethods";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/include";
   __CompilerFlags = "-g";
}
__ApplicationLibrary AppSpecific {
   __LibraryPath = "../Libraries/AppsLib";
   __BuildPath = "../Libraries/AppsLib";
   __LibraryType = __Debug;
   __Source = "../Libraries/AppsLib/tester_spc_specific.cpp";
   __DependsOnLibrary = AUT_Library;
}
__ApplicationLibrary MyOutputSearchLib {
   __LibraryPath = "../Libraries/AppsLib";
   __BuildPath = "../Libraries/AppsLib";
   __LibraryType = __Debug;
   __Source = "../Libraries/AppsLib/myOutputSearchTest.cpp";
   __IncludePath = "../Libraries/AppsLib";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/methods/LTXCCoreMethods";
   __IncludePath = "$CUSTOMER_DIR/unison/ltx/include";
   __CompilerFlags = "-g";
   __DependsOnLibrary = "libLTXCCoreMethods.un.so";
}
__WaveformTable SanityCheckWF {
    __Period "if(Per>15ns,Per,20ns)";
    __Cell "AllPins" o DoNothing {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { }
        }
    }
    __Cell "AllPins" y Simple_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 0/1 DriveTG1 {
        __Data 6/7;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveData @ "TG1_DriveEvent"; }
        }
    }
    __Cell "AllPins" 2/3 DriveTG2 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "TG2_DriveEvent/4+T1"; __DriveData @ "TG2_DriveEvent"; }
        }
    }
    __Cell "AllPins" 4/5 DriveTG3 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOn @ "Tzero"; __DriveLow @ "TG3_DriveEvent/4+T1"; __DriveData @ "TG3_DriveEvent"; }
        }
    }
    __Cell "AllPins" 6 DriveTG4_Lo {
        __Data 6;
        __Drive {
            __EntryState __DriveOff;
            __Waveform { __DriveOn @ "TG4_DriveEvent/4+T1"; __DriveData @ "TG4_DriveEvent"; }
        }
    }
    __Cell "AllPins" 7 DriveTG4_Hi {
        __Data 6;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveDataNot @ "TG4_DriveEvent"; }
        }
    }
    __Cell "AllPins" x OFF_0nS {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
    }
    __Cell "AllPins" L/H Stb_LH_TG1 {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ "LH_StrobeEvent"; }
        }
    }
    __Cell "AllPins" z/Z Stb_Off {
        __Data 4/5;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareFloat @ Simple_LOWIFZERO.D1 -> HalfPer + "LineLength+WireLength"; }
        }
    }
    __Cell "AllPins" l/h Stb_lh_TG2 {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ Simple_LOWIFZERO.D1 -> HalfPer + "(Per/8+WireLength+LineLength)/2"; }
        }
    }
}
__PatternSequence SanityCheckPatSeq {
    __Thread[0] = TG1_CompareLeftDriveRight_TH;
    __Thread[1] = TG2_CompareLeftDriveRight_TH;
    __Thread[2] = TG3_CompareLeftDriveRight_TH;
    __Thread[3] = TG4_CompareLeftDriveRight_TH;
    __Thread[4] = TG1_CompareRightDriveLeft_TH;
    __Thread[5] = TG2_CompareRightDriveLeft_TH;
    __Thread[6] = TG3_CompareRightDriveLeft_TH;
    __Thread[7] = TG4_CompareRightDriveLeft_TH;
    __Thread[8] = TG1_CompareLeftDriveRightPureClock_TH;
    __Thread[9] = TG1_CompareRightDriveLeftPureClock_TH;
    __Thread[10] = TG2_CompareLeftDriveRightPureClock_TH;
    __Thread[11] = TG2_CompareRightDriveLeftPureClock_TH;
    __Thread[12] = TG3_CompareLeftDriveRightPureClock_TH;
    __Thread[13] = TG3_CompareRightDriveLeftPureClock_TH;
    __Thread[14] = TG4_CompareLeftDriveRightPureClock_TH;
    __Thread[15] = TG4_CompareRightDriveLeftPureClock_TH;
    __Zipper = __Zipper {
        __Row { SimplePG, TS0 = { SanityCheckWF } }
    }
    __PinModes {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Normal"; __Type = Drv:; }
            __Term = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
    }
}
__SubFlow TRNG_SubFlow {
    __TestGroup TRNG_DriveRight_Test {
        __XCoord = (267,73);
        __Port[0] {
            __PortPosition = 104;
        }
        __InputPosition = 183;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.TRNG_Right"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "TestNumberTRNG.Typ.TRNG_Right";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = TrngTg1PatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanF -> BooleanF"; }
            __Block[0] = {
                __Title = Debug_TRNG_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "LTXCapps::ConnectedToTester() AND FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TRNG_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&LineLengthMargin"; }
                }
            }
            __Block[1] = {
                __Title = TRNG_BinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_LineLength_Axis_Search"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray11{if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray12,#->ResultsArray11)}"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[2] = {
                __Title = DebugPrintOutTraceLengths;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXCapps::PrintPinsAndValues;
                    Pins = __Expression { __String = "PinsToTest"; }
                    FloatArray = __Expression { __String = "ResultsArray11"; }
                }
            }
            __Block[3] = {
                __Title = TRNG_LinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = TRNG_CoarseBinaryFineLinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = TRNG_CoarseLinearFineLinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = TRNG_LinearFailToPassSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "5"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = RunningAnalysis;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBoolTRNG"; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_BinarySearch.Enable AND .TRNG_BinarySearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment5"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray11-fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right)"; }
                            RowMean = __Expression { __String = "#->ResultsArray6[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray6[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray6[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray6[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray6[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_LinearSearch.Enable AND .TRNG_LinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment6"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray7[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray7[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray7[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray7[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray7[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_CoarseBinaryFineLinearSearch.Enable AND .TRNG_CoarseBinaryFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment7"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray8[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray8[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray8[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray8[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray8[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_CoarseLinearFineLinearSearch.Enable AND .TRNG_CoarseLinearFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment8"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray9[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray9[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray9[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray9[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray9[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_LinearFailToPassSearch.Enable AND .TRNG_LinearFailToPassSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment9"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray10[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray10[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray10[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray10[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray10[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = PrintToLogFile;
                __EnableExpression = __Expression { __String = ".RunningAnalysis.Enable"; }
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_BinarySearch.Enable AND .TRNG_BinarySearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment5"; }
                            Mean = __Expression { __String = "ResultsArray6[0]"; }
                            Min = __Expression { __String = "ResultsArray6[1]"; }
                            Max = __Expression { __String = "ResultsArray6[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray6[3]"; }
                            Cpk = __Expression { __String = "ResultsArray6[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_LinearSearch.Enable AND .TRNG_LinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment6"; }
                            Mean = __Expression { __String = "ResultsArray7[0]"; }
                            Min = __Expression { __String = "ResultsArray7[1]"; }
                            Max = __Expression { __String = "ResultsArray7[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray7[3]"; }
                            Cpk = __Expression { __String = "ResultsArray7[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_CoarseBinaryFineLinearSearch.Enable AND .TRNG_CoarseBinaryFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment7"; }
                            Mean = __Expression { __String = "ResultsArray8[0]"; }
                            Min = __Expression { __String = "ResultsArray8[1]"; }
                            Max = __Expression { __String = "ResultsArray8[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray8[3]"; }
                            Cpk = __Expression { __String = "ResultsArray8[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_CoarseLinearFineLinearSearch.Enable AND .TRNG_CoarseLinearFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment8"; }
                            Mean = __Expression { __String = "ResultsArray9[0]"; }
                            Min = __Expression { __String = "ResultsArray9[1]"; }
                            Max = __Expression { __String = "ResultsArray9[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray9[3]"; }
                            Cpk = __Expression { __String = "ResultsArray9[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_LinearFailToPassSearch.Enable AND .TRNG_LinearFailToPassSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment9"; }
                            Mean = __Expression { __String = "ResultsArray10[0]"; }
                            Min = __Expression { __String = "ResultsArray10[1]"; }
                            Max = __Expression { __String = "ResultsArray10[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray10[3]"; }
                            Cpk = __Expression { __String = "ResultsArray10[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "FALSE"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment6.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[9] = {
                __Title = PrintMiscInfoAndBlanks_1;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'Expected drive data edge to strobe edge delta value : '"; }
                            Variable = __Expression { __String = "fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right)"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Delta between Expected and Mean of Measured LineLength: '"; }
                            Variable = __Expression { __String = "fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right)-mean(ResultsArray11)"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup SetBooleanF_True {
        __XCoord = (76,280);
        __Port[0] {
            __PortPosition = 105;
        }
        __InputPosition = 0;
        __TestID = "10000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "TRUE->BooleanF"; }
        }
    }
    __TestGroup PortAction_TRNG_Test {
        __XCoord = (797,72);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 299;
        __TestID = "15000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "BooleanF"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "GetCounter(1)"; }
            __PortAction[1] = __Expression { __String = "IncCounter(9)"; }
        }
    }
    __Node FlowNode_109 {
        __XCoord = (895,210);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node Fail_108 {
        __XCoord = (743,218);
        __InputPosition = 2;
        __TestID = "";
        __Exec = Fail;
    }
    __TestGroup TRNG_DriveLeft_Test {
        __XCoord = (610,75);
        __Port[0] {
            __PortPosition = 104;
        }
        __InputPosition = 301;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.TRNG_Left"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "TestNumberTRNG.Typ.TRNG_Left";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = TrngTg1PatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanF -> BooleanF"; }
            __Block[0] = {
                __Title = Debug_TRNG_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND LTXCapps::ConnectedToTester()"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TRNG_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[1] = {
                __Title = TRNG_BinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_LineLength_Axis_Search"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray12{if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray12,#->ResultsArray11)}"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[2] = {
                __Title = TRNG_LinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[3] = {
                __Title = TRNG_CoarseBinaryFineLinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_BINARY_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = TRNG_CoarseLinearFineLinearSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = TRNG_LinearFailToPassSearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "5"; }
                    SearchAxis = __Expression { __String = ".TRNG_BinarySearch.SearchAxis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS"; }
                    SearchPattern = __Expression { __String = "TRNG_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = RunningAnalysis;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBoolTRNG"; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_BinarySearch.Enable AND .TRNG_BinarySearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment5"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray12-fabs(TG1_DriveEvent.Typ.TRNG_Left - LH_StrobeEvent.Typ.TRNG_Left){+(RisingEdgeDeltaTG1*0-LH_StrobeEvent*0-LineLength)}"; }
                            RowMean = __Expression { __String = "#->ResultsArray6[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray6[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray6[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray6[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray6[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_LinearSearch.Enable AND .TRNG_LinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment6"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray7[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray7[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray7[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray7[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray7[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_CoarseBinaryFineLinearSearch.Enable AND .TRNG_CoarseBinaryFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment7"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray8[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray8[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray8[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray8[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray8[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_CoarseLinearFineLinearSearch.Enable AND .TRNG_CoarseLinearFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment8"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray9[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray9[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray9[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray9[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray9[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = ".TRNG_LinearFailToPassSearch.Enable AND .TRNG_LinearFailToPassSearch.Result = TM_RESULT:TM_PASS"; }
                            RowComment = __Expression { __String = "RowComment9"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16+RisingEdgeDeltaTG1"; }
                            RowMean = __Expression { __String = "#->ResultsArray10[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray10[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray10[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray10[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray10[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[7] = {
                __Title = PrintToLogFile;
                __EnableExpression = __Expression { __String = ".RunningAnalysis.Enable"; }
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_BinarySearch.Enable AND .TRNG_BinarySearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment5"; }
                            Mean = __Expression { __String = "ResultsArray6[0]"; }
                            Min = __Expression { __String = "ResultsArray6[1]"; }
                            Max = __Expression { __String = "ResultsArray6[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray6[3]"; }
                            Cpk = __Expression { __String = "ResultsArray6[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_LinearSearch.Enable AND .TRNG_LinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment6"; }
                            Mean = __Expression { __String = "ResultsArray7[0]"; }
                            Min = __Expression { __String = "ResultsArray7[1]"; }
                            Max = __Expression { __String = "ResultsArray7[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray7[3]"; }
                            Cpk = __Expression { __String = "ResultsArray7[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_CoarseBinaryFineLinearSearch.Enable AND .TRNG_CoarseBinaryFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment7"; }
                            Mean = __Expression { __String = "ResultsArray8[0]"; }
                            Min = __Expression { __String = "ResultsArray8[1]"; }
                            Max = __Expression { __String = "ResultsArray8[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray8[3]"; }
                            Cpk = __Expression { __String = "ResultsArray8[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_CoarseLinearFineLinearSearch.Enable AND .TRNG_CoarseLinearFineLinearSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment8"; }
                            Mean = __Expression { __String = "ResultsArray9[0]"; }
                            Min = __Expression { __String = "ResultsArray9[1]"; }
                            Max = __Expression { __String = "ResultsArray9[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray9[3]"; }
                            Cpk = __Expression { __String = "ResultsArray9[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = ".TRNG_LinearFailToPassSearch.Enable AND .TRNG_LinearFailToPassSearch.Result = TM_RESULT:TM_PASS"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment9"; }
                            Mean = __Expression { __String = "ResultsArray10[0]"; }
                            Min = __Expression { __String = "ResultsArray10[1]"; }
                            Max = __Expression { __String = "ResultsArray10[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray10[3]"; }
                            Cpk = __Expression { __String = "ResultsArray10[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "FALSE"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment6.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = PrintMiscInfoAndBlanks_1_1;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'Expected drive data edge to strobe edge delta value : '"; }
                            Variable = __Expression { __String = "fabs(TG1_DriveEvent - LH_StrobeEvent)"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Delta between Expected and Mean of Measured LineLength: '"; }
                            Variable = __Expression { __String = "fabs(TG1_DriveEvent.Typ.TRNG_Right - LH_StrobeEvent.Typ.TRNG_Right)-mean(ResultsArray12)"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
        }
    }
    __Node FlowNode_128 {
        __XCoord = (236,229);
        __Port[0] {
            __PortPosition = 101;
        }
        __Port[1] {
            __PortPosition = 345;
        }
        __InputPosition = 284;
        __TestID = "";
        __PortSelect = "EnableDriveRight";
    }
    __Node FlowNode_129 {
        __XCoord = (471,224);
        __Port[0] {
            __PortPosition = 100;
        }
        __Port[1] {
            __PortPosition = 4;
        }
        __InputPosition = 291;
        __TestID = "";
        __PortSelect = "EnableDriveLeft AND BooleanF";
    }
    __StartNode = SetBooleanF_True;
    __PortConnections {
        TRNG_DriveRight_Test __Port[0] = FlowNode_129;
        SetBooleanF_True __Port[0] = FlowNode_128;
        PortAction_TRNG_Test __Port[0] = FlowNode_109;
        PortAction_TRNG_Test __Port[1] = Fail_108;
        TRNG_DriveLeft_Test __Port[0] = PortAction_TRNG_Test;
        FlowNode_128 __Port[0] = FlowNode_129;
        FlowNode_128 __Port[1] = FlowNode_129;
        FlowNode_129 __Port[0] = PortAction_TRNG_Test;
        FlowNode_129 __Port[1] = PortAction_TRNG_Test;
    }
    __Background {
        __String = "BooleanF tracks TRNG_Test Result";
        __Data = (0,0,19,367,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "DriveRightCompareLeft";
        __Data = (0,0,234,43,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "DriveLeftCompareRight";
        __Data = (0,0,564,49,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
__Thread TRNG_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __Pattern = TRNG_CompareLeftDriveRight;
    }
}
__Thread TRNG_8K_CompareLeftDriveRight_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "TRNG_CompareLeftDriveRight.TRNG_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "TRNG_CompareLeftDriveRight.TRNG_8K_Stop"; }
    }
}
__Thread TRNG_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:EnterExit"; }
        __Pattern = TRNG_CompareRightDriveLeft;
    }
}
__Thread TRNG_8K_CompareRightDriveLeft_TH {
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Enter"; }
        __PatternLabel = __Expression { __String = "TRNG_CompareRightDriveLeft.TRNG_Start"; }
    }
    __Row {
        __ThreadAction = __Expression { __String = "Seq:Exit"; }
        __PatternLabel = __Expression { __String = "TRNG_CompareRightDriveLeft.TRNG_8K_Stop"; }
    }
}
__Axis A_EdgeDelta_Axis_Search {
    __NumberSteps = __Expression { __String = "1024/2"; }
    __ParameterVariance {
        __Param LH_StrobeEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
    __ParameterVariance {
        __Param TG1_DriveEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToDrive"; }
    }
}
__Margin TG1_EdgeMargin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __True;
    __Row = A_EdgeDelta_Axis_Search;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min-T1*3"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param TG1_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min/2"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
}
__Plot TG1_EdgePlot {
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "10"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "10"; }
        __ParameterVariance {
            __Param TG1_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __TestSpace {
        __DataSpace {
        	__DataGen = __Expression { }
        }
    }
}
__Axis A_DriveEvent_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param LH_StrobeEvent;
        __Start = __Expression { __String = "7.4e-09s"; __Type = s; }
        __Stop = __Expression { __String = "1.14e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047"; }
    }
}
__Axis A_CompareEvent_Axis {
    __NumberSteps = __Expression { __String = "1024/2"; }
    __ParameterVariance {
        __Param TG1_DriveEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToDrive"; }
    }
}
__SubFlow MeasStrobeEdges_SubFlow {
    __TestGroup MeasStrobeEdges_114 {
        __XCoord = (339,260);
        __Port[0] {
            __PortPosition = 110;
        }
        __InputPosition = 357;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.CompareRight"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "TestNumberMeasDriveEdges.Typ.CompareRight";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = SimplePatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanA -> BooleanA"; }
                __GlobalResult = __Expression { __String = "if( if(Enable_TG1,RowResultsValid[0],TRUE) AND if(Enable_TG2,RowResultsValid[1],TRUE) AND  if(Enable_TG3,RowResultsValid[2],TRUE) AND  if(Enable_TG4,RowResultsValid[3],TRUE), TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Debug_TG1_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND LTXCapps::ConnectedToTester()"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG4_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&A_CompareEventViaDrivePins_Margin"; }
                }
            }
            __Block[1] = {
                __Title = All_4_TG_Events;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "NOT UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mFasterEdgeSearch;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SearchAlgorithm;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = SearchAxisName;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TestPinMeasurements;
                        __ArrayOf = SearchStatus;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePins_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + 3ns"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG2_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + 3ns"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG3_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + 3ns"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG4_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + 3ns"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - 3nS"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[2] = {
                __Title = DebugBinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mBinaryEdgeSearch;
                    DebugLevel = __Expression { __String = "DebugLevel"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SpecParameterName;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = TargetValue;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TargetFailCount;
                        __ArrayOf = MeasuredResults;
                        __ArrayOf = NumSearchSteps;
                        __ArrayOf = FinalFailCount;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SpecParameterName = __Expression { __String = "SpecNameTG1_DriveEvent"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG2_DriveEvent"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG3_DriveEvent"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG4_DriveEvent"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500,TargetFailCount,TargetFailCount.Max)"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                    FailCountTolerance = __Expression { __String = "FailCountTolerance"; }
                    MaxRes = __Expression { __String = "MaxRes"; }
                }
            }
            __Block[3] = {
                __Title = STROBE_PLACEMENT_FOR_TG1__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG1"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePins_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG1_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = STROBE_PLACEMENT_FOR_TG2__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG2"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG2_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG2_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = STROBE_PLACEMENT_FOR_TG3__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG3"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG3_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG3_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = STROBE_PLACEMENT_FOR_TG4__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG4"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG4_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG4_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = GetArraySliceResultFromPinsOfInterest;
                __EnableExpression = __Expression { __String = "TRUE AND FALSE"; }
                __TestMethod {
                    __Name = LTXCapps::mGetArraySlice;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __ArrayOf = StartIndex;
                        __ArrayOf = StopIndex;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG1__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG2__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG3__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG4__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = CheckThatResultsAreValid;
                __Value = __Expression { __String = "#->RowResultsValid"; __Mode = Output; }
                __TestMethod {
                    __Name = LTXCapps::mAllValuesValid;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = "ResultsArray13"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = "ResultsArray14"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = "ResultsArray15"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = "ResultsArray16"; }
                        }
                    }
                }
            }
            __Block[9] = {
                __Title = TG_StatsAnalysis;
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex.Max"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    USL = __Expression { __String = "1.5*TG1_DriveEvent"; }
                    LSL = __Expression { __String = "-1.5*TG1_DriveEvent"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 AND RowResultsValid[0]"; }
                            RowComment = __Expression { __String = "RowComment10"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13"; }
                            RowMean = __Expression { __String = "#->ResultsArray0[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray0[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray0[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray0[3]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[10] = {
                __Title = DebugPrintOutResults_1_1;
                __TestMethod {
                    __Name = LTXCapps::mPrintPinsAndValues;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = Pins;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[0] AND Enable_TG1 OR (DebugPrintPinInfo AND Enable_TG1)"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[1]  AND Enable_TG2 OR (DebugPrintPinInfo AND Enable_TG2)"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[2] AND Enable_TG3 OR (DebugPrintPinInfo AND Enable_TG3)"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[3] AND Enable_TG4 OR (DebugPrintPinInfo AND Enable_TG4)"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                        }
                    }
                }
            }
            __Block[11] = {
                __Title = RunningAnalysis;
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    HistogramArray = __Expression { __String = "if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray20,#->ResultsArray19)"; __Mode = Output; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray1[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray1[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray1[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray1[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray1[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray2[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray2[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray2[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray2[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray2[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray3[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray3[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray3[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray3[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray3[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray4[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray4[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray4[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray4[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray4[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[12] = {
                __Title = PrintToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1"; }
                            Mean = __Expression { __String = "ResultsArray1[0]"; }
                            Min = __Expression { __String = "ResultsArray1[1]"; }
                            Max = __Expression { __String = "ResultsArray1[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray1[3]"; }
                            Cpk = __Expression { __String = "ResultsArray1[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment2"; }
                            Mean = __Expression { __String = "ResultsArray2[0]"; }
                            Min = __Expression { __String = "ResultsArray2[1]"; }
                            Max = __Expression { __String = "ResultsArray2[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray2[3]"; }
                            Cpk = __Expression { __String = "ResultsArray2[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment3"; }
                            Mean = __Expression { __String = "ResultsArray3[0]"; }
                            Min = __Expression { __String = "ResultsArray3[1]"; }
                            Max = __Expression { __String = "ResultsArray3[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray3[3]"; }
                            Cpk = __Expression { __String = "ResultsArray3[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment4"; }
                            Mean = __Expression { __String = "ResultsArray4[0]"; }
                            Min = __Expression { __String = "ResultsArray4[1]"; }
                            Max = __Expression { __String = "ResultsArray4[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray4[3]"; }
                            Cpk = __Expression { __String = "ResultsArray4[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "((RowResultsValid[0] AND Enable_TG1) OR (RowResultsValid[1] AND Enable_TG2) OR (RowResultsValid[2] AND Enable_TG3) OR (RowResultsValid[3] AND Enable_TG4))"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[13] = {
                __Title = DumpPinDataToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mLogDataDump;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = Pins;
                        __ArrayOf = PreFix;
                        __ArrayOf = PostFix;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment1,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment2,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment3,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment4,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                        }
                    }
                }
            }
            __Block[14] = {
                __Title = PrintMiscTG1InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG1 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults13"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[15] = {
                __Title = PrintMiscTG2InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[1] AND Enable_TG2"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG2 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults14"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[16] = {
                __Title = PrintMiscTG3InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG3 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults15"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[17] = {
                __Title = PrintMiscTG4InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG4 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults16"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[18] = {
                __Title = PrintSpacer;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[19] = {
                __Title = ConsolidateTheData;
                __TestMethod {
                    __Name = LTXCapps::mConcatArrays;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SrcArray;
                        __ArrayOf = DestArray;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            SrcArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray7"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray7"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SrcArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray7"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray7"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SrcArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray7"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray7"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SrcArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray7"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray7"; __Mode = Output; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup SetBooleanA_115 {
        __XCoord = (80,77);
        __Port[0] {
            __PortPosition = 117;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "18000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "TRUE->BooleanA"; }
        }
    }
    __TestGroup PortAction_MeasDriveEdges_116 {
        __XCoord = (768,175);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 303;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "19000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "BooleanA"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "GetCounter(1)"; }
            __PortAction[1] = __Expression { __String = "IncCounter(9)"; }
        }
    }
    __TestGroup MeasStrobeEdges_117 {
        __XCoord = (551,259);
        __Port[0] {
            __PortPosition = 110;
        }
        __InputPosition = 358;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.CompareLeft"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "TestNumberMeasDriveEdges.Typ.CompareLeft";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = SimplePatSeq;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS AND BooleanA -> BooleanA"; }
                __GlobalResult = __Expression { __String = "if( if(Enable_TG1,RowResultsValid[0],TRUE) AND if(Enable_TG2,RowResultsValid[1],TRUE) AND  if(Enable_TG3,RowResultsValid[2],TRUE) AND  if(Enable_TG4,RowResultsValid[3],TRUE), TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Debug_TG1_FuncPat;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND LTXCapps::ConnectedToTester()"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG4_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&A_CompareEventViaDrivePins_Margin"; }
                }
            }
            __Block[1] = {
                __Title = All_4_TG_Events;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "NOT UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mFasterEdgeSearch;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SearchAlgorithm;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = SearchAxisName;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TestPinMeasurements;
                        __ArrayOf = SearchStatus;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePins_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + if(DibPartNumber=1500 OR DibPartNumber=1491,1ns,3ns)"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,4ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG2_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + if(DibPartNumber=1500 OR DibPartNumber=1491,1ns,3ns)"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,4ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG3_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + if(DibPartNumber=1500 OR DibPartNumber=1491,1ns,3ns)"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,4ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            SearchAxisName = __Expression { __String = "'A_CompareEventViaDrivePinsTG4_Axis'"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent + if(DibPartNumber=1500 OR DibPartNumber=1491,1ns,3ns)"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent - if(DibPartNumber=1491 OR DibPartNumber=1500,3nS,4ns)"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TestPinMeasurements = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[2] = {
                __Title = DebugBinarySearch;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "UseDebugSearch"; }
                __TestMethod {
                    __Name = LTXCapps::mBinaryEdgeSearch;
                    DebugLevel = __Expression { __String = "DebugLevel"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SpecParameterName;
                        __ArrayOf = PatternName;
                        __ArrayOf = DrivePins;
                        __ArrayOf = TestPins;
                        __ArrayOf = TargetValue;
                        __ArrayOf = MinValue;
                        __ArrayOf = MaxValue;
                        __ArrayOf = NumSteps;
                        __ArrayOf = TargetFailCount;
                        __ArrayOf = MeasuredResults;
                        __ArrayOf = NumSearchSteps;
                        __ArrayOf = FinalFailCount;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            SpecParameterName = __Expression { __String = "SpecNameTG1_DriveEvent"; }
                            PatternName = __Expression { __String = "TG1_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG2_DriveEvent"; }
                            PatternName = __Expression { __String = "TG2_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG3_DriveEvent"; }
                            PatternName = __Expression { __String = "TG3_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "TargetFailCount"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SpecParameterName = __Expression { __String = "SpecNameTG4_DriveEvent"; }
                            PatternName = __Expression { __String = "TG4_Thread"; }
                            DrivePins = __Expression { __String = "PinsToDrive"; }
                            TestPins = __Expression { __String = "PinsToTest"; }
                            TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                            MinValue = __Expression { __String = "LH_StrobeEvent - MinValueOffset"; }
                            MaxValue = __Expression { __String = "LH_StrobeEvent + MaxValueOffset"; }
                            NumSteps = __Expression { __String = "NumSteps"; }
                            TargetFailCount = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500,TargetFailCount,TargetFailCount.Max)"; }
                            MeasuredResults = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                    FailCountTolerance = __Expression { __String = "FailCountTolerance"; }
                    MaxRes = __Expression { __String = "MaxRes"; }
                }
            }
            __Block[3] = {
                __Title = STROBE_PLACEMENT_FOR_TG1__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG1"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "1"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePins_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG1_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[4] = {
                __Title = STROBE_PLACEMENT_FOR_TG2__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG2"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "2"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG2_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG2_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[5] = {
                __Title = STROBE_PLACEMENT_FOR_TG3__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG3"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "3"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG3_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG3_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = STROBE_PLACEMENT_FOR_TG4__DRIVE;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE AND Enable_TG4"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::myOutputSearchTest;
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "4"; }
                    SearchAxis = __Expression { __String = "&A_CompareEventViaDrivePinsTG4_Axis"; }
                    SearchAlgorithm = __Expression { __String = "DIGITAL_SEARCH_ALGORITHM:DIGITAL_SEARCH_LINEAR_LINEAR"; }
                    SearchPattern = __Expression { __String = "TG4_Thread"; }
                    TestPerPin = __Expression { __String = "TRUE"; }
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    OutputRunTimeErrors = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    PerPinMeasurements = __Expression { __String = "#"; __Mode = Output; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = GetArraySliceResultFromPinsOfInterest;
                __EnableExpression = __Expression { __String = "TRUE AND FALSE"; }
                __TestMethod {
                    __Name = LTXCapps::mGetArraySlice;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __ArrayOf = StartIndex;
                        __ArrayOf = StopIndex;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG1__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray13"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG2__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray14"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG3__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray15"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = ".STROBE_PLACEMENT_FOR_TG4__DRIVE.PerPinMeasurements"; }
                            StartIndex = __Expression { __String = "0"; }
                            StopIndex = __Expression { __String = "ArrayIndexNumTestPins"; }
                            OutputArray = __Expression { __String = "#->ResultsArray16"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = CheckThatResultsAreValid;
                __Value = __Expression { __String = "#->RowResultsValid"; __Mode = Output; }
                __TestMethod {
                    __Name = LTXCapps::mAllValuesValid;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 "; }
                            InputArray = __Expression { __String = "ResultsArray13"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            InputArray = __Expression { __String = "ResultsArray14"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            InputArray = __Expression { __String = "ResultsArray15"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            InputArray = __Expression { __String = "ResultsArray16"; }
                        }
                    }
                }
            }
            __Block[9] = {
                __Title = TG_StatsAnalysis;
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex.Max"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    USL = __Expression { __String = "1.5*TG1_DriveEvent"; }
                    LSL = __Expression { __String = "-1.5*TG1_DriveEvent"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1 AND RowResultsValid[0]"; }
                            RowComment = __Expression { __String = "RowComment10"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13"; }
                            RowMean = __Expression { __String = "#->ResultsArray0[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray0[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray0[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray0[3]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[10] = {
                __Title = DebugPrintOutResults_1_1;
                __TestMethod {
                    __Name = LTXCapps::mPrintPinsAndValues;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = Pins;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[0] AND Enable_TG1 OR (DebugPrintPinInfo AND Enable_TG1)"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[1]  AND Enable_TG2 OR (DebugPrintPinInfo AND Enable_TG2)"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[2] AND Enable_TG3 OR (DebugPrintPinInfo AND Enable_TG3)"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "NOT RowResultsValid[3] AND Enable_TG4 OR (DebugPrintPinInfo AND Enable_TG4)"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            FloatArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                        }
                    }
                }
            }
            __Block[11] = {
                __Title = RunningAnalysis;
                __TestMethod {
                    __Name = LTXCapps::SpcAnalysis;
                    DataBaseIndex = __Expression { __String = "DataBaseIndex"; }
                    ResetToZero = __Expression { __String = "ResetToZeroBool"; }
                    HistogramArray = __Expression { __String = "if(LTXCapps::FindString(TRNG_Thread,'CompareRight')>0,#->ResultsArray20,#->ResultsArray19)"; __Mode = Output; }
                    USL = __Expression { __String = "SpcUSL"; }
                    LSL = __Expression { __String = "SpcLSL"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = RowComment;
                        __ArrayOf = MeasuredResultsArray;
                        __ArrayOf = RowMean;
                        __ArrayOf = RowMin;
                        __ArrayOf = RowMax;
                        __ArrayOf = RowStandardDeviation;
                        __ArrayOf = RowSpread;
                        __ArrayOf = RowCpk;
                        __ArrayOf = RowCount;
                        __ArrayOf = RowHistogramArray;
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            RowComment = __Expression { __String = "RowComment1"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                            RowMean = __Expression { __String = "#->ResultsArray1[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray1[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray1[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray1[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray1[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            RowComment = __Expression { __String = "RowComment2"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray2[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray2[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray2[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray2[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray2[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            RowComment = __Expression { __String = "RowComment3"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray3[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray3[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray3[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray3[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray3[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            RowComment = __Expression { __String = "RowComment4"; }
                            MeasuredResultsArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                            RowMean = __Expression { __String = "#->ResultsArray4[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray4[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray4[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray4[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray4[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[12] = {
                __Title = PrintToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintData;
                    __ArrayOfGroup {
                        __ArrayOf = EnableRow;
                        __ArrayOf = DataLog;
                        __ArrayOf = Comment;
                        __ArrayOf = Mean;
                        __ArrayOf = Min;
                        __ArrayOf = Max;
                        __ArrayOf = StandardDeviation;
                        __ArrayOf = Cpk;
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1"; }
                            Mean = __Expression { __String = "ResultsArray1[0]"; }
                            Min = __Expression { __String = "ResultsArray1[1]"; }
                            Max = __Expression { __String = "ResultsArray1[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray1[3]"; }
                            Cpk = __Expression { __String = "ResultsArray1[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[1]  AND Enable_TG2"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment2"; }
                            Mean = __Expression { __String = "ResultsArray2[0]"; }
                            Min = __Expression { __String = "ResultsArray2[1]"; }
                            Max = __Expression { __String = "ResultsArray2[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray2[3]"; }
                            Cpk = __Expression { __String = "ResultsArray2[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment3"; }
                            Mean = __Expression { __String = "ResultsArray3[0]"; }
                            Min = __Expression { __String = "ResultsArray3[1]"; }
                            Max = __Expression { __String = "ResultsArray3[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray3[3]"; }
                            Cpk = __Expression { __String = "ResultsArray3[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment4"; }
                            Mean = __Expression { __String = "ResultsArray4[0]"; }
                            Min = __Expression { __String = "ResultsArray4[1]"; }
                            Max = __Expression { __String = "ResultsArray4[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray4[3]"; }
                            Cpk = __Expression { __String = "ResultsArray4[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "((RowResultsValid[0] AND Enable_TG1) OR (RowResultsValid[1] AND Enable_TG2) OR (RowResultsValid[2] AND Enable_TG3) OR (RowResultsValid[3] AND Enable_TG4))"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "RowComment1.Min"; }
                            Mean = __Expression { __String = ".RunningAnalysis.Mean"; }
                            Min = __Expression { __String = ".RunningAnalysis.Min"; }
                            Max = __Expression { __String = ".RunningAnalysis.Max"; }
                            StandardDeviation = __Expression { __String = ".RunningAnalysis.StandardDeviation"; }
                            Cpk = __Expression { __String = ".RunningAnalysis.Cpk"; }
                        }
                    }
                }
            }
            __Block[13] = {
                __Title = DumpPinDataToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mLogDataDump;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = Pins;
                        __ArrayOf = PreFix;
                        __ArrayOf = PostFix;
                        __ArrayOf = FloatArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment1,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment2,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment3,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            Pins = __Expression { __String = "PinsToTest"; }
                            PreFix = __Expression { __String = "strcat(RowComment4,': ')"; }
                            PostFix = __Expression { __String = "': '"; }
                            FloatArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                        }
                    }
                }
            }
            __Block[14] = {
                __Title = PrintMiscTG1InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[0] AND Enable_TG1"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG1 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults13"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[15] = {
                __Title = PrintMiscTG2InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[1] AND Enable_TG2"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG2 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults14"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[16] = {
                __Title = PrintMiscTG3InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[2] AND Enable_TG3"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG3 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults15"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[17] = {
                __Title = PrintMiscTG4InfoAndBlanks;
                __EnableExpression = __Expression { __String = "RowResultsValid[3] AND Enable_TG4"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'TG4 Expected strobe edge placement value : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Strobe Placement Delta, (Expected - MeasuredMean) : '"; }
                            Variable = __Expression { __String = "LH_StrobeEvent-MeanResults16"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[18] = {
                __Title = PrintSpacer;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "''"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'*********************---------------------------------------**************************--------------------------------'"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[19] = {
                __Title = ConsolidateTheData;
                __TestMethod {
                    __Name = LTXCapps::mConcatArrays;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = SrcArray;
                        __ArrayOf = DestArray;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG1"; }
                            SrcArray = __Expression { __String = "ResultsArray13-(LH_StrobeEvent)"; }
                            DestArray = __Expression { __String = "SitesMergedArray8"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray8"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG2"; }
                            SrcArray = __Expression { __String = "ResultsArray14-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray8"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray8"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG3"; }
                            SrcArray = __Expression { __String = "ResultsArray15-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray8"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray8"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "Enable_TG4"; }
                            SrcArray = __Expression { __String = "ResultsArray16-LH_StrobeEvent"; }
                            DestArray = __Expression { __String = "SitesMergedArray8"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray8"; __Mode = Output; }
                        }
                    }
                }
            }
        }
    }
    __Node FlowNode_118 {
        __XCoord = (845,324);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node Fail_119 {
        __XCoord = (686,328);
        __InputPosition = 2;
        __TestID = "";
        __Exec = Fail;
    }
    __Node FlowNode_122 {
        __XCoord = (230,91);
        __Port[0] {
            __PortPosition = 107;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 293;
        __TestID = "";
        __PortSelect = "EnableDriveLeft";
    }
    __Node FlowNode_123 {
        __XCoord = (458,92);
        __Port[0] {
            __PortPosition = 109;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 291;
        __TestID = "";
        __PortSelect = "EnableDriveRight AND BooleanA";
    }
    __StartNode = SetBooleanA_115;
    __PortConnections {
        MeasStrobeEdges_114 __Port[0] = FlowNode_123;
        SetBooleanA_115 __Port[0] = FlowNode_122;
        PortAction_MeasDriveEdges_116 __Port[0] = FlowNode_118;
        PortAction_MeasDriveEdges_116 __Port[1] = Fail_119;
        MeasStrobeEdges_117 __Port[0] = PortAction_MeasDriveEdges_116;
        FlowNode_122 __Port[0] = FlowNode_123;
        FlowNode_122 __Port[1] = MeasStrobeEdges_114;
        FlowNode_123 __Port[0] = PortAction_MeasDriveEdges_116;
        FlowNode_123 __Port[1] = MeasStrobeEdges_117;
    }
    __Background {
        __String = "DriveRightCompareLeft";
        __Data = (0,0,495,349,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "BooleanA tracks MeasDriveEdges Result";
        __Data = (0,0,16,34,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "DriveLeftCompareRight";
        __Data = (0,0,283,348,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
__SubFlow EdgeSearch_SubFlow {
    __Node FlowNode_462 {
        __XCoord = (462,303);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __TestGroup Control1 {
        __XCoord = (402,169);
        __Port[0] {
            __PortPosition = 55;
        }
        __Port[1] {
            __PortPosition = 88;
        }
        __Port[2] {
            __PortPosition = 121;
        }
        __Port[3] {
            __PortPosition = 201;
        }
        __Port[4] {
            __PortPosition = 155;
        }
        __InputPosition = 182;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "13000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "GetCounter(1) < MaxEdgeSteps"; }
            __PortExpression[1] = __Expression { __String = "GetCounter(2)<MaxEdgeSteps"; }
            __PortExpression[2] = __Expression { __String = "GetCounter(0)<(MaxPeriodSteps-1)"; }
            __PortExpression[3] = __Expression { __String = "GetCounter(9)>0"; }
            __PortExpression[4] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "GetCounter(1)"; }
            __PortAction[1] = __Expression { __String = "GetCounter(2)"; }
            __PortAction[2] = __Expression { __String = "skip(IncCounter(0),SetCounter(1,0),SetCounter(2,0),SetCounter(3,0))"; }
            __PortAction[3] = __Expression { __String = "GetCounter(9)"; }
            __Block[0] = {
                __Title = ClosingComments;
                __EnableExpression = __Expression { __String = "NOT (GetCounter(1) < MaxEdgeSteps) AND NOT (GetCounter(2)<MaxEdgeSteps) AND NOT (GetCounter(0)<(MaxPeriodSteps-1)) AND NOT (GetCounter(9)>0)"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*---:  '"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'All done with this portion of the program, congratulations on the BIN1 :)'"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'  :---+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*'"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup Control2 {
        __XCoord = (402,375);
        __Port[0] {
            __PortPosition = 358;
        }
        __InputPosition = 79;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "14000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "skip(IncCounter(1),IncCounter(2))"; }
        }
    }
    __TestGroup DNormSelect {
        __XCoord = (730,173);
        __Port[0] {
            __PortPosition = 183;
        }
        __Port[1] {
            __PortPosition = 89;
        }
        __InputPosition = 271;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "20000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "EnableNormDrive"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup CNormSelect {
        __XCoord = (924,174);
        __Port[0] {
            __PortPosition = 181;
        }
        __Port[1] {
            __PortPosition = 195;
        }
        __InputPosition = 271;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "21000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "EnableNormCompare"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __Node MeasDriveEdges_SubFlow_467 {
        __XCoord = (795,316);
        __Port[0] {
            __PortPosition = 35;
        }
        __Port[1] {
            __PortPosition = 29;
        }
        __InputPosition = 0;
        __TestID = "";
        __Exec = MeasDriveEdges_SubFlow;
    }
    __Node TRNG_SubFlow_468 {
        __XCoord = (651,18);
        __Port[0] {
            __PortPosition = 86;
        }
        __InputPosition = 271;
        __TestID = "";
        __Exec = TRNG_SubFlow;
    }
    __TestGroup SetResetToZeroBooleanToFalse_Test {
        __XCoord = (736,428);
        __Port[0] {
            __PortPosition = 277;
        }
        __InputPosition = 101;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "22000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "FALSE->BooleanB->BooleanC->BooleanD->BooleanE"; }
        }
    }
    __Node MeasStrobeEdges_SubFlow_470 {
        __XCoord = (920,385);
        __Port[0] {
            __PortPosition = 303;
        }
        __InputPosition = 0;
        __TestID = "";
        __Exec = MeasStrobeEdges_SubFlow;
    }
    __TestGroup InformationDesk {
        __XCoord = (532,169);
        __Port[0] {
            __PortPosition = 97;
        }
        __InputPosition = 270;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "23000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = ParameterToString;
                __TestMethod {
                    __Name = LTXCapps::mFloatToString;
                    __ArrayOfGroup {
                        __ArrayOf = A_num;
                        __ArrayOf = Units;
                        __ArrayOf = OutString;
                        __Row  {
                            A_num = __Expression { __String = "Per"; }
                            Units = __Expression { __String = "'ns'"; }
                            OutString = __Expression { __String = "#->Per_String"; __Mode = Output; }
                        }
                        __Row  {
                            A_num = __Expression { __String = "GetCounter(1)+1"; }
                            OutString = __Expression { __String = "#->InsideLoopString"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[1] = {
                __Title = PrintPeriod;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'Digital Vector Rate Period: '"; }
                            Variable = __Expression { __String = "Per"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Inner Loop Count is '"; }
                            Variable = __Expression { __String = "GetCounter(1)+1"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Comment '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Site '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Mean '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Min '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Max '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'StdDev '"; }
                            Delimeter = __Expression { __String = "' : '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Cpk '"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
        }
    }
    __TestGroup SplitTheStreams {
        __XCoord = (107,180);
        __Port[0] {
            __PortPosition = 61;
        }
        __Port[1] {
            __PortPosition = 81;
        }
        __Port[2] {
            __PortPosition = 68;
        }
        __Port[3] {
            __PortPosition = 79;
        }
        __Port[4] {
            __PortPosition = 115;
        }
        __Port[5] {
            __PortPosition = 125;
        }
        __Port[6] {
            __PortPosition = 127;
        }
        __Port[7] {
            __PortPosition = 108;
        }
        __Port[8] {
            __PortPosition = 79;
        }
        __Port[9] {
            __PortPosition = 91;
        }
        __Port[10] {
            __PortPosition = 114;
        }
        __Port[11] {
            __PortPosition = 101;
        }
        __Port[12] {
            __PortPosition = 174;
        }
        __InputPosition = 258;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
            DutSpecificSpec = __Expression { __Type = INTEGER; }
        }
        __TestID = "24000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "Site(TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(1)"; }
            __PortExpression[1] = __Expression { __String = "Site(FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(2)"; }
            __PortExpression[2] = __Expression { __String = "Site(FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(3)"; }
            __PortExpression[3] = __Expression { __String = "Site(FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(4)"; }
            __PortExpression[4] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(5)"; }
            __PortExpression[5] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(6)"; }
            __PortExpression[6] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(7)"; }
            __PortExpression[7] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE,FALSE) AND SiteEnabled(8)"; }
            __PortExpression[8] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE,FALSE) AND SiteEnabled(9)"; }
            __PortExpression[9] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE,FALSE) AND SiteEnabled(10)"; }
            __PortExpression[10] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE,FALSE) AND SiteEnabled(11)"; }
            __PortExpression[11] = __Expression { __String = "Site(FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,FALSE,TRUE) AND SiteEnabled(12)"; }
            __PortExpression[12] = __Expression { __String = "TRUE"; }
        }
    }
    __Node FlowNode_473 {
        __XCoord = (282,350);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __TestGroup InitializeLoopStuff {
        __XCoord = (289,175);
        __Port[0] {
            __PortPosition = 174;
        }
        __InputPosition = 264;
        __TestID = "16000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "skip(TRUE->BooleanB->BooleanC->BooleanD->BooleanE->ResetToZeroBoolTRNG->ResetToZeroBool,SetCounter(0,0),SetCounter(1,0),SetCounter(2,0),SetCounter(3,0),SetCounter(6,0),SetCounter(7,0),SetCounter(8,0),SetCounter(9,0),Array(0s)->SitesMergedArray5->SitesMergedArray6->SitesMergedArray7->SitesMergedArray8)"; }
            __Block[0] = {
                __Title = NewSiteHeader;
                __TestMethod {
                    __Name = LTXCapps::mMyPrint;
                    __ArrayOfGroup {
                        __ArrayOf = A_String;
                        __ArrayOf = Variable;
                        __ArrayOf = Delimeter;
                        __ArrayOf = DoEndLine;
                        __ArrayOf = PrintBySite;
                        __Row  {
                            A_String = __Expression { __String = "'Reset Loop Counters for '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[1] = {
                __Title = PrintActiveSites_1_1;
                __TestMethod {
                    __Name = LTXCapps::PrintActiveSites;
                }
            }
        }
    }
    __StartNode = SplitTheStreams;
    __PortConnections {
        Control1 __Port[0] = InformationDesk;
        Control1 __Port[1] = InformationDesk;
        Control1 __Port[2] = InformationDesk;
        Control1 __Port[3] = FlowNode_473;
        Control1 __Port[4] = FlowNode_462;
        Control2 __Port[0] = Control1;
        DNormSelect __Port[0] = MeasDriveEdges_SubFlow_467;
        DNormSelect __Port[1] = CNormSelect;
        CNormSelect __Port[0] = MeasStrobeEdges_SubFlow_470;
        CNormSelect __Port[1] = SetResetToZeroBooleanToFalse_Test;
        MeasDriveEdges_SubFlow_467 __Port[0] = CNormSelect;
        TRNG_SubFlow_468 __Port[0] = DNormSelect;
        SetResetToZeroBooleanToFalse_Test __Port[0] = Control2;
        MeasStrobeEdges_SubFlow_470 __Port[0] = SetResetToZeroBooleanToFalse_Test;
        InformationDesk __Port[0] = TRNG_SubFlow_468;
        SplitTheStreams __Port[0] = InitializeLoopStuff;
        SplitTheStreams __Port[1] = InitializeLoopStuff;
        SplitTheStreams __Port[2] = InitializeLoopStuff;
        SplitTheStreams __Port[3] = InitializeLoopStuff;
        SplitTheStreams __Port[4] = InitializeLoopStuff;
        SplitTheStreams __Port[5] = InitializeLoopStuff;
        SplitTheStreams __Port[6] = InitializeLoopStuff;
        SplitTheStreams __Port[7] = InitializeLoopStuff;
        SplitTheStreams __Port[8] = InitializeLoopStuff;
        SplitTheStreams __Port[9] = InitializeLoopStuff;
        SplitTheStreams __Port[10] = InitializeLoopStuff;
        SplitTheStreams __Port[11] = InitializeLoopStuff;
        SplitTheStreams __Port[12] = FlowNode_473;
        InitializeLoopStuff __Port[0] = Control1;
    }
    __Background {
        __String = "Set ResetToZero boolean to False within loop";
        __Data = (0,0,629,532,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "LineLength Check";
        __Data = (0,0,626,3,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
__Axis BobAxis {
    __NumberSteps = __Expression { __String = "1024/2"; }
    __ParameterVariance {
        __Param LH_StrobeEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Max*0+Per/4*3"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
}
__Margin LineLengthMargin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __True;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LineLength;
            __Start = __Expression { __String = "RisingEdgeDelta.Min*0+Per/8"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max*0+Per/8*3"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LineLength;
            __Start = __Expression { __String = "RisingEdgeDelta.Min*0+Per/8"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max*0+Per/8*5"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
}
__Axis A_CompareAndDriveEventTG4_Axis {
    __NumberSteps = __Expression { __String = "1024/2"; }
    __ParameterVariance {
        __Param TG4_DriveEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Max*0+Per/16*if(Per<85ns,10,12)"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Min*0+Per/4"; __Type = s; }
        __PinGroup = __Expression { __String = "R0000+R0001+R0002+R0003"; }
    }
    __ParameterVariance {
        __Param LH_StrobeEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Min*0+Per/4"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Max*0+Per/8*if(Per<85ns,5,6)"; __Type = s; }
        __PinGroup = __Expression { __String = "PinsToTest"; }
    }
}
__Axis A_CompareEventViaDrivePinsTG2_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param TG2_DriveEvent;
        __Start = __Expression { __String = "9.475e-08s"; __Type = s; }
        __Stop = __Expression { __String = "9.075e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047 + R0000 + R0001 + R0002 + R0003 + R0004 + R0005 + R0006 + R0007 + R0008 + R0009 + R0010 + R0011 + R0012 + R0013 + R0014 + R0015 + R0016 + R0017 + R0018 + R0019 + R0020 + R0021 + R0022 + R0023 + R0024 + R0025 + R0026 + R0027 + R0028 + R0029 + R0030 + R0031 + R0032 + R0033 + R0034 + R0035 + R0036 + R0037 + R0038 + R0039 + R0040 + R0041 + R0042 + R0043 + R0044 + R0045 + R0046 + R0047"; }
    }
}
__Axis A_CompareEventViaDrivePinsTG3_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param TG3_DriveEvent;
        __Start = __Expression { __String = "9.475e-08s"; __Type = s; }
        __Stop = __Expression { __String = "9.075e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047 + R0000 + R0001 + R0002 + R0003 + R0004 + R0005 + R0006 + R0007 + R0008 + R0009 + R0010 + R0011 + R0012 + R0013 + R0014 + R0015 + R0016 + R0017 + R0018 + R0019 + R0020 + R0021 + R0022 + R0023 + R0024 + R0025 + R0026 + R0027 + R0028 + R0029 + R0030 + R0031 + R0032 + R0033 + R0034 + R0035 + R0036 + R0037 + R0038 + R0039 + R0040 + R0041 + R0042 + R0043 + R0044 + R0045 + R0046 + R0047"; }
    }
}
__Axis A_CompareEventViaDrivePinsTG4_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param TG4_DriveEvent;
        __Start = __Expression { __String = "9.475e-08s"; __Type = s; }
        __Stop = __Expression { __String = "9.075e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047 + R0000 + R0001 + R0002 + R0003 + R0004 + R0005 + R0006 + R0007 + R0008 + R0009 + R0010 + R0011 + R0012 + R0013 + R0014 + R0015 + R0016 + R0017 + R0018 + R0019 + R0020 + R0021 + R0022 + R0023 + R0024 + R0025 + R0026 + R0027 + R0028 + R0029 + R0030 + R0031 + R0032 + R0033 + R0034 + R0035 + R0036 + R0037 + R0038 + R0039 + R0040 + R0041 + R0042 + R0043 + R0044 + R0045 + R0046 + R0047"; }
    }
}
__Axis A_CompareEventViaDrivePins_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param TG1_DriveEvent;
        __Start = __Expression { __String = "9.475e-08s"; __Type = s; }
        __Stop = __Expression { __String = "9.075e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047 + R0000 + R0001 + R0002 + R0003 + R0004 + R0005 + R0006 + R0007 + R0008 + R0009 + R0010 + R0011 + R0012 + R0013 + R0014 + R0015 + R0016 + R0017 + R0018 + R0019 + R0020 + R0021 + R0022 + R0023 + R0024 + R0025 + R0026 + R0027 + R0028 + R0029 + R0030 + R0031 + R0032 + R0033 + R0034 + R0035 + R0036 + R0037 + R0038 + R0039 + R0040 + R0041 + R0042 + R0043 + R0044 + R0045 + R0046 + R0047"; }
    }
}
__Axis A_DriveEventTG4_Axis {
    __NumberSteps = __Expression { __String = "256"; }
    __ParameterVariance {
        __Param LH_StrobeEvent;
        __Start = __Expression { __String = "1.028e-08s"; __Type = s; }
        __Stop = __Expression { __String = "1.428e-08s"; __Type = s; }
        __PinGroup = __Expression { __String = "L0000 + L0001 + L0002 + L0003 + L0004 + L0005 + L0006 + L0007 + L0008 + L0009 + L0010 + L0011 + L0012 + L0013 + L0014 + L0015 + L0016 + L0017 + L0018 + L0019 + L0020 + L0021 + L0022 + L0023 + L0024 + L0025 + L0026 + L0027 + L0028 + L0029 + L0030 + L0031 + L0032 + L0033 + L0034 + L0035 + L0036 + L0037 + L0038 + L0039 + L0040 + L0041 + L0042 + L0043 + L0044 + L0045 + L0046 + L0047"; }
    }
}
__Axis A_Simple_Axis {
    __NumberSteps = __Expression { __String = "20"; }
    __ParameterVariance {
        __Param TG1_DriveEvent;
        __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
        __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
        __PinGroup = __Expression { __String = "R0000+R0001+R0002+R0003"; }
    }
}
__Bin Fail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Pass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__BinMap MyMap {
    __Bin Pass = 1;
    __Bin Fail = 2;
    __Bin BinThis = 8;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin BinThis {
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
/*
__ExternalRef {
  __Type = DynamicLink;
  __File = "DiagCalX.tmk";
  __Path = "$CUSTOMER_DIR/test_methods/DCV/";
  __Cache = DiagCalX.unso;
}

__ExternalRef {
  __Type = DynamicLink;
  __File = "LevelsDCV.tmk";
  __Path = "$CUSTOMER_DIR/test_methods/DCV/";
  __Cache = LevelsDCV.unso;
}

__ExternalRef {
  __Type = DynamicLink;
  __File = "DiagController.tmk";
  __Path = "$CUSTOMER_DIR/test_methods/DCV/";
  __Cache = DiagController.unso;
}

__ExternalRef {
  __Type = DynamicLink;
  __File = "DcvDlog.tmk";
  __Path = "$CUSTOMER_DIR/test_methods/DCV/";
  __Cache = DcvDlog.unso;
}
*/
__Levels EasyLev {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToDrive+PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOL"; }
    	Voh = __Expression { __String = "VOH"; }
    	Iol = __Expression { __String = "IOL"; }
    	Ioh = __Expression { __String = "IOH"; }
    	Vref = __Expression { __String = "VREF"; }
    	ClampLo = __Expression { __String = "VIL-300mV"; }
    	ClampHi = __Expression { __String = "VIH+300mV"; }
    }
}

__Levels Lev_1mA_Load {
	__FinderFilter = "";
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOL"; }
    	Voh = __Expression { __String = "VOH"; }
    	Iol = __Expression { __String = "1mA"; }
    	Ioh = __Expression { __String = "-1mA"; }
    	Vref = __Expression { __String = "0.75V"; }
    	ClampLo = __Expression { __String = "-2V"; }
    	ClampHi = __Expression { __String = "5V"; }
    }
}

__Levels Lev_20mA_Load {
	__FinderFilter = "";
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOL"; }
    	Voh = __Expression { __String = "VOH"; }
    	Iol = __Expression { __String = "20mA"; }
    	Ioh = __Expression { __String = "-20mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    	ClampLo = __Expression { __String = "-2V"; }
    	ClampHi = __Expression { __String = "5V"; }
    }
}

__Levels Lev_5mA_Loads {
	__FinderFilter = "";
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOL"; }
    	Voh = __Expression { __String = "VOH"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "-0mA"; }
    	Vref = __Expression { __String = "VREF"; }
    	ClampLo = __Expression { __String = "VIL-500mV"; }
    	ClampHi = __Expression { __String = "VIH+500mV"; }
    }
    __Column[1] {
    	__LevelsColumnType = __CalibrationType;
    	__Title = TitleLev1__evCal;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Cal_Vref_Vih = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vref_Vil = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vih_Vref = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vil_Vref = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vil_Vih = __Expression { __String = "VOH"; }
    	Cal_Vih_Vil = __Expression { __String = "VOL"; }
    }
}

__Levels Lev_Hold {
	__FinderFilter = "";
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOH"; }
    	Voh = __Expression { __String = "VOL"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "-0mA"; }
    	Vref = __Expression { __String = "VREF"; }
    	ClampLo = __Expression { __String = "VIL-500mV"; }
    	ClampHi = __Expression { __String = "VIH+500mV"; }
    }
    __Column[1] {
    	__LevelsColumnType = __CalibrationType;
    	__Title = TitleLev1__evCal;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Cal_Vref_Vih = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vref_Vil = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vih_Vref = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vil_Vref = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vil_Vih = __Expression { __String = "VOH"; }
    	Cal_Vih_Vil = __Expression { __String = "VOL"; }
    }
}

__Levels Lev_WinClose {
	__FinderFilter = "";
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = TitleLev1;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Vil = __Expression { __String = "VIL"; }
    	Vih = __Expression { __String = "VIH"; }
    	Vol = __Expression { __String = "VOH"; }
    	Voh = __Expression { __String = "VOL"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "-0mA"; }
    	Vref = __Expression { __String = "VREF"; }
    	ClampLo = __Expression { __String = "VIL-500mV"; }
    	ClampHi = __Expression { __String = "VIH+500mV"; }
    }
    __Column[1] {
    	__LevelsColumnType = __CalibrationType;
    	__Title = TitleLev1__evCal;
    	__Group = __Expression { __String = "PinsToTest"; }
    	Cal_Vref_Vih = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vref_Vil = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vih_Vref = __Expression { __String = "1.5V+.625V"; }
    	Cal_Vil_Vref = __Expression { __String = "1.5V-.625V"; }
    	Cal_Vil_Vih = __Expression { __String = "VOH"; }
    	Cal_Vih_Vil = __Expression { __String = "VOL"; }
    }
}
__FunctionCall TestPatternFunc {
    __WrapCells = __True;
    __Function = LTXCapps::TestPatternReturnAsBool;
    PatternName = __Expression { __String = "TG4_Thread"; }
    EnableDlog = __Expression { __String = "TRUE"; }
}
__Margin A_CompareEventViaDrivePins_Margin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __True;
    __Row = A_CompareEventViaDrivePins_Axis;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "128"; }
        __ParameterVariance {
            __Param TG4_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __Row = A_CompareAndDriveEventTG4_Axis;
}
__Margin A_DriveEvent_Margin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __True;
    __Row = A_DriveEvent_Axis;
}
__Margin TG3_EdgeMargin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __False;
    __Row = A_EdgeDelta_Axis_Search;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param TG3_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __Row = A_CompareEventViaDrivePins_Axis;
}
__Margin TG4_EdgeMargin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __False;
    __Row = A_EdgeDelta_Axis_Search;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param TG4_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
}
__Margin TG4_Margin {
    __Mode __Scan, __CallbackFunction, __Binary;
    __PinPriority = __True;
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Row =     __Axis  {
        __NumberSteps = __Expression { __String = "512"; }
        __ParameterVariance {
            __Param TG4_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __Row = BobAxis;
}
__PatternSequence TrngTg1PatSeq {
    __Thread[8] = TRNG_CompareLeftDriveRight_TH;
    __Thread[9] = TRNG_8K_CompareLeftDriveRight_TH;
    __Thread[10] = TRNG_CompareRightDriveLeft_TH;
    __Thread[11] = TRNG_8K_CompareRightDriveLeft_TH;
    __Zipper = __Zipper {
        __Row { SimplePG, TS0 = { TrngTg1WF } }
    }
    __PinModes {
        __Row {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Normal"; __Type = Drv:; }
            __Term = __Expression { __String = "Term:VTT"; __Type = Term:; }
        }
    }
}
__PinGroup EmptyPinGroup {
}
__PinGroup LP_FirstFour {
	__Group = __Expression { __String = "L0000+L0001+L0002+L0003"; }
}

__PinType null_pt {
    __Type = NullPin;
}
__Plot LineLength_Plot {
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "20"; }
        __ParameterVariance {
            __Param LineLength;
            __Start = __Expression { __String = "Per/8"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max*0+Per/8*3"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __TestSpace {
        __DataSpace {
        	__DataGen = __Expression { }
        }
    }
}
__Plot TG3_EdgePlot {
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "10"; }
        __ParameterVariance {
            __Param LH_StrobeEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToTest"; }
        }
    }
    __Axis =     __Axis  {
        __NumberSteps = __Expression { __String = "10"; }
        __ParameterVariance {
            __Param TG3_DriveEvent;
            __Start = __Expression { __String = "RisingEdgeDelta.Max"; __Type = s; }
            __Stop = __Expression { __String = "RisingEdgeDelta.Min"; __Type = s; }
            __PinGroup = __Expression { __String = "PinsToDrive"; }
        }
    }
    __TestSpace {
        __DataSpace {
        	__DataGen = __Expression { }
        }
    }
}
__WaveformCapture FourPairsOfPins_wf {
  __Start "1";
  __Stop "16";
  __Resolution "1ns";
  __Pins "L0000+R0000+L0001+R0001+L0002+R0002+L0003+R0003{+L0004+R0004}" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "VIH";
	__ScopeLo "VIL";
  }
}
__WaveformTable TrngTg1WF {
    __Period "Per";
    __Cell "AllPins" o DoNothing {
        __Data 6;
        __Drive {
            __EntryState __DriveLow;
            __Waveform { }
        }
    }
    __Cell "AllPins" y Simple_LOWIFZERO {
        __Data 6;
        __Drive {
            __Waveform { __DriveOn @ "EdgeTime"; }
        }
    }
    __Cell "AllPins" 0/1 DriveTG1 {
        __Data 6/7;
        __Drive {
            __EntryState __DriveOn;
            __Waveform { __DriveData @ "TG1_DriveEvent"; }
        }
    }
    __Cell "AllPins" x OFF_0nS {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0nS"; }
        }
    }
    __Cell "AllPins" L/H Stb_LH_TG1 {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ "LH_StrobeEvent"; }
        }
    }
    __Cell "AllPins" z/Z Stb_Off {
        __Data 4/5;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareFloat @ Simple_LOWIFZERO.D1 -> HalfPer + "LineLength+WireLength"; }
        }
    }
    __Cell "AllPins" l/h Stb_lh_TG2 {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "Tzero"; }
        }
        __Compare {
            __Waveform { __CompareData @ Simple_LOWIFZERO.D1 -> HalfPer + "(Per/8+WireLength+LineLength)/2"; }
        }
    }
}
