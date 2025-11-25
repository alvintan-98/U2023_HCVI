Unison:SyntaxRevision1909.3;
__TestProg WriterTest {
    __DatalogObject[0] {
        __Method = UnisonDatalog;
        __Format = ASCII;
        __Mode = __Buffered;
        __Type = __Production;
        __SamplingSize = 1;
        __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
        __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
        __Attribute ASCIIDatalogInColumns = __False;
        __Attribute ASCIIOptimizeForUnscaledValues = __False;
        __Attribute ASCIIShortSummary = __False;
        __Attribute ASCIISummaryOnly = __False;
        __Attribute ASCIIWaferSublotSummary = __True;
        __Attribute AppendPinName = __True;
        __Attribute EnableDebugText = __True;
        __Attribute EnableScan2007 = __False;
        __Attribute EnableVerbose = __True;
        __Attribute EnhancedFunctionalChars = __False;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __True;
    }
    __DatalogObject[1] {
        __Method = UnisonDatalog;
        __Format = STDFV4;
        __Mode = __Immediate;
        __Type = __Production;
        __SamplingSize = 1;
        __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
        __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
        __Destination = "'${LTXHOME}/testers/${LTX_TESTER}/dlog/${DesignRev}_${LotId}_${SublotId}_${ObjName}_${TestMode}_${ActiveFlowName}_${TcName}_${DlogSetupTime}.std'";
        __Attribute ASCIIDatalogInColumns = __False;
        __Attribute ASCIIOptimizeForUnscaledValues = __False;
        __Attribute AppendPinName = __True;
        __Attribute EnableDebugText = __False;
        __Attribute EnableScan2007 = __False;
        __Attribute EnableVerbose = __False;
        __Attribute EnhancedFunctionalChars = __False;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __False;
    }
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x80001bfb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
    __SearchPaths {
        "$CUSTOMER_DIR/unison/ltx/methods";
        "$CUSTOMER_DIR/unison/ltx/libraries";
        "$CUSTOMER_DIR/unison/ltx/code_templates";
        "$CUSTOMER_DIR/unison/site/methods";
        "$CUSTOMER_DIR/unison/site/libraries";
        "$CUSTOMER_DIR/unison/site/code_templates";
        "./";
    }
}
