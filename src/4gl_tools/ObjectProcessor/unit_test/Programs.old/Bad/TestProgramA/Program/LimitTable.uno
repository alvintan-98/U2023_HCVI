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
__SubFlow LimitSubFlow_1 {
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
        __QASubFlow = LimitSubFlow_1;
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
        __Units = "A";
        __DlogText = "dlog message 1";
        __Name = LimitStructOutsideAGroup;
        __SimulateValue = __Expression { __String = "160"; }
        __ArrayEnd = __True;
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
    __Group "FirstGroup" {
        __LimitStruct 2 {
            __Units = "S";
            __DlogText = "dlog message 2";
            __Name = LimitStruct2InFirstGroup;
            __SimulateValue = __Expression { __String = "180"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "130"; }
                __HighLimit = __Expression { __String = "230"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 3 {
            __Units = "Hz";
            __Limits[0] {
                __LowLimit = __Expression { __String = "100"; }
                __HighLimit = __Expression { __String = "200"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 4 {
            __Units = "A";
            __DlogText = "dlog message 3";
            __Name = LimitStruct4InFirstGroup;
            __SimulateValue = __Expression { __String = "190"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "140"; }
                __HighLimit = __Expression { __String = "240"; }
                __Bin = LimitBin_1;
            }
        }
    }
    __Group "SecondGroup" {
        __LimitStruct 5 {
            __Units = "S";
            __DlogText = "dlog message 2";
            __SimulateValue = __Expression { __String = "180"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "130"; }
                __HighLimit = __Expression { __String = "230"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 6 {
            __Units = "Hz";
            __Limits[0] {
                __LowLimit = __Expression { __String = "100"; }
                __HighLimit = __Expression { __String = "200"; }
                __Bin = LimitBin_1;
            }
        }
        __LimitStruct 7 {
            __Units = "Hz";
            __SimulateValue = __Expression { __String = "190"; }
            __Increment = __TestNumber;
            __Limits[0] {
                __LowLimit = __Expression { __String = "140"; }
                __HighLimit = __Expression { __String = "240"; }
                __Bin = LimitBin_1;
            }
            __Limits[1] {
                __LowLimit = __Expression { __String = "141"; }
                __HighLimit = __Expression { __String = "241"; }
            }
            __QALimits {
                __LowLimit = __Expression { __String = "200"; }
                __HighLimit = __Expression { __String = "300"; }
            }
        }
    }
}
__LimitTable LimitTable2 {
    __CSVFile = "../Limits/LimitTable.csv";
    __CSVFile = __Expression { __String = "../Limits/LimitTable.csv"; }
    __GBSetting = __Off;
    __FileHeader {
    }
    __FileHeader {
    }
}
__LimitTable LimitTable5 { // old syntax
    __Group "LimitGrp_2" {
        __LimitStruct 200 {
            __LowLimit = __Expression { __String = "-0.1"; }
            __DlogText = "LimitStruct 200 DlogText";
        }
    }
}
__LimitTable LimitTable3 {
    __CSVFile = __Expression { __String = "../Limits/LimitTable.csv"; }
    __CSVFile = "../Limits/LimitTable.csv";
    __LimitDefault {
        __Units = "Hz";
        __Limits[0] {
            __LowLimit = __Expression { __String = "100"; }
            __HighLimit = __Expression { __String = "200"; }
            __LowLimit = __Expression { __String = "100"; }
            __HighLimit = __Expression { __String = "200"; }
            __Bin = LimitBin_1;
            __Bin = LimitBin_1;
        }
    }
    __FileHeader {
        __Name = "MyFileHeader";
        __LimitType = "MyFileType";
        __Revision = "MyRevision";
        __Date = "MyDate";
        __Comment = "MyComment";
        __Name = "MyFileHeader";
        __LimitType = "MyFileType";
        __Revision = "MyRevision";
        __Date = "MyDate";
        __Comment = "MyComment";
        __QASubFlow = LimitSubFlow_1;
        __QADefaultBin = LimitBin_1;
        __QASampleBin = LimitBin_2;
        __QAStartAfter = -1;
        __QAInterval = -2;
        __QAStopAfter = -3;
        __QARetestCount = -4;
        __QASubFlow = LimitSubFlow_1;
        __QADefaultBin = LimitBin_1;
        __QASampleBin = LimitBin_2;
        __BinPriority = __ExecutionOrder;
        __BinPriority = __ExecutionOrder;
    }
    __Group "FirstGroup" {
        __LimitStruct 2 {
            __Units = "S";
            __Units = "S";
            __DlogText = "dlog message 2";
            __DlogText = "dlog message 2";
            __ArrayEnd = __True;
            __ArrayEnd = __True;
            __Privacy = PublicFail;
            __Name = LimitStruct2InFirstGroup;
            __Name = LimitStruct2InFirstGroup;
            __SimulateValue = __Expression { __String = "160"; }
            __SimulateValue = __Expression { __String = "160"; }
            __Increment = __TestNumber;
            __Increment = __TestNumber;
            __QALimits {
                __LowLimit = __Expression { __String = "120"; }
                __HighLimit = __Expression { __String = "220"; }
                __Bin = LimitBin_1;
            }
            __QALimits {
                __LowLimit = __Expression { __String = "120"; }
                __HighLimit = __Expression { __String = "220"; }
                __Bin = LimitBin_1;
            }
            __Limits[0] {
                __LowLimit = __Expression { __String = "130"; }
                __HighLimit = __Expression { __String = "230"; }
                __Bin = LimitBin_1;
            }
        }
    }
    __GBSetting = __Off;
}

