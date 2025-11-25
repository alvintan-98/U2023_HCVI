Unison:SyntaxRevision1909.19;
__TestProg CompileUnisonLib {
    __ParamCheck = 0;
    __AdapterBoard = MyBoard;
    __Flow = MyFlow;
    __BinMap = __BinMap {
        __Bin evResetBin = 0;
        __Bin evDefaultBin = 0;
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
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
    }
}
__ApplicationLibrary ExternLib {
   __LibraryPath = "../lib/$TARGET_NAME";
   __LinkerPath = "../";
   __BuildPath = "../TMP_BINARY";
   __LibraryType = __Debug;
   __Source = "ExtLib.cpp";
   __IncludePath = "../include/";
   __Include = "ExtLib.h";
   __DependsOnLibrary = "libExternal.so"
}
