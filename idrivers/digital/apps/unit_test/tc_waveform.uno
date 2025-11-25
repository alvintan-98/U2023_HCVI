Unison:SyntaxRevision6.310000;
__WaveformTable MSDI_TS01 {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_Formats = __Expression { __String = "AllIns"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllOuts"; __Type = PIN; }
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllIns"; __Type = PIN; }
    __AliasMap LTXC_MSDMap = __Expression { __String = "AllOuts"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W0_per*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X, -;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "W0_ot2"; __Type = s; },
            __Expression { __String = "W0_ot8"; __Type = s; }
        }
    }
    __Row TSR2 {
        __Alias = L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_ct5"; __Type = s; }
        }
        __SubRow TSR2_0 {
            __Pins = __Expression { __String = "P000"; __Type = PIN; }
            __Compare Edge {
                __Expression { __String = "W0_ct5+0nS"; __Type = s; }
            }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, M, V, X, -;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = ".T0*.05+.C0*.025"; __Type = s; },
            __Expression { __String = ".T0*.10+.C0*.05"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = ".T0*.05+.C0*.025"; __Type = s; },
            __Expression { __String = "W0_nt6"; __Type = s; }
        }
    }
}
__WaveformTable VLSI_TS01 {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_Formats = __Expression { __String = "AllIns"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllOuts"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllBids"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_DigMap = __Expression { __String = "AllIns"; __Type = PIN; }
    __AliasMap LTXC_DigMap = __Expression { __String = "AllOuts"; __Type = PIN; }
    __AliasMap LTXC_DigMap = __Expression { __String = "AllBids"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W0_per*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "W0_ot2"; __Type = s; },
            __Expression { __String = "W0_ot8"; __Type = s; }
        }
        __Compare Mask {
        }
         __SubRow TSR1_7 {
            __Pins = __Expression { __String = "P015"; __Type = PIN; }
            __Drive RO {
                ,
                __Expression { __String = "60ns"; __Type = s; }
            }
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_ct5"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W0_nt1"; __Type = s; },
            __Expression { __String = "W0_nt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W0_nt1"; __Type = s; },
            __Expression { __String = "W0_nt6"; __Type = s; }
        }
    }
}
__WaveformTable TS02 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W1_per*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "W1_ot2"; __Type = s; },
            __Expression { __String = "W1_ot8"; __Type = s; }
        }
        __Compare Mask {
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_ct5"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, On, Data }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "W1_nt1"; __Type = s; },
                __DriveData = __Expression { __String = "W1_nt2"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, Off, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "W1_nt1"; __Type = s; },
                __CompareData = __Expression { __String = "W1_nt6"; __Type = s; }
            }
        }
    }
}
__WaveformTable VLSI_SCAN_TS01 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "W1_ot2"; __Type = s; },
            __Expression { __String = "W1_ot8"; __Type = s; }
        }
        __Compare Mask {
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_ct5"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W1_nt1"; __Type = s; },
            __Expression { __String = "W1_nt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W1_nt1"; __Type = s; },
            __Expression { __String = "W1_nt6"; __Type = s; }
        }
    }
}
__WaveformTable VLSI_SCAN_TS02 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W1_per*3"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W1_per*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "W1_ot2*3"; __Type = s; },
            __Expression { __String = "W1_ot8*3"; __Type = s; }
        }
        __Compare Mask {
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_ct5*3"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W1_nt1*3"; __Type = s; },
            __Expression { __String = "W1_nt2*3"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W1_nt1*3"; __Type = s; },
            __Expression { __String = "W1_nt6*3"; __Type = s; }
        }
    }
}
__WaveformTable TS01_Input_Pattern {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_Formats = __Expression { __String = "AllIns"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllOuts"; __Type = PIN; }
    __FormatSet LTXC_Formats = __Expression { __String = "AllBids"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_DigMap = __Expression { __String = "AllIns"; __Type = PIN; }
    __AliasMap LTXC_DigMap = __Expression { __String = "AllOuts"; __Type = PIN; }
    __AliasMap LTXC_DigMap = __Expression { __String = "AllBids"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "W0_per*2"; __Type = ANY_REAL; }
    __Row TSR1 {
        __Alias = 0, 1, X;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "W0_ot1"; __Type = s; },
            __Expression { __String = "W0_ot2"; __Type = s; },
            __Expression { __String = "W0_ot8"; __Type = s; }
        }
        __Compare Mask {
            __Expression { __String = "W0_ot1"; __Type = s; }
        }
    }
    __Row TSR2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_ct5"; __Type = s; }
        }
    }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W0_nt1"; __Type = s; },
            __Expression { __String = "W0_nt2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W0_nt1"; __Type = s; },
            __Expression { __String = "W0_nt6"; __Type = s; }
        }
    }
}
__AliasMap PatGroup_NRZ_RZ_RO_SBC_PBC_RTC_Map {
    __Group {
        __NumData = 0;
        __Alias z { __Data = -1; __Direction = Output; __Source = Pat; }
        __Alias Z { __Data = -1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias . { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias - { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias x { __Data = -1; __Direction = Mask; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Mask; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias r { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias R { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias t { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias T { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias s { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias S { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias p { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias P { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias c { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias C { __Data = 1; __Direction = Both; __Source = Pat; }
    }
}
__FormatSet PatGroup_NRZ_RZ_RO_SBC_PBC_RTC_Formats {
    __Format NRZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData,  }
    }
    __Format RZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveLow,  }
    }
    __Format RO {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveHigh,  }
    }
    __Format RTC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveDataNot,  }
    }
    __Format PBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveData,  }
    }
    __Format SBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot,  }
    }
    __Format Mask {
        __Type = Compare;
        __NumData = 0;
        __EventNames             { Entry, Off, On }
        __IOVariation IONone     { __DriveOff, ,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff,  }
        __IOVariation IOInput    { __DriveOff, ,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __DriveOn }
    }
    __Format Edge {
        __Type = Compare;
        __NumData = 1;
        __EventNames             { Entry, Off, Data, On }
        __IOVariation IONone     { __DriveOff, , __CompareData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareData,  }
        __IOVariation IOInput    { __DriveOff, , __CompareData,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareData, __DriveOn }
    }
    __Format EdgeFloat {
        __Type = Compare;
        __NumData = 0;
        __EventNames             { Entry, Off, Data, On }
        __IOVariation IONone     { __DriveOff, , __CompareFloat,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareFloat,  }
        __IOVariation IOInput    { __DriveOff, , __CompareFloat,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareFloat, __DriveOn }
    }
    __Format EdgeHigh {
        __Type = Compare;
        __NumData = 0;
        __EventNames             { Entry, Off, Data, On }
        __IOVariation IONone     { __DriveOff, , __CompareHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareHigh,  }
        __IOVariation IOInput    { __DriveOff, , __CompareHigh,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareHigh, __DriveOn }
    }
    __Format EdgeLow {
        __Type = Compare;
        __NumData = 0;
        __EventNames             { Entry, Off, Data, On }
        __IOVariation IONone     { __DriveOff, , __CompareLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareLow,  }
        __IOVariation IOInput    { __DriveOff, , __CompareLow,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareLow, __DriveOn }
    }
    __Format EdgeDrvData {
        __Type = Compare;
        __NumData = 1;
        __EventNames             { Entry, Data }
        __IOVariation IONone     { __UnknownPrevious, __CompareData }
        __IOVariation IOBidirect { __UnknownPrevious, __CompareData }
        __IOVariation IOInput    { __UnknownPrevious, __CompareData }
        __IOVariation IOOutput   { __UnknownPrevious, __CompareData }
    }
}
__PinGroup All_324R {
	__Group = __Expression { __String = "P000+P006+P009+P015+P016+P022+P025+P031"; }
}
__PinGroup All_4700R {
	__Group = __Expression { __String = "P002+P004+P011+P013+P018+P020+P027+P029"; }
}
__PinGroup All_56200R {
	__Group = __Expression { __String = "P003+P005+P010+P012+P019+P021+P026+P028"; }
}
__PinGroup All_750000R {
	__Group = __Expression { __String = "P001+P007+P008+P014+P017+P023+P024+P030"; }
}
__WaveformTable RO_WFT_Znoload_formats {
    __FormatSet PatGroup_NRZ_RZ_RO_SBC_PBC_RTC_Formats;
    __AliasMap PatGroup_NRZ_RZ_RO_SBC_PBC_RTC_Map;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __Row Off {
        __Alias = z, Z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare EdgeLow {
            __Expression { __String = "5nS"; __Type = s; },
            __Expression { __String = "80nS"; __Type = s; }
        }
    }
    __Row HoldOrDontCare_324R {
        __Alias = ., -, x, X;
        __Pins = __Expression { __String = "All_324R"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "55nS"; __Type = s; },
            __Expression { __String = "60nS"; __Type = s; }
        }
    }
    __Row HoldOrDontCare_4700R {
        __Alias = ., -, x, X;
        __Pins = __Expression { __String = "All_4700R"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "10nS"; __Type = s; },
            __Expression { __String = "15nS"; __Type = s; }
        }
    }
    __Row HoldOrDontCare_56200R {
        __Alias = ., -, x, X;
        __Pins = __Expression { __String = "All_56200R"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "11nS"; __Type = s; },
            __Expression { __String = "16nS"; __Type = s; }
        }
    }
    __Row HoldOrDontCare_750000R {
        __Alias = ., -, x, X;
        __Pins = __Expression { __String = "All_750000R"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge {
            __Expression { __String = "12nS"; __Type = s; },
            __Expression { __String = "17nS"; __Type = s; }
        }
    }
    __Row RoNorm {
        __Alias = t, T;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "10nS"; __Type = s; },
            __Expression { __String = "30nS"; __Type = s; },
            __Expression { __String = "80nS"; __Type = s; }
        }
        __Compare EdgeDrvData {
            __Expression { __String = "55nS"; __Type = s; }
        }
    }
}
