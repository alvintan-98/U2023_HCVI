Unison:SyntaxRevision7.000000;

__ExternalRef {
   __Path = "./";
   __File = "device.uno";
}

__ExternalRef {
   __Path = "./";
   __File = "captures.uno";
}

__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = MPWFCapTestLIB.utso;
   __Path = "./";
}

__TestProg MPWFCapTestEUT {
    __ParamCheck = 1;
        __AdapterBoard = D96MP_TriSites_PerInstrument_Adapterboard;
        __Flow = FlowMain;
        __BinMap = MTD_MPD96_BinMap;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __DatalogObject[0] {
            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __DatalogFilter = __Expression { __String = "Dlog:FilterOn"; }
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __True;
            __Attribute EnhancedFunctionalChars = __False;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 10;
        __CalMethod = __Expression { __String = "CalMethod:Focused"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x80001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "./";
        }
}

__Flow FlowMain {
}


__BinMap MTD_MPD96_BinMap {
    __Bin Pass = 1;
    __Bin MTDMPFail = 2;
    __Bin MTDD96MPFail = 3;
    __Bin MTDMPAPIsFail = 4;
    __Bin MTDD96MPAPIsFail = 5;
    __Bin MTDMPMInstrFail = 6;
    __Bin MTDD96MPMInstrFail = 7;
    __Bin OnLoadFail = 8;
    __Bin OnLoadPass = 9;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}

__Bin Pass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin MTDMPFail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96MPFail {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDMPAPIsFail {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96MPAPIsFail {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDMPMInstrFail {
    __Number = 6;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96MPMInstrFail {
    __Number = 7;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin OnLoadFail {
    __Number = 8;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin OnLoadPass {
    __Number = 9;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin evResetBin {
    __Number = 0;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Spec SpecTiming {
    __Category AC_Cat1 {
        W0_freq = "533.333333MHz";
        W0_per = "1 / (W0_freq)";
        W0_t20 = "W0_per * 0.2";
        W0_t50 = "W0_per * 0.5";
        t_90 = "W0_per / 4";
        t_comp = "0ns";
        tdrv0 = "100pS";
        tdrv1 = "200ps";
        tdrv2 = "300ps";
        tdrv3 = "400ps";
        tdrv4 = "500ps";
        tdrv5 = "600pS";
        tdrv6 = "700pS";
        tdrv7 = "800pS";
        tdrv8 = "900pS";
        tdrv9 = "1000pS";
        tdrv0_90 = "tdrv0 + t_90";
        tdrv1_90 = "tdrv1 + t_90";
        tdrv2_90 = "tdrv2 + t_90";
        tdrv3_90 = "tdrv3 + t_90";
        tdrv4_90 = "tdrv4 + t_90";
        tdrv5_90 = "tdrv5 + t_90";
        tdrv6_90 = "tdrv6 + t_90";
        tdrv7_90 = "tdrv7 + t_90";
        tdrv8_90 = "tdrv8 + t_90";
        tdrv9_90 = "tdrv9 + t_90";
        tcmp0 = "100pS + (W0_per / 2) + t_comp";
        tcmp1 = "200pS + (W0_per / 2) + t_comp";
        tcmp2 = "300pS + (W0_per / 2) + t_comp";
        tcmp3 = "400pS + (W0_per / 2) + t_comp";
        tcmp4 = "500pS + (W0_per / 2) + t_comp";
        tcmp5 = "600pS + (W0_per / 2) + t_comp";
        tcmp6 = "700pS + (W0_per / 2) + t_comp";
        tcmp7 = "800pS + (W0_per / 2) + t_comp";
        tcmp8 = "900pS + (W0_per / 2) + t_comp";
        tcmp9 = "1000pS + (W0_per / 2) + t_comp";
        tcmp0_90 = "tcmp0 + t_90";
        tcmp1_90 = "tcmp1 + t_90";
        tcmp2_90 = "tcmp2 + t_90";
        tcmp3_90 = "tcmp3 + t_90";
        tcmp4_90 = "tcmp4 + t_90";
        tcmp5_90 = "tcmp5 + t_90";
        tcmp6_90 = "tcmp6 + t_90";
        tcmp7_90 = "tcmp7 + t_90";
        tcmp8_90 = "tcmp8 + t_90";
        tcmp9_90 = "tcmp9 + t_90";
    }
    __ParamGlobals {
            W0_freq { __Type = Hz; }
            W0_per { __Type = s; }
            W0_t20 { __Type = s; }
            W0_t50 { __Type = s; }
            t_90 { __Type = s; }
            t_comp { __Type = s; }
            tdrv0 { __Type = s; }
            tdrv1 { __Type = s; }
            tdrv2 { __Type = s; }
            tdrv3 { __Type = s; }
            tdrv4 { __Type = s; }
            tdrv5 { __Type = s; }
            tdrv6 { __Type = s; }
            tdrv7 { __Type = s; }
            tdrv8 { __Type = s; }
            tdrv9 { __Type = s; }
            tdrv0_90 { __Type = s; }
            tdrv1_90 { __Type = s; }
            tdrv2_90 { __Type = s; }
            tdrv3_90 { __Type = s; }
            tdrv4_90 { __Type = s; }
            tdrv5_90 { __Type = s; }
            tdrv6_90 { __Type = s; }
            tdrv7_90 { __Type = s; }
            tdrv8_90 { __Type = s; }
            tdrv9_90 { __Type = s; }
            tcmp0 { __Type = s; }
            tcmp1 { __Type = s; }
            tcmp2 { __Type = s; }
            tcmp3 { __Type = s; }
            tcmp4 { __Type = s; }
            tcmp5 { __Type = s; }
            tcmp6 { __Type = s; }
            tcmp7 { __Type = s; }
            tcmp8 { __Type = s; }
            tcmp9 { __Type = s; }
            tcmp0_90 { __Type = s; }
            tcmp1_90 { __Type = s; }
            tcmp2_90 { __Type = s; }
            tcmp3_90 { __Type = s; }
            tcmp4_90 { __Type = s; }
            tcmp5_90 { __Type = s; }
            tcmp6_90 { __Type = s; }
            tcmp7_90 { __Type = s; }
            tcmp8_90 { __Type = s; }
            tcmp9_90 { __Type = s; }
    }
}
__Mask MaskTiming {
    W0_freq = Typ;
    W0_per = Typ;
    W0_t20 = Typ;
    W0_t50 = Typ;
    t_90 = Typ;
    t_comp = Typ;
    tdrv0 = Typ;
    tdrv1 = Typ;
    tdrv2 = Typ;
    tdrv3 = Typ;
    tdrv4 = Typ;
    tdrv5 = Typ;
    tdrv6 = Typ;
    tdrv7 = Typ;
    tdrv8 = Typ;
    tdrv9 = Typ;
    tdrv0_90 = Typ;
    tdrv1_90 = Typ;
    tdrv2_90 = Typ;
    tdrv3_90 = Typ;
    tdrv4_90 = Typ;
    tdrv5_90 = Typ;
    tdrv6_90 = Typ;
    tdrv7_90 = Typ;
    tdrv8_90 = Typ;
    tdrv9_90 = Typ;
    tcmp0 = Typ;
    tcmp1 = Typ;
    tcmp2 = Typ;
    tcmp3 = Typ;
    tcmp4 = Typ;
    tcmp5 = Typ;
    tcmp6 = Typ;
    tcmp7 = Typ;
    tcmp8 = Typ;
    tcmp9 = Typ;
    tcmp0_90 = Typ;
    tcmp1_90 = Typ;
    tcmp2_90 = Typ;
    tcmp3_90 = Typ;
    tcmp4_90 = Typ;
    tcmp5_90 = Typ;
    tcmp6_90 = Typ;
    tcmp7_90 = Typ;
    tcmp8_90 = Typ;
    tcmp9_90 = Typ;
}

__Spec SpecLevels {
    __Category DC_Cat1 {
        vil_mp = "0V";
        vih_mp = "2V";
        voh_mp = "1V";
        vref_mp = "1V";
        vil_dp = "0V";
        vih_dp = "3V";
        vol_dp = "1.2V";
        voh_dp = "1.8V";
        vref_dp = "vil_dp+(vih_dp-vil_dp) * 0.5";
        PassFlagsArray = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        PassCountsArray = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailFlagsArray_66M = "Array(true,false,false,true,false,true,false,true)";
        FailCountsArray_66M = "IntArray(5,0,0,8,0,10,0,9)";
        FailFlagsArray_266M = "Array(true,false,false,true,false,true,false,true)";
        FailCountsArray_266M = "IntArray(5,0,0,10,0,7,0,17)";
        FailFlagsArray_533M = "Array(false,true,true,false,true,false,true,false)";
        FailCountsArray_533M = "IntArray(0,7,10,0,11,0,13,0)";
        NumRecords = "5";
        FailCyclesArray_66M = "IntArray(14,15,16,81,82)";
        FailCyclesArray_266M = "IntArray(105,109,113,114,122)";
        FailCyclesArray_533M = "IntArray(1001,1004,1009,1013,1016)";
        VecOffSetArray_66M = "IntArray(13,14,15,80,81)";
        VecOffSetArray_266M = "IntArray(13,13,14,14,15)";
        VecOffSetArray_533M = "IntArray(125,125,126,126,126)";
        SourceLineArray_66M = "IntArray(75,78,81,276,279)";
        SourceLineArray_266M = "IntArray(80,80,83,83,86)";
        SourceLineArray_533M = "IntArray(743,743,746,746,746)";
        FailPinsCountArray_66M = "IntArray(1,1,1,1,1)";
        FailPinsCountArray_266M = "IntArray(1,1,1,1,1)";
        FailPinsCountArray_533M = "IntArray(1,1,1,1,1)";
        PinStatusArray0_66M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_66M = "Array(true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_66M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_66M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_66M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_66M = "Array(PinStatusArray0_66M,PinStatusArray1_66M,PinStatusArray2_66M,PinStatusArray3_66M,PinStatusArray4_66M)";
        PinStatusArray0_266M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_266M = "Array(true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_266M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_266M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_266M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_266M = "Array(PinStatusArray0_266M,PinStatusArray1_266M,PinStatusArray2_266M,PinStatusArray3_266M,PinStatusArray4_266M)";
        PinStatusArray0_MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true)";
        PinStatusArray1_MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true)";
        PinStatusArray2_MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true)";
        PinStatusArray3_MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true)";
        PinStatusArray4_MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false)";
        PinStatusArray_MP_533M = "Array(PinStatusArray0_MP_533M,PinStatusArray1_MP_533M,PinStatusArray2_MP_533M,PinStatusArray3_MP_533M,PinStatusArray4_MP_533M)";
        PinStatusArray0_D96MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true)";
        PinStatusArray1_D96MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true)";
        PinStatusArray2_D96MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true)";
        PinStatusArray3_D96MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true)";
        PinStatusArray4_D96MP_533M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false)";
        PinStatusArray_D96MP_533M = "Array(PinStatusArray0_D96MP_533M,PinStatusArray1_D96MP_533M,PinStatusArray2_D96MP_533M,PinStatusArray3_D96MP_533M,PinStatusArray4_D96MP_533M)";
        ExpectedSourceFile_66M = "'MTD_D96MP_Fail_D66M_API'";
        ExpectedSourceFile_266M = "'MTD_MP_Fail_D266M_API'";
        ExpectedSourceFile_MP_533M = "'MTD_MP_Fail_D533M_API'";
        ExpectedSourceFile_D96MP_533M = "'MTD_D96MP_Fail_D533M_API'";
        DatalogString0_66M = "'PPPPPPPPFPPPPPPP................'";
        DatalogString1_66M = "'PPPPPPPPPPPFPPPP................'";
        DatalogString2_66M = "'PPPPPPPPPPPPPFPP................'";
        DatalogString3_66M = "'PPPPPPPPPPPPPPFP................'";
        DatalogString4_66M = "'PPPPPPPPPPPPPPPF................'";
        DatalogString0_266M = "'PPPPPPPPFPPPPPPP................'";
        DatalogString1_266M = "'PPPPPPPPPFPPPPPP................'";
        DatalogString2_266M = "'PPPPPPPPPPPPPPFP................'";
        DatalogString3_266M = "'PPPPPPPPPPPPPPPF................'";
        DatalogString4_266M = "'PPPPPPPPPPPPPFPP................'";
        DatalogString0_MP_533M = "'................PPPPPPPPPFPPPPPP'";
        DatalogString1_MP_533M = "'................PPPPPPPPPPFPPPPP'";
        DatalogString2_MP_533M = "'................PPPPPPPPPPPFPPPP'";
        DatalogString3_MP_533M = "'................PPPPPPPPPPPPFPPP'";
        DatalogString4_MP_533M = "'................PPPPPPPPPPPPPPPF'";
        DatalogString0_D96MP_533M = "'................PPPPPPPPPFPPPPPP'";
        DatalogString1_D96MP_533M = "'................PPPPPPPPPPFPPPPP'";
        DatalogString2_D96MP_533M = "'................PPPPPPPPPPPFPPPP'";
        DatalogString3_D96MP_533M = "'................PPPPPPPPPPPPFPPP'";
        DatalogString4_D96MP_533M = "'................PPPPPPPPPPPPPPPF'";
        DomainRatioArray_MP = "IntArray(2,1)";
        DomainRatioArray_D96MP = "IntArray(8,1)";
        NumDataRatiosArray_MP = "IntArray(1,1)";
        NumDataRatiosArray_D96MP = "IntArray(1,1)";
        DataRatiosArray_MP = "IntArray(8,8)";
        DataRatiosArray_D96MP = "IntArray(1,8)";
    }
    __ParamGlobals {
            vil_mp { __Type = V; }
            vih_mp { __Type = V; }
            voh_mp { __Type = V; }
            vref_mp { __Type = V; }
            vil_dp { __Type = V; }
            vih_dp { __Type = V; }
            vol_dp { __Type = V; }
            voh_dp { __Type = V; }
            vref_dp { __Type = V; }
            PassFlagsArray { __Type = BOOLEAN[INTEGER]; }
            PassCountsArray { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_66M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_66M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_266M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_266M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_533M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_533M { __Type = INTEGER[INTEGER]; }
            NumRecords { __Type = SCALAR; }
            FailCyclesArray_66M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_266M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_533M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_66M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_266M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_533M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_66M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_266M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_533M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_66M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_266M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_533M { __Type = INTEGER[INTEGER]; }
            PinStatusArray0_66M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_66M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_66M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_66M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_66M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_66M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_266M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_266M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_266M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_266M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_266M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_266M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_MP_533M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_D96MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_D96MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_D96MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_D96MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_D96MP_533M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_D96MP_533M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            ExpectedSourceFile_66M { __Type = STRING; }
            ExpectedSourceFile_266M { __Type = STRING; }
            ExpectedSourceFile_MP_533M { __Type = STRING; }
            ExpectedSourceFile_D96MP_533M { __Type = STRING; }
            DatalogString0_66M { __Type = STRING; }
            DatalogString1_66M { __Type = STRING; }
            DatalogString2_66M { __Type = STRING; }
            DatalogString3_66M { __Type = STRING; }
            DatalogString4_66M { __Type = STRING; }
            DatalogString0_266M { __Type = STRING; }
            DatalogString1_266M { __Type = STRING; }
            DatalogString2_266M { __Type = STRING; }
            DatalogString3_266M { __Type = STRING; }
            DatalogString4_266M { __Type = STRING; }
            DatalogString0_MP_533M { __Type = STRING; }
            DatalogString1_MP_533M { __Type = STRING; }
            DatalogString2_MP_533M { __Type = STRING; }
            DatalogString3_MP_533M { __Type = STRING; }
            DatalogString4_MP_533M { __Type = STRING; }
            DatalogString0_D96MP_533M { __Type = STRING; }
            DatalogString1_D96MP_533M { __Type = STRING; }
            DatalogString2_D96MP_533M { __Type = STRING; }
            DatalogString3_D96MP_533M { __Type = STRING; }
            DatalogString4_D96MP_533M { __Type = STRING; }
            DomainRatioArray_MP { __Type = INTEGER[INTEGER]; }
            DomainRatioArray_D96MP { __Type = INTEGER[INTEGER]; }
            NumDataRatiosArray_MP { __Type = INTEGER[INTEGER]; }
            NumDataRatiosArray_D96MP { __Type = INTEGER[INTEGER]; }
            DataRatiosArray_MP { __Type = INTEGER[INTEGER]; }
            DataRatiosArray_D96MP { __Type = INTEGER[INTEGER]; }
    }
}


__Mask MaskLevels {
    vil_mp = Typ;
    vih_mp = Typ;
    voh_mp = Typ;
    vref_mp = Typ;
    vil_dp = Typ;
    vih_dp = Typ;
    vol_dp = Typ;
    voh_dp = Typ;
    vref_dp = Typ;
    PassFlagsArray = Typ;
    PassCountsArray = Typ;
    FailFlagsArray_66M = Typ;
    FailCountsArray_66M = Typ;
    FailFlagsArray_266M = Typ;
    FailCountsArray_266M = Typ;
    FailFlagsArray_533M = Typ;
    FailCountsArray_533M = Typ;
    NumRecords = Typ;
    FailCyclesArray_66M = Typ;
    FailCyclesArray_266M = Typ;
    FailCyclesArray_533M = Typ;
    VecOffSetArray_66M = Typ;
    VecOffSetArray_266M = Typ;
    VecOffSetArray_533M = Typ;
    SourceLineArray_66M = Typ;
    SourceLineArray_266M = Typ;
    SourceLineArray_533M = Typ;
    FailPinsCountArray_66M = Typ;
    FailPinsCountArray_266M = Typ;
    FailPinsCountArray_533M = Typ;
    PinStatusArray0_66M = Typ;
    PinStatusArray1_66M = Typ;
    PinStatusArray2_66M = Typ;
    PinStatusArray3_66M = Typ;
    PinStatusArray4_66M = Typ;
    PinStatusArray_66M = Typ;
    PinStatusArray0_266M = Typ;
    PinStatusArray1_266M = Typ;
    PinStatusArray2_266M = Typ;
    PinStatusArray3_266M = Typ;
    PinStatusArray4_266M = Typ;
    PinStatusArray_266M = Typ;
    PinStatusArray0_MP_533M = Typ;
    PinStatusArray1_MP_533M = Typ;
    PinStatusArray2_MP_533M = Typ;
    PinStatusArray3_MP_533M = Typ;
    PinStatusArray4_MP_533M = Typ;
    PinStatusArray_MP_533M = Typ;
    PinStatusArray0_D96MP_533M = Typ;
    PinStatusArray1_D96MP_533M = Typ;
    PinStatusArray2_D96MP_533M = Typ;
    PinStatusArray3_D96MP_533M = Typ;
    PinStatusArray4_D96MP_533M = Typ;
    PinStatusArray_D96MP_533M = Typ;
    ExpectedSourceFile_66M = Typ;
    ExpectedSourceFile_266M = Typ;
    ExpectedSourceFile_MP_533M = Typ;
    ExpectedSourceFile_D96MP_533M = Typ;
    DatalogString0_66M = Typ;
    DatalogString1_66M = Typ;
    DatalogString2_66M = Typ;
    DatalogString3_66M = Typ;
    DatalogString4_66M = Typ;
    DatalogString0_266M = Typ;
    DatalogString1_266M = Typ;
    DatalogString2_266M = Typ;
    DatalogString3_266M = Typ;
    DatalogString4_266M = Typ;
    DatalogString0_MP_533M = Typ;
    DatalogString1_MP_533M = Typ;
    DatalogString2_MP_533M = Typ;
    DatalogString3_MP_533M = Typ;
    DatalogString4_MP_533M = Typ;
    DatalogString0_D96MP_533M = Typ;
    DatalogString1_D96MP_533M = Typ;
    DatalogString2_D96MP_533M = Typ;
    DatalogString3_D96MP_533M = Typ;
    DatalogString4_D96MP_533M = Typ;
    DomainRatioArray_MP = Typ;
    DomainRatioArray_D96MP = Typ;
    NumDataRatiosArray_MP = Typ;
    NumDataRatiosArray_D96MP = Typ;
    DataRatiosArray_MP = Typ;
    DataRatiosArray_D96MP = Typ;
}

__Levels BasicLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DP_AllPins;
    	__Group = __Expression { __String = "DP_AllPins"; }
    	Vil = __Expression { __String = "vil_dp"; }
    	Vih = __Expression { __String = "vih_dp"; }
    	Vol = __Expression { __String = "vol_dp"; }
    	Voh = __Expression { __String = "voh_dp"; }
    	Vref = __Expression { __String = "vref_dp"; }
    }
    __Column[1] {
    	__LevelsColumnType = __DigitalType;
    	__Title = MP_AllPins;
    	__Group = __Expression { __String = "MP_AllPins"; }
    	Vil = __Expression { __String = "vil_mp"; }
    	Vih = __Expression { __String = "vih_mp"; }
    	Voh = __Expression { __String = "voh_mp"; }
    	Vref = __Expression { __String = "vref_mp"; }
    }
}
__Levels BasicMPLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = MP_AllPins;
    	__Group = __Expression { __String = "MP_AllPins"; }
    	Vil = __Expression { __String = "vil_mp"; }
    	Vih = __Expression { __String = "vih_mp"; }
    	Voh = __Expression { __String = "voh_mp"; }
    	Vref = __Expression { __String = "vref_mp"; }
    }
}

__Levels AllLevelsZero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DP_AllZero;
    	__Group = __Expression { __String = "DP_AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
    __Column[1] {
    	__LevelsColumnType = __DigitalType;
    	__Title = MP_AllZero;
    	__Group = __Expression { __String = "MP_AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__WaveformTable WaveformTable0 {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "D1_PatternPins"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "D1_PatternPins"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per*8"; __Type = ANY_REAL; }
    __Row D0_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8"; __Type = s; }
        }
    }
    __Row D0_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_PinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "tdrv2"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "tdrv2"; __Type = s; },
            __Expression { __String = "tcmp2"; __Type = s; }
        }
    }
}
__WaveformTable D96MPWaveformTable0 {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "D1_PatternPins"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "D1_PatternPins"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per*8"; __Type = ANY_REAL; }
    __Row D0_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8*8"; __Type = s; }
        }
    }
    __Row D0_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_PinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8*8"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "tdrv2"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "tdrv2"; __Type = s; },
            __Expression { __String = "tcmp2"; __Type = s; }
        }
    }
}

__WaveformTable MPWaveformTable0 {
    __FormatSet LTXC_MPFormats;
    __AliasMap LTXC_MPMap;
    __T0 = __Expression { __String = "W0_per*8"; __Type = ANY_REAL; }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "tdrv2*2"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "tdrv2*2"; __Type = s; },
            __Expression { __String = "tcmp2*2"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D2_PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "tdrv2"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D2_PinsB"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "tdrv2"; __Type = s; },
            __Expression { __String = "tcmp2"; __Type = s; }
        }
    }
}

__PatternSetup D96MP_PatSetup {
    __Namespace = "D96MP_Namespace";
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "D1_PatternPins"; }
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MTD_D96MP {
            __File = "MTD_D96MP";
        }
    }
    __PatternBurstList {
        __PatternBurst PatBurst_D96MP {
            __Row {
                __Pattern = MTD_D96MP;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D0_PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row WFT0 {
            D96MPWaveformTable0;
        }
    }
}

__PatternSetup MP_PatSetup {
    __Namespace = "MP_Namespace";
    __FormatSet LTXC_MPFormats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MP {
            __File = "MP";
        }
    }
    __PatternBurstList {
        __PatternBurst PatBurst_MP {
            __Row {
                __Pattern = MP;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row WFT0 {
            MPWaveformTable0;
        }
    }
}

__PatternSetup MTD_MP_PatSetup {
    __Namespace = "MTD_MP_Namespace";
    __FormatSet LTXC_MPFormats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MTD_MP {
            __File = "MTD_MP";
        }
    }
    __PatternBurstList {
        __PatternBurst PatBurst_MP {
            __Row {
                __Pattern = MTD_MP;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D1_PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D2_PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D2_PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row WFT0 {
            MPWaveformTable0;
        }
    }
}
