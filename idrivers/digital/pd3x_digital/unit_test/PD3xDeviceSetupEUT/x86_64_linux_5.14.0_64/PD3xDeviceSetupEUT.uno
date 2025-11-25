Unison:SyntaxRevision1909.12;

__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow main_OnStart {
    __Node Flow1_OnStart_0_0 {
        __XCoord = (121,39);
        __Port[0] {
            __PortPosition = 179;
        }
        __InputPosition = 0;
        __TestID = "1";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node Flow1_OnStart_0_2 {
        __XCoord = (746,201);
        __InputPosition = 4;
        __TestID = "11";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassAll;
    }
    __Node Flow1_OnStart_0_7 {
        __XCoord = (85,366);
        __InputPosition = 238;
        __TestID = "27";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail_Auto;
    }
    __Node Flow1_OnStart_0_10 {
        __XCoord = (316,397);
        __InputPosition = 138;
        __TestID = "30";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = ParamFail;
    }
    __TestGroup DIGTest {
        __XCoord = (476,147);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
//        __SpecPairs {
//            time_specs = __Expression { __String = "time_specs.Fmt_1Mhz"; __Type = INTEGER; }
//        }
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = Mask1;
            __Entry[0] = diag_levels;
            __Entry[1] = DIGSetup1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
            }
        }
    }
    __StartNode = Flow1_OnStart_0_0;
    __PortConnections {
        Flow1_OnStart_0_0 __Port[0] = DIGTest;
        DIGTest __Port[0] = Flow1_OnStart_0_2;
        DIGTest __Port[1] = Flow1_OnStart_0_7;
    }
}
__SubFlow evDefaultReset {
    __Node evResetBin_ {
        __XCoord = (-1,-1);
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_;
}
__TestProg my_test {
    __ParamCheck = 0;
    __OperatorVariable[0] = op_out;
    __OperatorVariable[1] = op_in;
    __OperatorVariable[2] = Test_Category;
    __OperatorVariable[3] = LevelsTest;
    __OperatorVariable[4] = LevelsWithRtvTest;
    __OperatorVariable[5] = PinModeTest;
    __OperatorVariable[6] = PinModeHighLowTest;
    __OperatorVariable[7] = PinStateHighLowTest;
    __OperatorVariable[8] = PinStateHighLowModePatternTest;
    __OperatorVariable[9] = PinLoadModeTest;
    __OperatorVariable[10] = PinDriveModePatternTest;
    __OperatorVariable[11] = PinCompareModeTest;
    __OperatorVariable[12] = ForceFail;
    __AdapterBoard = my_bd;
    __Flow = main;
    __BinMap = Simple_BM;
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __DatalogObject[0] {
        __Method = UnisonDatalog;
        __Format = ASCII;
        __Mode = __Immediate;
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
        __Attribute EnhancedFunctionalChars = __True;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __True;
    }
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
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
      "$CUSTOMER_DIR/unison/site/methods";
    }
}

__PinType vi_pt {
    __Type = VIPin;
}

__AdapterBoard my_bd {
    __Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_192; __SlotChannel[2] = Slot3.VI_64; __SlotChannel[3] = Slot3.VI_128; }
    }
    __Pin { __Name = P001; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_65; __SlotChannel[3] = Slot3.VI_129; }
    }
    __Pin { __Name = P002; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot3.VI_66; __SlotChannel[3] = Slot3.VI_130; }
    }
    __Pin { __Name = P003; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_67; __SlotChannel[3] = Slot3.VI_131; }
    }
    __Pin { __Name = P004; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot3.VI_68; __SlotChannel[3] = Slot3.VI_132; }
    }
    __Pin { __Name = P005; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot3.VI_69; __SlotChannel[3] = Slot3.VI_133; }
    }
    __Pin { __Name = P006; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot3.VI_70; __SlotChannel[3] = Slot3.VI_134; }
    }
    __Pin { __Name = P007; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot3.VI_71; __SlotChannel[3] = Slot3.VI_135; }
    }
    __Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_8; __SlotChannel[2] = Slot3.VI_72; __SlotChannel[3] = Slot3.VI_136; }
    }
    __Pin { __Name = P009; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot3.VI_73; __SlotChannel[3] = Slot3.VI_137; }
    }
    __Pin { __Name = P010; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_10; __SlotChannel[2] = Slot3.VI_74; __SlotChannel[3] = Slot3.VI_138; }
    }
    __Pin { __Name = P011; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_11; __SlotChannel[2] = Slot3.VI_75; __SlotChannel[3] = Slot3.VI_139; }
    }
    __Pin { __Name = P012; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_12; __SlotChannel[2] = Slot3.VI_76; __SlotChannel[3] = Slot3.VI_140; }
    }
    __Pin { __Name = P013; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot3.VI_77; __SlotChannel[3] = Slot3.VI_141; }
    }
    __Pin { __Name = P014; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_14; __SlotChannel[2] = Slot3.VI_78; __SlotChannel[3] = Slot3.VI_142; }
    }
    __Pin { __Name = P015; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot3.VI_79; __SlotChannel[3] = Slot3.VI_143; }
    }
    __Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_16; __SlotChannel[2] = Slot3.VI_80; __SlotChannel[3] = Slot3.VI_144; }
    }
    __Pin { __Name = P017; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_17; __SlotChannel[2] = Slot3.VI_81; __SlotChannel[3] = Slot3.VI_145; }
    }
    __Pin { __Name = P018; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_18; __SlotChannel[2] = Slot3.VI_82; __SlotChannel[3] = Slot3.VI_146; }
    }
    __Pin { __Name = P019; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_19; __SlotChannel[2] = Slot3.VI_83; __SlotChannel[3] = Slot3.VI_147; }
    }
    __Pin { __Name = P020; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_20; __SlotChannel[2] = Slot3.VI_84; __SlotChannel[3] = Slot3.VI_148; }
    }
    __Pin { __Name = P021; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_21; __SlotChannel[2] = Slot3.VI_85; __SlotChannel[3] = Slot3.VI_149; }
    }
    __Pin { __Name = P022; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_22; __SlotChannel[2] = Slot3.VI_86; __SlotChannel[3] = Slot3.VI_150; }
    }
    __Pin { __Name = P023; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_23; __SlotChannel[2] = Slot3.VI_87; __SlotChannel[3] = Slot3.VI_151; }
    }
    __Pin { __Name = P024; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_24; __SlotChannel[2] = Slot3.VI_88; __SlotChannel[3] = Slot3.VI_152; }
    }
    __Pin { __Name = P025; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_25; __SlotChannel[2] = Slot3.VI_89; __SlotChannel[3] = Slot3.VI_153; }
    }
    __Pin { __Name = P026; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_26; __SlotChannel[2] = Slot3.VI_90; __SlotChannel[3] = Slot3.VI_154; }
    }
    __Pin { __Name = P027; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_27; __SlotChannel[2] = Slot3.VI_91; __SlotChannel[3] = Slot3.VI_155; }
    }
    __Pin { __Name = P028; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_28; __SlotChannel[2] = Slot3.VI_92; __SlotChannel[3] = Slot3.VI_156; }
    }
    __Pin { __Name = P029; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_29; __SlotChannel[2] = Slot3.VI_93; __SlotChannel[3] = Slot3.VI_157; }
    }
    __Pin { __Name = P030; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_30; __SlotChannel[2] = Slot3.VI_94; __SlotChannel[3] = Slot3.VI_158; }
    }
    __Pin { __Name = P031; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_31; __SlotChannel[2] = Slot3.VI_95; __SlotChannel[3] = Slot3.VI_159; }
    }
    __Pin { __Name = P032; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_32; __SlotChannel[2] = Slot3.VI_96; __SlotChannel[3] = Slot3.VI_160; }
    }
    __Pin { __Name = P033; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_33; __SlotChannel[2] = Slot3.VI_97; __SlotChannel[3] = Slot3.VI_161; }
    }
    __Pin { __Name = P034; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_34; __SlotChannel[2] = Slot3.VI_98; __SlotChannel[3] = Slot3.VI_162; }
    }
    __Pin { __Name = P035; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_35; __SlotChannel[2] = Slot3.VI_99; __SlotChannel[3] = Slot3.VI_163; }
    }
    __Pin { __Name = P036; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_36; __SlotChannel[2] = Slot3.VI_100; __SlotChannel[3] = Slot3.VI_164; }
    }
    __Pin { __Name = P037; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_37; __SlotChannel[2] = Slot3.VI_101; __SlotChannel[3] = Slot3.VI_165; }
    }
    __Pin { __Name = P038; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_38; __SlotChannel[2] = Slot3.VI_102; __SlotChannel[3] = Slot3.VI_166; }
    }
    __Pin { __Name = P039; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_39; __SlotChannel[2] = Slot3.VI_103; __SlotChannel[3] = Slot3.VI_167; }
    }
    __Pin { __Name = P040; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_40; __SlotChannel[2] = Slot3.VI_104; __SlotChannel[3] = Slot3.VI_168; }
    }
    __Pin { __Name = P041; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_41; __SlotChannel[2] = Slot3.VI_105; __SlotChannel[3] = Slot3.VI_169; }
    }
    __Pin { __Name = P042; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_42; __SlotChannel[2] = Slot3.VI_106; __SlotChannel[3] = Slot3.VI_170; }
    }
    __Pin { __Name = P043; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_43; __SlotChannel[2] = Slot3.VI_107; __SlotChannel[3] = Slot3.VI_171; }
    }
    __Pin { __Name = P044; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_44; __SlotChannel[2] = Slot3.VI_108; __SlotChannel[3] = Slot3.VI_172; }
    }
    __Pin { __Name = P045; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_45; __SlotChannel[2] = Slot3.VI_109; __SlotChannel[3] = Slot3.VI_173; }
    }
    __Pin { __Name = P046; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_46; __SlotChannel[2] = Slot3.VI_110; __SlotChannel[3] = Slot3.VI_174; }
    }
    __Pin { __Name = P047; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_47; __SlotChannel[2] = Slot3.VI_111; __SlotChannel[3] = Slot3.VI_175; }
    }
    __Pin { __Name = P048; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_48; __SlotChannel[2] = Slot3.VI_112; __SlotChannel[3] = Slot3.VI_176; }
    }
    __Pin { __Name = P049; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_49; __SlotChannel[2] = Slot3.VI_113; __SlotChannel[3] = Slot3.VI_177; }
    }
    __Pin { __Name = P050; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_50; __SlotChannel[2] = Slot3.VI_114; __SlotChannel[3] = Slot3.VI_178; }
    }
    __Pin { __Name = P051; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_51; __SlotChannel[2] = Slot3.VI_115; __SlotChannel[3] = Slot3.VI_179; }
    }
    __Pin { __Name = P052; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_52; __SlotChannel[2] = Slot3.VI_116; __SlotChannel[3] = Slot3.VI_180; }
    }
    __Pin { __Name = P053; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_53; __SlotChannel[2] = Slot3.VI_117; __SlotChannel[3] = Slot3.VI_181; }
    }
    __Pin { __Name = P054; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_54; __SlotChannel[2] = Slot3.VI_118; __SlotChannel[3] = Slot3.VI_182; }
    }
    __Pin { __Name = P055; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_55; __SlotChannel[2] = Slot3.VI_119; __SlotChannel[3] = Slot3.VI_183; }
    }
    __Pin { __Name = P056; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_56; __SlotChannel[2] = Slot3.VI_120; __SlotChannel[3] = Slot3.VI_184; }
    }
    __Pin { __Name = P057; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_57; __SlotChannel[2] = Slot3.VI_121; __SlotChannel[3] = Slot3.VI_185; }
    }
    __Pin { __Name = P058; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_58; __SlotChannel[2] = Slot3.VI_122; __SlotChannel[3] = Slot3.VI_186; }
    }
    __Pin { __Name = P059; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_59; __SlotChannel[2] = Slot3.VI_123; __SlotChannel[3] = Slot3.VI_187; }
    }
    __Pin { __Name = P060; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_60; __SlotChannel[2] = Slot3.VI_124; __SlotChannel[3] = Slot3.VI_188; }
    }
    __Pin { __Name = P061; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_61; __SlotChannel[2] = Slot3.VI_125; __SlotChannel[3] = Slot3.VI_189; }
    }
    __Pin { __Name = P062; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_62; __SlotChannel[2] = Slot3.VI_126; __SlotChannel[3] = Slot3.VI_190; }
    }
    __Pin { __Name = P063; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_63; __SlotChannel[2] = Slot3.VI_127; __SlotChannel[3] = Slot3.VI_191; }
    }
    __MaxSite = 3;
}
__PinGroup PG1 {
    __Group = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007"; }
}
__PinGroup PG2 {
    __Group = __Expression { __String = "P008+P009+P010+P011+P012+P013+P014+P015"; }
}
__PinGroup PG3 {
    __Group = __Expression { __String = "P016+P017+P018+P019+P020+P021+P022+P023"; }
}
__PinGroup PG4 {
    __Group = __Expression { __String = "P024+P025+P026+P027+P028+P029+P030+P031"; }
}
__PinGroup PG5 {
    __Group = __Expression { __String = "P032+P033+P034+P035+P036+P037+P038+P039"; }
}
__PinGroup PG6 {
    __Group = __Expression { __String = "P040+P041+P042+P043+P044+P045+P046+P047"; }
}
__PinGroup PG7 {
    __Group = __Expression { __String = "P048+P049+P050+P051+P052+P053+P054+P055"; }
}
__PinGroup PG8 {
    __Group = __Expression { __String = "P056+P057+P058+P059+P060+P061+P062+P063"; }
}
__PinGroup AllPG {
    __Group = __Expression { __String = "PG1+PG2+PG3+PG4+PG5+PG6+PG7+PG8"; }
}
__PinGroup AllPins {
    __Group = __Expression { __String = "AllPG"; }
}
__PinGroup InPins1 {
    __Group = __Expression { __String = "P000+P002+P004+P006+P008+P010+P012+P014+P016+P018+P020+P022"; }
}
__PinGroup OutPins1 {
    __Group = __Expression { __String = "P001+P003+P005+P007+P009+P011+P013+P015+P017+P019+P021+P023"; }
}
__PinGroup InPins2 {
    __Group = __Expression { __String = "P024+P026+P028+P030+P032+P034+P036+P038+P040+P042+P044+P046"; }
}
__PinGroup OutPins2 {
    __Group = __Expression { __String = "P025+P027+P029+P031+P033+P035+P037+P039+P041+P043+P045+P047"; }
}
__PinGroup BidPins {
    __Group = __Expression { __String = "P048+P050+P052+P054+P056+P058+P049+P051+P053+P055+P057+P059"; }
}
__PinGroup Clks {
    __Group = __Expression { __String = "P060+P061+P062+P063"; }
}
__PinGroup DIG1Pins {
    __Group = __Expression { __String = "InPins1+OutPins1+InPins2+OutPins2"; }
}

__PatternSetup DIGSetup1 {
    __Namespace = "DIG";
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
        __Row Pat0 {
            __File = "Pat0";
            __Path = "./";
            __CachePath = "./UPF";
        }
        __Row Pat1 {
            __File = "Pat1";
            __Path = "./";
            __CachePath = "./UPF";
        }
        __Row PatKap {
            __File = "PatKap";
            __Path = "./";
            __CachePath = "./UPF";
        }
    }
    __PatternBurstList {
        __PatternBurst Th0 {
            __Row {
                __Pattern = Pat0;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst Th1 {
            __Row {
                __Pattern = Pat1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
                __StartLabel = __Expression { __String = "Pat1.Pat1"; __Type = PATTERN_LABEL; }
                __EndLabel = __Expression { __String = "Pat1.EndSA"; __Type = PATTERN_LABEL; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "InPins1 + InPins2"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "OutPins1 + OutPins2"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __Row K0 {
            DIGT0;
        }
        __Row T0 {
            DIGT0;
        }
    }
}

__AliasMap InputMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
    }
}

__AliasMap OutputMap {
    __Group {
        __NumData = 1;
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
    }
}

__WaveformTable DIGT0 {
    __FormatSet LTXC_Formats;
    __AliasMap InputMap;
    __AliasMap InputMap = __Expression { __String = "InPins1 + InPins2"; __Type = PIN; }
    __AliasMap OutputMap = __Expression { __String = "OutPins1 + OutPins2"; __Type = PIN; }
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __Row In1 {
        __Alias = 0, 1, M, X, -;
        __Pins = __Expression { __String = "InPins1"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "dredge0"; __Type = s; }
        }
        __Compare Mask {
        }
    }
    __Row In2 {
        __Alias = 0, 1, M, X, -;
        __Pins = __Expression { __String = "InPins2"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "dredge0"; __Type = s; }
        }
        __Compare Mask {
        }
    }
    __Row Out1 {
        __Alias = L, H, M, X, -;
        __Pins = __Expression { __String = "OutPins1"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Compare Edge {
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
    __Row Out2 {
        __Alias = L, H, M, X, -;
        __Pins = __Expression { __String = "OutPins2"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Compare Edge {
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
}


__OperatorVariable op_out {
    __Comment = "";
    __Expression = __Expression { __String = "#"; __Mode = Output; }
    __Direction = Output;
    __Value = "TRUE";
    __UserMode = Production;
}
__OperatorVariable op_in {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Test_Category {
    __Comment = "";
    __Expression = __Expression { __String = "1"; }
    __UserMode = Production;
}
__BinMap Simple_BM {
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
    __Bin PassAll = 1;
    __Bin Fail_Auto = 2;
    __Bin ParamFail = 3;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__ExternalRef {
    __Type = __UnitTestLibrary;
    __Cache = PD3xDeviceSetupEUTLIB.utso;
    __Path = "./";
}

__OperatorVariable LevelsTest {
    __Comment = "Test the levels setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable LevelsWithRtvTest {
    __Comment = "Test the levels setting mechanism via RTV tasks";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinModeTest {
    __Comment = "Test the PinMode setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinModeHighLowTest {
    __Comment = "Test the PinMode setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinStateHighLowTest {
    __Comment = "Test the PinMode setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinStateHighLowModePatternTest {
    __Comment = "Test the PinMode setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinLoadModeTest {
    __Comment = "Test the PinMode setting mechanism";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinDriveModePatternTest {
    __Comment = "Test the DriveMode setting mechanism via Pattern";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__OperatorVariable PinCompareModeTest {
    __Comment = "Test the CompareMode setting mechanism via Pattern";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}

__Bin PassAll {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail_Auto {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin ParamFail {
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Spec time_specs {
    __Category Fmt_20MHz {
        t_freq = "20MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        std_per2 = "ticks * 20";
        ioedge0 = "ticks * 1";
        dredge0 = "ticks";
        rtedge0 = "ticks * 6";
        cpedge0 = "ticks * 3";
        ioedge1 = "ticks";
        dredge1 = "ticks * 2";
        rtedge1 = "ticks * 7";
        cpedge1 = "ticks * 4";
        ioedge2 = "ticks";
        dredge2 = "ticks * 3";
        rtedge2 = "ticks * 8";
        cpedge2 = "ticks * 5";
        ioedge3 = "ticks";
        dredge3 = "Site(ticks*4,ticks*4.1,ticks*4.2)";
        rtedge3 = "Site(ticks*9,ticks*9.1,ticks*9.2)";
        cpedge3 = "ticks * 6";
        ioedge4 = "ticks * 1";
        dredge4 = "ticks";
        rtedge4 = "ticks * 6";
        cpedge4 = "ticks * 3";
    }
    __ParamGlobals {
        t_freq { __Type = Hz; }
        ticks { __Type = s; }
        std_per { __Type = s; }
        std_per2 { __Type = s; }
        ioedge0 { __Type = s; }
        dredge0 { __Type = s; }
        rtedge0 { __Type = s; }
        cpedge0 { __Type = s; }
        ioedge1 { __Type = s; }
        dredge1 { __Type = s; }
        rtedge1 { __Type = s; }
        cpedge1 { __Type = s; }
        ioedge2 { __Type = s; }
        dredge2 { __Type = s; }
        rtedge2 { __Type = s; }
        cpedge2 { __Type = s; }
        ioedge3 { __Type = s; }
        dredge3 { __Type = s; }
        rtedge3 { __Type = s; }
        cpedge3 { __Type = s; }
        ioedge4 { __Type = s; }
        dredge4 { __Type = s; }
        rtedge4 { __Type = s; }
        cpedge4 { __Type = s; }
    }
}
__Mask Mask1 {
    t_freq = Typ;
    ticks = Typ;
    std_per = Typ;
    std_per2 = Typ;
    ioedge0 = Typ;
    dredge0 = Typ;
    rtedge0 = Typ;
    cpedge0 = Typ;
    ioedge1 = Typ;
    dredge1 = Typ;
    rtedge1 = Typ;
    cpedge1 = Typ;
    ioedge2 = Typ;
    dredge2 = Typ;
    rtedge2 = Typ;
    cpedge2 = Typ;
    ioedge3 = Typ;
    dredge3 = Typ;
    rtedge3 = Typ;
    cpedge3 = Typ;
    ioedge4 = Typ;
    dredge4 = Typ;
    rtedge4 = Typ;
    cpedge4 = Typ;
}
__Levels diag_levels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Title = lv_norm;
        __Group = __Expression { __String = "DIG1Pins"; }
        Vil = __Expression { __String = "0.1V"; }
        Vih = __Expression { __String = "3V"; }
        Vol = __Expression { __String = "if(ForceFail,-200mV,1.2V)"; }
        Voh = __Expression { __String = "1.8V"; }
        Vref = __Expression { __String = "1.5V"; }
    }
}
__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__Levels lvl {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Title = lv_norm;
        __Group = __Expression { __String = "AllPins"; }
        Vil = __Expression { __String = "0.8V"; }
        Vih = __Expression { __String = "2.2V"; }
        Vol = __Expression { __String = "0.2V"; }
        Voh = __Expression { __String = "1.7V"; }
        Vref = __Expression { __String = "1.5V"; }
    }
}
