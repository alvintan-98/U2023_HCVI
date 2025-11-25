Unison:SyntaxRevision6.310000;
__SubFlow MyFocusCal {
    __TestGroup SPCFocusCal {
        __XCoord = (150,87);
        __Port[0] {
            __PortPosition = 92;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 271;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR .Result = TM_RESULT:TM_NOTEST"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = DisconnectLeftOrRightSide;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest{PinsToDrive}"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:DISCONNECT_FROM_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
            __Block[1] = {
                __Title = Block1;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FocusCalibration;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    LevelsSetup = __Expression { __String = "&EasyLev"; }
                    TestPins = __Expression { __String = "PinsToTest+PinsToDrive"; }
                    CalibrationType = __Expression { __String = "FOCUS_CAL_TYPE_ENUM:CALIBRATE_FIXTURE"; }
                    CalibrationObject = __Expression { __String = "'TesterSPC_DMD_VLSI_Norm_Cal'"; }
                    CalibrationFile = __Expression { __String = "if(DibPartNumber=1491 OR DibPartNumber=1500,'TesterSPC_DMD_VLSI_Norm_Cal',if(DibPartNumber=1493 OR DibPartNumber=1502,'TesterSPC_Slot2Slot_DMD_VLSI_Norm_Cal','TesterSPC_Mod2Mod_DMD_VLSI_Norm_Cal'))"; }
                    LoadFromFile = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __Node Fail_55 {
        __XCoord = (148,228);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Fail;
    }
    __TestGroup TestForPEC_HV_HS_NoPrint_56 {
        __XCoord = (26,96);
        __Port[0] {
            __PortPosition = 167;
        }
        __Port[1] {
            __PortPosition = 87;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSPEC = __Expression { __Type = INTEGER; }
            DCSPEC = __Expression { __Type = INTEGER; }
        }
        __TestID = "7000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = TestForPEC_HV_HS_NoPrint_56;
    __PortConnections {
        SPCFocusCal __Port[1] = Fail_55;
        TestForPEC_HV_HS_NoPrint_56 __Port[0] = Fail_55;
        TestForPEC_HV_HS_NoPrint_56 __Port[1] = SPCFocusCal;
    }
}

__SubFlow MyInit {
    __TestGroup DisplayHead {
        __XCoord = (273,51);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 270;
        __TestID = "2000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR .Result = TM_RESULT:TM_NOTEST"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup ConnectUp {
        __XCoord = (420,52);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 270;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
        }
        __TestID = "\'5\'";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __TestGroup TestForPEC_HV_HS_NoPrint_65 {
        __XCoord = (125,53);
        __Port[0] {
            __PortPosition = 167;
        }
        __Port[1] {
            __PortPosition = 87;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = TestForPEC_HV_HS_NoPrint_65;
    __PortConnections {
        DisplayHead __Port[0] = ConnectUp;
        TestForPEC_HV_HS_NoPrint_65 __Port[1] = DisplayHead;
    }
}

__SubFlow MyPowDn {
    __TestGroup DisplayEnd {
        __XCoord = (235,182);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR .Result = TM_RESULT:TM_NOTEST"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup UnConnect {
        __XCoord = (376,54);
        __Port[0] {
            __PortPosition = 90;
        }
        __InputPosition = 270;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
        }
        __TestID = "\'6\'";
        __Exec = __Test {
            __Mask[0] = DCMASK;
            __Mask[1] = ACMASK;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:DISCONNECT_FROM_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __TestGroup TestForPEC_HV_HS_NoPrint_74 {
        __XCoord = (100,55);
        __Port[0] {
            __PortPosition = 91;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = TestForPEC_HV_HS_NoPrint_74;
    __PortConnections {
        DisplayEnd __Port[0] = UnConnect;
        TestForPEC_HV_HS_NoPrint_74 __Port[0] = UnConnect;
        TestForPEC_HV_HS_NoPrint_74 __Port[1] = DisplayEnd;
    }
}

__SubFlow MyStartFlow {
    __Node Pass_94 {
        __XCoord = (576,353);
        __InputPosition = 357;
        __TestID = "\'2\'";
        __Exec = Pass;
    }
    __Node Fail_95 {
        __XCoord = (260,329);
        __InputPosition = 2;
        __TestID = "\'3\'";
        __Exec = Fail;
    }
    __TestGroup TestForPEC_HV_HS {
        __XCoord = (65,176);
        __Port[0] {
            __PortPosition = 165;
        }
        __Port[1] {
            __PortPosition = 105;
        }
        __InputPosition = 271;
        __TestID = "4000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS "; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup SanityCheck_Test {
        __XCoord = (210,153);
        __Port[0] {
            __PortPosition = 158;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 284;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.EdgeSearchLev"; __Type = INTEGER; }
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.FunctionalCheck"; __Type = INTEGER; }
        }
        __TestID = "8000000";
        __Exec = __Test {
            __Mask[0] = ACMASK;
            __Mask[1] = DCMASK;
            __Mask[2] = DutSpecificMask;
            __Entry[0] = EasyLev;
            __Entry[1] = SanityCheckPatSeq;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS OR .Result = TM_RESULT:TM_NOTEST"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "skip(TRUE->BooleanB->BooleanC->BooleanD->BooleanE,SetCounter(0,0),SetCounter(1,0),SetCounter(2,0),SetCounter(3,0),SetCounter(6,0),SetCounter(7,0),SetCounter(8,0),SetCounter(9,0),Array(0s)->SitesMergedArray5->SitesMergedArray6->SitesMergedArray7->SitesMergedArray8)"; }
            __PortAction[1] = __Expression { __String = "skip(TRUE->BooleanB->BooleanC->BooleanD->BooleanE,SetCounter(0,0),SetCounter(1,0),SetCounter(2,0),SetCounter(3,0),SetCounter(6,0),SetCounter(7,0),SetCounter(8,0),SetCounter(9,0))"; }
            __Block[0] = {
                __Title = BoardIDCheck;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXC::BoardIDTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "400"; }
                    IDSelect = __Expression { __String = "DUT_BOARD_IDPROM:DUT_BOARD_MAIN"; }
                    PartPrefixEnable = __Expression { __String = "TRUE"; }
                    PartPrefixLowLimit = __Expression { __String = "948"; }
                    PartPrefixHighLimit = __Expression { __String = "974"; }
                    PartPrefixSimulatedMeasurement = __Expression { __String = "974"; }
                    PartNumberEnable = __Expression { __String = "TRUE"; }
                    PartNumberLowLimit = __Expression { __String = "DibPartNumber"; }
                    PartNumberHighLimit = __Expression { __String = "DibPartNumber"; }
                    PartNumberSimulatedMeasurement = __Expression { __String = "DibPartNumber"; }
                    VariationEnable = __Expression { __String = "FALSE"; }
                    RevisionEnable = __Expression { __String = "FALSE"; }
                    SerialEnable = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
            __Block[1] = {
                __Title = Block3;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXCapps::myMarginSearch;
                    DebugLevel = __Expression { __String = "1"; }
                    PrintOut = __Expression { __String = "FALSE"; }
                    PatternName = __Expression { __String = "TG1_Thread"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    SpecParameter = __Expression { __String = "&LH_StrobeEvent"; }
                    TargetValue = __Expression { __String = "TG1_DriveEvent"; }
                    StartValue = __Expression { __String = "TG1_DriveEvent*0.5"; }
                    StopValue = __Expression { __String = "TG1_DriveEvent*2"; }
                    NumSteps = __Expression { __String = "256"; }
                }
            }
            __Block[2] = {
                __Title = Block2;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXCapps::myBinaryEdgeSearch;
                    DebugLevel = __Expression { __String = "0"; }
                    PatternName = __Expression { __String = "TG3_Thread"; }
                    DrivePins = __Expression { __String = "PinsToDrive"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TargetValue = __Expression { __String = "LH_StrobeEvent"; }
                    SpecParameter = __Expression { __String = "&TG3_DriveEvent"; }
                    MinValue = __Expression { __String = "RisingEdgeDelta.Min"; }
                    MaxValue = __Expression { __String = "RisingEdgeDelta.Max"; }
                    MaxRes = __Expression { __String = "350ps/8"; }
                    NumSteps = __Expression { __String = "NumSteps/4"; }
                }
            }
            __Block[3] = {
                __Title = SetHistogramAxisParameters;
                __TestMethod {
                    __Name = LTXCapps::ChangeSpcHistogramParameters;
                    NumBins = __Expression { __String = "SpcNumBins"; }
                    BinValue = __Expression { __String = "SpcBinValue"; }
                    MaxBinValue = __Expression { __String = "SpcMaxValue"; }
                    MinBinValue = __Expression { __String = "SpcMinValue"; }
                }
            }
            __Block[4] = {
                __Title = FunctionalSanityCheckTG1;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "Enable_TG1 "; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG1_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "0"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                    CharacterizationObject = __Expression { __String = "&TG1_EdgeMargin"; }
                }
            }
            __Block[5] = {
                __Title = FunctionalSanityCheckTG2;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "Enable_TG2 AND FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG2_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "100"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[6] = {
                __Title = FunctionalSanityCheckTG3;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "Enable_TG3"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG3_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "200"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[7] = {
                __Title = FunctionalSanityCheckTG4;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "Enable_TG4 AND FALSE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PinsToTest"; }
                    TestPatterns = __Expression { __String = "TG4_Thread"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    MinorID = __Expression { __String = "300"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                    CharacterizationObject = __Expression { __String = "&TG4_EdgeMargin"; }
                }
            }
            __Block[8] = {
                __Title = CreateLogFile;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::CreateCustomLogFile;
                }
            }
            __Block[9] = {
                __Title = StartLogFileHeader;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::CustomPrintHeader;
                }
            }
        }
    }
    __Node EdgeSearch_SubFlow_408 {
        __XCoord = (355,162);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 195;
        }
        __InputPosition = 183;
        __TestID = "";
        __Exec = EdgeSearch_SubFlow;
    }
    __TestGroup PrintCompositeHistograms {
        __XCoord = (519,180);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 195;
        __SpecPairs {
            DutSpecificSpec = __Expression { __String = "DutSpecificSpec.DriveRight"; __Type = INTEGER; }
        }
        __TestID = "TRUE";
        __Exec = __Test {
            __Mask[0] = DutSpecificMask;
            __Mask[1] = ACMASK;
            __PortExpression[0] = __Expression { __String = "TRUE"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = MergeSiteDataIntoScalarHistogram;
                __TestMethod {
                    __Name = LTXCapps::mMergeSiteDataIntoScalarHistogram;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = FloatArray;
                        __ArrayOf = ScalarArray;
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            FloatArray = __Expression { __String = "ResultsArray17"; }
                            ScalarArray = __Expression { __String = "#->SitesMergedArray1"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            FloatArray = __Expression { __String = "ResultsArray18"; }
                            ScalarArray = __Expression { __String = "#->SitesMergedArray2"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            FloatArray = __Expression { __String = "ResultsArray19"; }
                            ScalarArray = __Expression { __String = "#->SitesMergedArray3"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            FloatArray = __Expression { __String = "ResultsArray20"; }
                            ScalarArray = __Expression { __String = "#->SitesMergedArray4"; __Mode = Output; }
                        }
                    }
                    OverAllMax = __Expression { __String = "#->OverAllMax"; __Mode = Output; }
                }
            }
            __Block[1] = {
                __Title = PrintHistogram;
                __EnableExpression = __Expression { __String = "TRUE OR NOT (GetCounter(1) < MaxEdgeSteps) AND NOT (GetCounter(2)<MaxEdgeSteps) AND NOT (GetCounter(0)<(MaxPeriodSteps-1)) AND NOT (GetCounter(9)>0)"; }
                __TestMethod {
                    __Name = LTXCapps::mPrintHistogram;
                    NumBins = __Expression { __String = "SpcNumBins"; }
                    BinValue = __Expression { __String = "SpcBinValue"; }
                    MinBinValue = __Expression { __String = "SpcMinValue"; }
                    MaxBinValue = __Expression { __String = "SpcMaxValue"; }
                    PercentIncr = __Expression { __String = "max(Array(SpcPercentIncr,round(OverAllMax/256,1)))"; }
                    BinIncr = __Expression { __String = "SpcBinIncr"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = HistogramArray;
                        __ArrayOf = Title;
                        __ArrayOf = IsScalar;
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            HistogramArray = __Expression { __String = "ResultsArray17"; }
                            Title = __Expression { __String = "'DriveRight Global Histogram'"; }
                            IsScalar = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            HistogramArray = __Expression { __String = "ResultsArray18"; }
                            Title = __Expression { __String = "'DriveLeft Global Histogram'"; }
                            IsScalar = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            HistogramArray = __Expression { __String = "ResultsArray19"; }
                            Title = __Expression { __String = "'CompareLeft Global Histogram'"; }
                            IsScalar = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            HistogramArray = __Expression { __String = "ResultsArray20"; }
                            Title = __Expression { __String = "'CompareRight Global Histogram'"; }
                            IsScalar = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
            __Block[2] = {
                __Title = ListSitesActiveString;
                __Value = __Expression { __String = "#->SitesActiveString"; __Mode = Output; }
                __TestMethod {
                    __Name = LTXCapps::SitesActive;
                }
            }
            __Block[3] = {
                __Title = PrintHistogramSitesMerged;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXCapps::mPrintHistogram;
                    NumBins = __Expression { __String = "SpcNumBins"; }
                    BinValue = __Expression { __String = "SpcBinValue"; }
                    MinBinValue = __Expression { __String = "SpcMinValue"; }
                    MaxBinValue = __Expression { __String = "SpcMaxValue"; }
                    PercentIncr = __Expression { __String = "SpcPercentIncr*(strlen(SitesActiveString)+2)/3*10"; }
                    BinIncr = __Expression { __String = "SpcBinIncr"; }
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = HistogramArray;
                        __ArrayOf = Title;
                        __ArrayOf = IsScalar;
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            HistogramArray = __Expression { __String = "SitesMergedArray1"; }
                            Title = __Expression { __String = "strcat('Composite: DriveRight Global Histogram: Site(s): ',SitesActiveString)"; }
                            IsScalar = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            HistogramArray = __Expression { __String = "SitesMergedArray2"; }
                            Title = __Expression { __String = "strcat('Composite: DriveLeft Global Histogram: Site(s): ',SitesActiveString)"; }
                            IsScalar = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            HistogramArray = __Expression { __String = "SitesMergedArray3"; }
                            Title = __Expression { __String = "strcat('Composite: CompareLeft Global Histogram: Site(s): ',SitesActiveString)"; }
                            IsScalar = __Expression { __String = "TRUE"; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            HistogramArray = __Expression { __String = "SitesMergedArray4"; }
                            Title = __Expression { __String = "strcat('Composite: CompareRight Global Histogram: Site(s): ',SitesActiveString)"; }
                            IsScalar = __Expression { __String = "TRUE"; }
                        }
                    }
                }
            }
            __Block[4] = {
                __Title = MergeSiteData;
                __TestMethod {
                    __Name = LTXCapps::mMergeSitesToScalar;
                    __ArrayOfGroup {
                        __ArrayOf = RowEnable;
                        __ArrayOf = InputArray;
                        __ArrayOf = OutputArray;
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            InputArray = __Expression { __String = "SitesMergedArray5"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray9"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            InputArray = __Expression { __String = "SitesMergedArray6"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray10"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            InputArray = __Expression { __String = "SitesMergedArray7"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray11"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            InputArray = __Expression { __String = "SitesMergedArray8"; }
                            OutputArray = __Expression { __String = "#->SitesMergedArray12"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[5] = {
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
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            RowComment = __Expression { __String = "'CompositDriveRight'"; }
                            MeasuredResultsArray = __Expression { __String = "SitesMergedArray9"; }
                            RowMean = __Expression { __String = "#->ResultsArray1[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray1[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray1[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray1[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray1[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            RowComment = __Expression { __String = "'CompositDriveLeft'"; }
                            MeasuredResultsArray = __Expression { __String = "SitesMergedArray10"; }
                            RowMean = __Expression { __String = "#->ResultsArray2[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray2[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray2[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray2[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray2[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            RowComment = __Expression { __String = "'CompositCompareRight'"; }
                            MeasuredResultsArray = __Expression { __String = "SitesMergedArray11"; }
                            RowMean = __Expression { __String = "#->ResultsArray3[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray3[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray3[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray3[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray3[4]"; __Mode = Output; }
                        }
                        __Row  {
                            RowEnable = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            RowComment = __Expression { __String = "'CompositCompareLeft'"; }
                            MeasuredResultsArray = __Expression { __String = "SitesMergedArray12"; }
                            RowMean = __Expression { __String = "#->ResultsArray4[0]"; __Mode = Output; }
                            RowMin = __Expression { __String = "#->ResultsArray4[1]"; __Mode = Output; }
                            RowMax = __Expression { __String = "#->ResultsArray4[2]"; __Mode = Output; }
                            RowStandardDeviation = __Expression { __String = "#->ResultsArray4[3]"; __Mode = Output; }
                            RowCpk = __Expression { __String = "#->ResultsArray4[4]"; __Mode = Output; }
                        }
                    }
                }
            }
            __Block[6] = {
                __Title = PrintStatsTableHeader;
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
                            A_String = __Expression { __String = "'Comment '"; }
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
            __Block[7] = {
                __Title = PrintToLogFile;
                __TestMethod {
                    __Name = LTXCapps::mCustomPrintScalarData;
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
                            EnableRow = __Expression { __String = "EnableNormDrive AND EnableDriveRight"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "'CompositDriveRight'"; }
                            Mean = __Expression { __String = "ResultsArray1[0]"; }
                            Min = __Expression { __String = "ResultsArray1[1]"; }
                            Max = __Expression { __String = "ResultsArray1[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray1[3]"; }
                            Cpk = __Expression { __String = "ResultsArray1[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "EnableNormDrive AND EnableDriveLeft"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "'CompositDriveLeft'"; }
                            Mean = __Expression { __String = "ResultsArray2[0]"; }
                            Min = __Expression { __String = "ResultsArray2[1]"; }
                            Max = __Expression { __String = "ResultsArray2[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray2[3]"; }
                            Cpk = __Expression { __String = "ResultsArray2[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "EnableNormCompare AND EnableDriveLeft"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "'CompositCompareRight'"; }
                            Mean = __Expression { __String = "ResultsArray3[0]"; }
                            Min = __Expression { __String = "ResultsArray3[1]"; }
                            Max = __Expression { __String = "ResultsArray3[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray3[3]"; }
                            Cpk = __Expression { __String = "ResultsArray3[4]"; }
                        }
                        __Row  {
                            EnableRow = __Expression { __String = "EnableNormCompare AND EnableDriveRight"; }
                            DataLog = __Expression { __String = "PrintToDataLog"; }
                            Comment = __Expression { __String = "'CompositCompareLeft'"; }
                            Mean = __Expression { __String = "ResultsArray4[0]"; }
                            Min = __Expression { __String = "ResultsArray4[1]"; }
                            Max = __Expression { __String = "ResultsArray4[2]"; }
                            StandardDeviation = __Expression { __String = "ResultsArray4[3]"; }
                            Cpk = __Expression { __String = "ResultsArray4[4]"; }
                        }
                    }
                }
            }
            __Block[8] = {
                __Title = Block5;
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
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "strcat('Passing Sites: ',SitesActiveString)"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'Total Test Time: '"; }
                            Variable = __Expression { __String = "TestTimeEstimateInMinutes.Max"; }
                            Delimeter = __Expression { __String = "' '"; }
                            DoEndLine = __Expression { __String = "FALSE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                        __Row  {
                            A_String = __Expression { __String = "'minutes'"; }
                            Delimeter = __Expression { __String = "''"; }
                            DoEndLine = __Expression { __String = "TRUE"; }
                            PrintBySite = __Expression { __String = "FALSE"; }
                        }
                    }
                }
            }
        }
    }
    __StartNode = TestForPEC_HV_HS;
    __PortConnections {
        TestForPEC_HV_HS __Port[0] = Fail_95;
        TestForPEC_HV_HS __Port[1] = SanityCheck_Test;
        SanityCheck_Test __Port[0] = EdgeSearch_SubFlow_408;
        SanityCheck_Test __Port[1] = Fail_95;
        EdgeSearch_SubFlow_408 __Port[0] = PrintCompositeHistograms;
        EdgeSearch_SubFlow_408 __Port[1] = Fail_95;
        PrintCompositeHistograms __Port[0] = Pass_94;
    }
    __Background {
        __String = "Abort if PECHV or PECHS found";
        __Data = (0,0,0,102,0,0,22,0,0,6,0,0,1,0,0,0);
    }
    __Background {
        __String = "Set ResetToZeroBool True";
        __Data = (0,0,183,133,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}
__Flow myMainFlow {
    OnStart = MyStartFlow;
    OnLoad = My_loadFlow;
    OnReset = evDefaultReset;
    OnPowerDown = MyPowDn;
    OnInitFlow = MyInit;
    UsrCal = MyFocusCal;
    __LoopNotify = __False;
}
