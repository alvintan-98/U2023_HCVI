Unison:SyntaxRevision6.430000;
__LimitTable LimitTable_Multi {
    __GBSetting = __Off;
    __LimitDefault {
        __Limits[0] {
            __HighLimit = __Expression { __String = "3.0"; }
        }
    }
    __FileHeader {
        __Name = "FileHeader Name";
        __LimitType = "FileHeader LimitType";
        __Revision = "Revision 1.0";
        __Date = "Sep 1, 2010";
        __Comment = "FileHeader Comment";
        __DowngradingEnable = __True;
        __BinPriority = __SoftBin;
        __SamplingEnable = __True;
        __SkippingEnable = __True;
        __QAEnable = __True;
        __QASubFlow = QAFlow;
        __QADefaultBin = GoodDUT;
        __QASampleBin = BadDUT;
        __QAStartAfter = 100;
        __QAInterval = 1000;
        __QAStopAfter = 100;
        __QARetestCount = 10;
        __QAKeepProductionPassBin = __False;
        __QALimitsRequired = __False;
        __QASampleAllSites = __True;
    }
    __LimitStruct 10 {
        __Units = "mA";
        __DlogText = "DlogText 10";
        __Name = Name_10;
        __SimulateValue = __Expression { __String = "1.0"; }
        __ArrayEnd = __True;
        __SkippingEnable = __True;
        __SamplingEnable = __True;
        __SamplingStartAfter = 100;
        __SamplingInterval = 10;
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
            __Bin = BadDUT;
        }
        __Limits[1] {
            __LowLimit = __Expression { __String = "0.0"; }
            __HighLimit = __Expression { __String = "1.0"; }
            __Bin = Bin_4;
        }
        __Limits[2] {
            __LowLimit = __Expression { __String = "0.3"; }
            __HighLimit = __Expression { __String = "0.8"; }
            __Bin = GoodDUT;
        }
        __QALimits {
            __LowLimit = __Expression { __String = "0.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
            __Bin = GoodDUT;
        }
    }
    __LimitStruct 20 {
        __Name = Name_20;
        __SimulateValue = __Expression { __String = "1.5"; }
        __Increment = __TestNumber;
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "3"; }
        }
    }
    __Group "LimitGrp_1" {
        __LimitStruct 100 {
            __Units = "uA";
            __DlogText = "DlogText 100";
            __Name = Name_100;
            __SimulateValue = __Expression { __String = "1.0"; }
            __Limits[0] {
                __LowLimit = __Expression { __String = "-1.0"; }
                __HighLimit = __Expression { __String = "2.0"; }
                __Bin = BadDUT;
            }
        }
        __LimitStruct 101 {
            __Limits[0] {
                __HighLimit = __Expression { __String = "2.1"; }
                __Bin = BadDUT;
            }
            __Limits[2] {
                __HighLimit = __Expression { __String = "1.1"; }
                __Bin = Bin_4;
            }
        }
    }
    __Group "LimitGrp_2" {
        __LimitStruct 200 {
            __Units = "mA";
            __DlogText = "DlogText 200";
            __Name = Name_200;
            __SimulateValue = __Expression { __String = "0.1"; }
            __Increment = __LimitStruct;
            __Limits[0] {
                __LowLimit = __Expression { __String = "-0.1"; }
                __HighLimit = __Expression { __String = "0.2"; }
            }
            __QALimits {
                __LowLimit = __Expression { __String = "0.0"; }
                __HighLimit = __Expression { __String = "1.0"; }
                __Bin = GoodDUT;
            }
        }
    }
}
__LimitTable LimitTable_Empty {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __ExecutionOrder;
        __QAKeepProductionPassBin = __True;
        __QALimitsRequired = __False;
        __QASampleAllSites = __False;
    }
}
__LimitTable LimitTable_MIU_Testing {
    __GBSetting = __Off;
    __LimitDefault {
        __Limits[0] {
            __HighLimit = __Expression { __String = "3.0"; }
        }
    }
    __FileHeader {
        __Name = "MIU Header Name";
        __LimitType = "MIU Header LimitType";
        __Revision = "Revision 2.0";
        __Comment = "MIU Header Comment";
        __DowngradingEnable = __True;
        __BinPriority = __SoftBin;
        __SamplingEnable = __True;
        __SkippingEnable = __True;
        __QAEnable = __True;
        __QASubFlow = QAFlow;
        __QADefaultBin = GoodDUT;
        __QAStartAfter = 100;
        __QAInterval = 1000;
        __QAStopAfter = 100;
        __QAKeepProductionPassBin = __False;
        __QALimitsRequired = __False;
        __QASampleAllSites = __True;
    }
}
