Unison:SyntaxRevision6.310000;


__PatternGroup PatternGroup_default {
    __SignalHeader SH1 ScanSignalHeader_0018;
}


__PatternGroup PatternGroup_Scan {
    __SignalHeader SH1 ScanSignalHeader_0001 ScanSignalHeader_0002 ScanSignalHeader_0003 ScanSignalHeader_0004 ScanSignalHeader_0005 ScanSignalHeader_0006 ScanSignalHeader_0007 ScanSignalHeader_0008 ScanSignalHeader_0009 ScanSignalHeader_0010 ScanSignalHeader_0011 ScanSignalHeader_0012 ScanSignalHeader_0013 ScanSignalHeader_0014 ScanSignalHeader_0015 ScanSignalHeader_0016 ScanSignalHeader_0017 ScanSignalHeader_0018 ScanSignalHeader_0019 ScanSignalHeader_0020 ScanSignalHeader_0021 ScanSignalHeader_0022 ScanSignalHeader_0023 ScanSignalHeader_0024 ScanSignalHeader_0025 ScanSignalHeader_0026 ScanSignalHeader_0027 ScanSignalHeader_0028 ScanSignalHeader_0029 ScanSignalHeader_0030 ScanSignalHeader_0031 ScanSignalHeader_0032;
}

__PatternGroup PatternGroup_Scan_Comp {
    __SignalHeader SH1 ScanSignalHeader_0001 ScanSignalHeader_0002 ScanSignalHeader_0003 ScanSignalHeader_0004 ScanSignalHeader_0005 ScanSignalHeader_0006 ScanSignalHeader_0007 ScanSignalHeader_0008 ScanSignalHeader_0009 ScanSignalHeader_0010 ScanSignalHeader_0011 ScanSignalHeader_0012 ScanSignalHeader_0013 ScanSignalHeader_0014 ScanSignalHeader_0015 ScanSignalHeader_0016 ScanSignalHeader_0017 ScanSignalHeader_0018 ScanSignalHeader_0019 ScanSignalHeader_0020 ScanSignalHeader_0021 ScanSignalHeader_0022 ScanSignalHeader_0023 ScanSignalHeader_0024 ScanSignalHeader_0025 ScanSignalHeader_0026 ScanSignalHeader_0027 ScanSignalHeader_0028 ScanSignalHeader_0029 ScanSignalHeader_0030 ScanSignalHeader_0031 ScanSignalHeader_0032;
}






__SignalHeader SH1 {
    __Signals {
        ENTEST TSTSEL DBGEN TST4 TST3 TST2 TST1 TST0 SWCLK SWDIO CN_WPZ CN_RBZ0 CN_ALE CN_CLE CLK
        RCLK CMD DAT7 DAT6 DAT5 DAT4 DAT3 DAT2 DAT1 DAT0 H_ZQ1 H_ZQ0 LKRST IO7 IO6 IO5
        IO4 IO3 IO2 IO1 IO0 WEZ DQS DQSZ REZ RE F_ZQ1 F_ZQ0 ALE CLE WPZ CEZ3
        CEZ2 CEZ1 CEZ0 RBZ IOP CPDREG VNAND SYNC_TRIGGER
    }
}




__SignalHeader ScanSignalHeader_0013 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 116, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 116, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 116, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 116, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0005 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 16, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 16, __Fill = 0, __PreFill; }
    }
}

__SignalHeader ScanSignalHeader_0018 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_WPZ { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_RBZ0 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_CLE { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        RCLK { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CMD { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT7 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT6 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        DAT3 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT0 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        IO7 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO6 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO5 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO4 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO3 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO2 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO1 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO0 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        WEZ { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DQS { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        REZ { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        ALE { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CLE { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ3 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ2 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ1 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ0 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        RBZ { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
    }
}






__SignalHeader ScanSignalHeader_0023 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 57, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 57, __Fill = 0, __PreFill; }
    }
}







__SignalHeader ScanSignalHeader_0011 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 193, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 193, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 193, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 193, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0025 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 51, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 51, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0008 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 161, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 161, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0002 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 193, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 193, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0003 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 28, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 28, __Fill = 0, __PreFill; }
    }
}





__SignalHeader ScanSignalHeader_0016 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 710, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 710, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 710, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 710, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0004 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 23, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 23, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0024 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 55, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 55, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0001 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 20, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 20, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0015 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 5, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 5, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 5, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 5, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0009 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 116, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 116, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0017 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        CN_WPZ { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        CN_RBZ0 { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        CN_CLE { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        RCLK { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
        CMD { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
        DAT7 { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
        DAT6 { __Scan, __ScanLength = 525, __Fill = X, __PostFill; }
        DAT3 { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
        DAT0 { __Scan, __ScanLength = 525, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0022 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 58, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 58, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0012 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 161, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 161, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 161, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 161, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0020 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 54, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 54, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0010 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 20, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 20, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 20, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 20, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0007 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 24, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 24, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0006 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 27, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 27, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0026 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 50, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 50, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0014 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 6, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 6, __Fill = X, __PostFill; }
        CMD { __Scan, __ScanLength = 6, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 6, __Fill = 0, __PreFill; }
    }
}

__SignalHeader ScanSignalHeader_0019 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        CN_WPZ { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        CN_RBZ0 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        CN_CLE { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        RCLK { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CMD { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        DAT7 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        DAT6 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        DAT3 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        DAT0 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        IO7 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO6 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO5 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO4 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO3 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO2 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO1 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        IO0 { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        WEZ { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        DQS { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        REZ { __Scan, __ScanLength = 97, __Fill = X, __PostFill; }
        ALE { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CLE { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CEZ3 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CEZ2 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CEZ1 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        CEZ0 { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
        RBZ { __Scan, __ScanLength = 97, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0027 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 82, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 82, __Fill = 0, __PreFill; }
    }
}






__SignalHeader ScanSignalHeader_0021 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 46, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 46, __Fill = 0, __PreFill; }
    }
}






__SignalHeader ScanSignalHeader_0028 {
    __Signals {
        SWDIO { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_WPZ { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_RBZ0 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_ALE { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        CN_CLE { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        RCLK { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CMD { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT7 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT6 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        DAT3 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT2 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DAT0 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        IO7 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO6 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO5 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO4 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO3 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO2 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO1 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        IO0 { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        WEZ { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        DQS { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        REZ { __Scan, __ScanLength = 68, __Fill = X, __PostFill; }
        ALE { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CLE { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ3 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ2 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ1 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        CEZ0 { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
        RBZ { __Scan, __ScanLength = 68, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0029 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 20, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 20, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0030 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 193, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 193, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0031 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 57, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 57, __Fill = 0, __PreFill; }
    }
}


__SignalHeader ScanSignalHeader_0032 {
    __Signals {
        CN_ALE { __Scan, __ScanLength = 18, __Fill = X, __PostFill; }
        DAT2 { __Scan, __ScanLength = 18, __Fill = 0, __PreFill; }
    }
}
