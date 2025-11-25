Unison:SyntaxRevision1909.5;



__PatternDebug PatternDebug1 {
    __Comment = "A PatternDebug object comment in AB";
}

__PatternDebug pdSetup1 {
    __Setup ColSetup1 {
        __HeaderHeight = 99;
        __Block {
            __SegmentName = __ALLTESTERSEG__;
            __Display __Count:60, __Pattern:80, __Vector:60, __LineNo:40, __Period:50, __Time:H:70, __Label:80,
                __Pins:40, __WFTRef:40, __MicroInstruction:80, __PinReferencs:70, __SyncRefs:80,
                __Comment:H:80;
            __Pins P00, P01, P02:H, P03, P04:H, P05:H, P06:H, P07:H, P08, P09, P10, P11, P12, P13, P14, P15, P16,
                P17, P18, P19, P20, P21, P22, P23, P24, P25, P26, P27, P28, P29, P30, P31;
        }
    }
}

__PatternDebug pd_mtd_Setup {
    __Setup mtd_setup {
        __HeaderHeight = 99;
        __Block {
            __SegmentName = D_50M;
            __Display __Count:60, __Pattern:80, __Vector:60, __LineNo:40, __Period:50, __Time:70, __Label:80,
                __Pins:16, __WFTRef:40, __MicroInstruction:80, __PinReferencs:70, __SyncRefs:80,
                __Comment:80;
            __Pins P00, P01, BDBus1 {  P02, P03 };
        }
        __Block {
            __SegmentName = D_100M;
            __Display __Label:80, __Pins:16, __WFTRef:40, __MicroInstruction:80, __PinReferencs:H:70,
                __SyncRefs:80, __Comment:80;
            __Pins PGX00, PGX01, PGX02:H, PGX03, PGX04:S, PGX05:H, PGX06:H;
        }
        __Block {
            __SegmentName = D_200M;
            __Display __Label:80, __Pins:16, __WFTRef:40, __MicroInstruction:80, __PinReferencs:70, __SyncRefs:80,
                __Comment:80;
            __Pins PGX06:H, PGX07:H, PGX08:S, PGX09, PGX10:F, PGX11, PGX12, PGX13;
        }
    }
}
