Unison:SyntaxRevision1909.3;

__AliasMap MSDMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
        __Alias + { __Data = __Mask; __Direction = Mask; __Source = Prev; }
        __Alias S { __RefAlias = 0; __Source = DspSend; }
        __Alias K { __RefAlias = L; __Source = DspSend; }
        __Alias W { __RefAlias = 0; __Source = RegSend; }
        __Alias I { __RefAlias = 0; __Source = RegSendI; }
        __Alias R { __RefAlias = L; __Source = RegSend; }
        __Alias C { __RefAlias = L; __Source = RegSendI; }
    }
}
__AliasMap DigMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias D { __RefAlias = 0; __Source = DspSend; }
        __Alias R { __RefAlias = L; __Source = DspSend; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 0;
        __Alias C { __Data = __Mask; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = __Data0, __Data0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = __Data1, __Data0; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = __Data0, __Data1; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = __Data1, __Data1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 6 { __Data = __Data0, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = __Data1, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = __Data0, __Data1; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = __Data1, __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __Mask; __Direction = Mask; __Source = Pat; }
    }
}
__AliasMap ClockMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias P { __Data = __DriveOn; __Direction = Input; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
    }
}
__AliasMap TestMap {
    __Group {
        __NumData = 3;
        __Alias 0 { __Data = __Data0, __Data0, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 1 { __Data = __Data1, __Data0, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 2 { __Data = __Data0, __Data1, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 3 { __Data = __Data1, __Data1, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 4 { __Data = __Data0, __Data0, __Data1; __Direction = Output; __Source = Pat; }
        __Alias 5 { __Data = __Data1, __Data0, __Data1; __Direction = Output; __Source = Pat; }
        __Alias 6 { __Data = __Data0, __Data1, __Data1; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = __Data1, __Data1, __Data1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias A { __Data = __MidBand, __MidBand; __Direction = Output; __Source = Pat; }
        __Alias B { __Data = __Valid, __MidBand; __Direction = Output; __Source = Pat; }
        __Alias C { __Data = __MidBand, __Valid; __Direction = Output; __Source = Pat; }
        __Alias D { __Data = __Valid, __Valid; __Direction = Output; __Source = Pat; }
        __Alias E { __Data = __Data0, __MidBand; __Direction = Output; __Source = Pat; }
        __Alias F { __Data = __Data0, __Valid; __Direction = Output; __Source = Pat; }
        __Alias G { __Data = __Data1, __MidBand; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1, __Valid; __Direction = Output; __Source = Pat; }
        __Alias I { __Data = __MidBand, __Data0; __Direction = Output; __Source = Pat; }
        __Alias J { __Data = __Valid, __Data0; __Direction = Output; __Source = Pat; }
        __Alias K { __Data = __MidBand, __Data1; __Direction = Output; __Source = Pat; }
        __Alias L { __Data = __Valid, __Data1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 5;
        __Alias M { __Data = __Data0, __Data0, __Data0, __Data0, __Data1; __Direction = Output; __Source = Pat; }
        __Alias N { __Data = __Data1, __Data0, __Data0, __Data1, __Data0; __Direction = Output; __Source = Pat; }
        __Alias O { __Data = __Data0, __Data1, __Data1, __Data0, __Data0; __Direction = Output; __Source = Pat; }
        __Alias P { __Data = __Data1, __Data1, __Data0, __Data0, __Data0; __Direction = Output; __Source = Pat; }
    }
}

__AliasMap LTXC_MSDMapCustom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
        __Alias S { __RefAlias = 0; __Source = DspSend; }
        __Alias K { __RefAlias = L; __Source = DspSend; }
        __Alias W { __RefAlias = 0; __Source = RegSend; }
        __Alias R { __RefAlias = L; __Source = RegSend; }
    }
}
__AliasMap LTXC_DigMapCustom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias D { __RefAlias = 0; __Source = DspSend; }
        __Alias R { __RefAlias = L; __Source = DspSend; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 1;
        __Alias c { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias C { __Data = __Data1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = __Data0, __Data0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = __Data1, __Data0; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = __Data0, __Data1; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = __Data1, __Data1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 6 { __Data = __Data0, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = __Data1, __Data0; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = __Data0, __Data1; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = __Data1, __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __Mask; __Direction = Mask; __Source = Pat; }
    }
}
__AliasMap LTXC_MPMapCustom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
}
__AliasMap LTXC_ClockMapCustom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias P { __Data = __DriveOn; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias - { __Data = __Mask; __Direction = Mask; __Source = Prev; }
        __Alias D { __RefAlias = 0; __Source = DspSend; }
        __Alias R { __RefAlias = L; __Source = DspSend; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
}
__AliasMap LTXC_MidLevelCustom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias Q { __Data = __MidLevel; __Direction = Input; __Source = Pat; }
        __ScanGroup Input = 0, Q;
    }
}
