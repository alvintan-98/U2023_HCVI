Unison:SyntaxRevision1909.3;
__Bin LimitBin_1 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin LimitBin_2 {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__LimitTable LimitTable1 {
    __Comment = "A LimitTable object comment in AB";
    __GBSetting = __Off;
    __LimitDefault {
        __Units = "Hz";
        __Limits[0] {
            __LowLimit = __Expression { __String = "100"; }
            __HighLimit = __Expression { __String = "200"; }
            __Bin = LimitBin_1;
        }
    }
    __FileHeader {
        __Name = "MyFileHeader";
        __LimitType = "MyFileType";
        __Revision = "MyRevision";
        __Date = "MyDate";
        __Comment = "MyComment";
        __DowngradingEnable = __True;
        __BinPriority = __ExecutionOrder;
        __SamplingEnable = __True;
        __SkippingEnable = __True;
        __QAEnable = __True;
        __QADefaultBin = LimitBin_1;
        __QASampleBin = LimitBin_2;
        __QAStartAfter = 11;
        __QAInterval = 111;
        __QAStopAfter = 1111;
        __QARetestCount = 11111;
        __QAKeepProductionPassBin = __True;
        __QALimitsRequired = __False;
        __QASampleAllSites = __False;
    }
    __LimitStruct 10 {
        __Units = "mA";
        __DlogText = "DlogText 10";
        __Name = Name_10;
        __SimulateValue = __Expression { __String = "160"; }
        __ArrayEnd = __True;
        __Privacy = Public;
        __Limits[0] {
            __LowLimit = __Expression { __String = "110"; }
            __HighLimit = __Expression { __String = "210"; }
            __Bin = LimitBin_1;
        }
        __QALimits {
            __LowLimit = __Expression { __String = "120"; }
            __HighLimit = __Expression { __String = "220"; }
            __Bin = LimitBin_1;
        }
    }
}

__SubFlow MainFlow_Hi6421V520_OnLoad {
    __TestGroup OnLoadConnections {
        __Comment = " new SpecPairs, new contOnFail, missing AOG, missing Block ";
        __Privacy = Private;
        __XCoord = (80,80);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "9000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Privacy = Public;
                __Title = SupplyConnections_1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "allDps"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
            __Block[1] = {
                __Privacy = Private;
                __Title = SupplyConnections_2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "allVis"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
}