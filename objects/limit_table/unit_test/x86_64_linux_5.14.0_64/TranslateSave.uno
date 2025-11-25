Unison:SyntaxRevision6.430000;
__LimitTable LimitTable_1 {
    __GBSetting = __Off;
    __LimitDefault {
    }
    __FileHeader {
        __Name = "FileHeader Name";
        __LimitType = "FileHeader LimitType";
        __Revision = "Revision 1.0";
        __Date = "Sep 1, 2010";
        __Comment = "FileHeader Comment";
        __BinPriority = __ExecutionOrder;
        __QAKeepProductionPassBin = __True;
        __QALimitsRequired = __False;
        __QASampleAllSites = __False;
    }
    __LimitStruct 10 {
        __Units = "mA";
        __DlogText = "DlogText 10";
        __Name = Name_10;
        __SimulateValue = __Expression { __String = "1.0"; }
        __ArrayEnd = __True;
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
            __Bin = BadDUT;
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
