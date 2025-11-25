Unison:U0.1:S4.3;
__LimitTable LimitTable_1 {
    __CSVFile = "limit.csv";
    __GBSetting = __Off;
    __LimitDefault {
        __Increment = __None;
    }
    __FileHeader {
        __Name = "FileHeader Name";
        __LimitType = "FileHeader LimitType";
        __Revision = "Revision 1.0";
        __Date = "Sep 1, 2010";
        __Comment = "FileHeader Comment";
    }
    __LimitStruct 10 {
        __Units = "mA";
        __DlogText = "DlogText 10";
        __Name = Name_10;
        __SimulateValue = __Expression { __String = "1.0"; }
        __Increment = __None;
        __ArrayEnd = __True;
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
            __Bin = BadDUT;
        }
    }
    __LimitStruct 20 {
        __SimulateValue = __Expression { __String = "1.5"; }
        __Name = Name_20;
        __Increment = __TestNumber;
        __ArrayEnd = __False;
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
        }
    }
}
__LimitTable LT2 {
    __GBSetting = __Off;
    __FileHeader {
        __BinPriority = __SoftBin;
        __QAKeepProductionPassBin = __False;
        __QALimitsRequired = __False;
        __QASampleAllSites = __False;
        __ImprovedUnitScaling = __True;
    }
}
__LimitTable LT3 {
    __GBSetting = __Off;
}
__BinMap MainBinMap {
    __Bin GoodDUT = 1;
    __Bin BadDUT = 2;
    __Bin Bin_4 = 3;
    __Bin Bin_101 = 4;
    __Bin Bin_10 = 5;
    __Bin evResetBin = 0;
}
__Bin GoodDUT {
    __Number = 1000;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BadDUT {
    __Number = 2000;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Bin_4 {
    __Number = 4;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Bin_101 {
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Bin_10 {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow StartFlow {
}
__SubFlow QAFlow {
}
__SubFlow QAFlow2 {
}
__Flow MainFlow {
    OnStart = StartFlow;
}
